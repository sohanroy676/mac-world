#include "ns3/core-module.h"
#include "ns3/applications-module.h"
#include "ns3/wifi-module.h"
#include "ns3/mobility-module.h"
#include "ns3/internet-module.h"
#include "ns3/network-module.h"
#include "ns3/opengym-module.h"
//#include "ns3/csma-module.h"
#include "ns3/propagation-module.h"
#include "ns3/flow-monitor-helper.h"
#include "ns3/ipv4-flow-classifier.h"
#include "ns3/yans-wifi-channel.h"

#include <fstream>
#include <string>
#include <math.h>
#include <ctime>   //timestampi
#include <iomanip> // put_time
#include <deque>
#include <algorithm>
#include <csignal>
#include <sstream>
#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include "scenario.h"

using namespace std;
using namespace ns3;

NS_LOG_COMPONENT_DEFINE("OpenGym");

void installTrafficGenerator(Ptr<ns3::Node> fromNode, Ptr<ns3::Node> toNode, int port, string offeredLoad, double startTime);
void PopulateARPcache();
void recordHistory();
std::string beTxopPath(uint32_t nodeId);
std::vector<uint32_t> parseApStaCounts(std::string apStaCounts, int nWifi);
void logTopology(NodeContainer wifiStaNode, NodeContainer wifiApNode, std::vector<NodeContainer> apStaNodes);

double envStepTime = 0.01;
double simulationTime = 10; //seconds
double current_time = 0.0;
bool verbose = false;
int end_delay = 0;
bool dry_run = false;
bool disable_gym = false;

Ptr<FlowMonitor> monitor;
FlowMonitorHelper flowmon;
ofstream outfile ("scratch/linear-mesh/CW_data.csv", fstream::out);

uint32_t CW = 0;

// v0.5.0 per-AP CW. Index = AP index. g_apBss[i] = AP i + its STAs; g_apCwMin/Max = last value written to that BSS.
std::vector<NodeContainer> g_apBss;
std::vector<uint32_t> g_apCwMin;
std::vector<uint32_t> g_apCwMax;
std::vector<uint32_t> g_apOwnCw, g_apAifsn, g_apTxopUs; // v5.2.0 --apOwnCw/--apAifsn/--apTxopUs: AP-node-only BE access parameters (0 = leave)
std::vector<uint32_t> g_apCwOverride; // --apCws (empty = every AP uses CW)
bool g_cwMinOnly = false; // --cwMinOnly: agent action sets MinCw only, MaxCw stays 1023 (BEB doubling kept); multi-AP only
// v4.1.0 measurement modes (docs/design/measurement-modes-v4.1.0.md). Defaults keep every earlier run unchanged.
uint32_t g_cwLo = 16;     // --cwLo: lower clamp for --apCws and multi-AP agent actions
uint32_t g_cwHi = 1024;   // --cwHi: upper clamp for --apCws and multi-AP agent actions (15-bit ECWmax gives 32767)
bool g_cwHold = false;    // --cwHold: with --apCws, rewrite each AP's CW to its BSS every env step, so STAs keep the exact value between beacons
std::vector<bool> g_schedA;        // --schedA: APs active in phase A (empty = no schedule)
std::vector<bool> g_schedB;        // --schedB: APs active in phase B (default: the APs not in --schedA)
uint32_t g_schedPeriodSteps = 0;   // --schedPeriodSteps: schedule period in env steps
uint32_t g_schedASteps = 0;        // --schedASteps: length of phase A in env steps
uint32_t g_schedMuteCw = 32767;    // --schedMuteCw: CW of an AP outside its phase
bool g_cwGateC = false;            // --cwGateC: agent CW actions applied every g_gateCEvery steps, rounded to 2^k-1 (beacon-like update)
uint32_t g_gateCEvery = 10;        // 10 steps x 10 ms = 100 ms, the nearest step multiple to the 102.4 ms beacon interval
uint64_t g_execCalls = 0;          // number of multi-AP MyExecuteActions calls so far

// CW of AP `ap` in a static (--apCws) run during env step `call` (0-based; action call k opens step k): its own CW, or the mute CW outside its phase.
uint32_t staticCwAt(uint32_t ap, uint64_t call)
{
    if (g_schedPeriodSteps == 0)
        return g_apCwOverride.at(ap);
    const bool phaseA = (call % g_schedPeriodSteps) < g_schedASteps;
    return (phaseA ? g_schedA.at(ap) : g_schedB.at(ap)) ? g_apCwOverride.at(ap) : g_schedMuteCw;
}
bool g_apCwOk = true;                 // cleared by any failing readback

// v3.4.0 opt-in scenario knobs (defaults = old behaviour, no SetLoss call, one load for every AP).
Ptr<MatrixPropagationLossModel> g_lossModel;                  // set by set_phy
// --apHidden entry (0-based BSS indices). v4.2.0: optional per-pair loss and one-way (directed) links.
struct HiddenPair
{
    uint32_t a, b;
    double lossDb;      // loss a->b (and b->a when symmetric)
    bool symmetric;     // false: only transmissions of BSS a towards BSS b see lossDb, b->a keeps the 50 dB default
};
std::vector<HiddenPair> g_hiddenPairs;                        // --apHidden: BSS pairs with a non-default loss (default 200 dB = cannot hear each other)
double g_hiddenLossDb = 200.0;                                // --hiddenLoss (far below the -96 dBm ED threshold)
std::vector<char> g_apDir;                                     // v4.2.0 --apDir: per-AP traffic direction 'u' (STA->AP, default), 'd' (AP->STA), 'b' (both); empty = all uplink
uint32_t g_staAmpdu = 0;      // --staAmpdu: STA BE_MaxAmpduSize (0 = off, the historical value)
int g_apAmpdu = -1;            // --apAmpdu: AP BE_MaxAmpduSize; -1 = attribute not set (v4.2.0 behaviour, AP A-MPDU effectively OFF), 65535 = on
bool g_addBaVo = false;         // --addBaVo: v5.0.0 ADDBA responses via AC_VO (guarded ns-3 wifi change, ADR-0011)
int g_beTxopUs = 0;           // --beTxopUs: BE TXOP limit in us (0 = off)
std::vector<double> g_apLoadMbps;                             // --apLoads: per-STA offered load per AP (empty = offeredLoad)
std::map<Mac48Address, uint32_t> g_macBss;                    // device address -> BSS index (hidden-pair diagnostic)
std::vector<std::vector<uint64_t>> g_heard;                   // g_heard[rxBss][txBss]: frames decoded by rxBss devices sent by txBss devices


// v3.3.0 opt-in sensing (defaults = old behaviour: no State trace is connected, no CW is changed by sensing).
// Idle slots are measured on each AP's OWN radio (PHY "State" trace), so ADR-0002 isolation holds.
bool g_idleSense = false;   // --idleSense: per-AP AIMD on CW toward --idleTarget mean idle slots (non-RL baseline)
bool g_residual = false;    // --residual: agent action is a Delta in log2(CW) around the IdleSense CW (needs --idleSense)
bool g_obsIdle = false;     // --obsIdle: per-AP observation is mean idle slots / 20 (clipped to 1) instead of the loss ratio
// Heusse et al., SIGCOMM 2005, Fig. 6 (verified from the paper): after maxtrans observed transmission attempts,
// n = mean idle slots; n < target -> CW = CW / alpha (1/alpha = 1.2), else CW = 2 CW / (2 + eps CW), eps = 0.001.
double g_idleTarget = 5.68; // --idleTarget (the paper's value for 802.11b; the v3.3.0 report derives the value for this PHY)
double g_idleEps = 0.001;   // --idleEps
double g_idleUp = 1.2;      // --idleUp: 1/alpha, multiplicative CW increase when idle < target
uint32_t g_idleMaxTrans = 5; // --idleMaxTrans: observed transmission attempts per update
std::vector<uint64_t> g_apSumSlots, g_apNTrans;    // per-AP sums since the last IdleSense update
std::vector<uint64_t> g_apIdleSlots, g_apIdleGaps; // backoff-idle slots and gaps seen by AP i since the last step
std::vector<float> g_apIdleMean;                   // mean idle slots per gap in the last step (held when no gap)
std::vector<double> g_idleCw;                      // IdleSense CW state per AP
std::vector<float> g_apRetryRate;                  // --extraTraces: Retry-bit share of data frames decoded by the AP last step
std::vector<uint32_t> g_apActive, g_apTxFailStep;  // --extraTraces: active STAs / failed data attempts last step

// v3.5.0 (M0): opt-in diagnostics/normaliser. All off by default (defaults stay byte-identical).
double g_rewardNormMbps = 0.0; // --rewardNorm: fixed per-STA reward divisor in Mbps; 0 = per-AP offered load (old behaviour)
bool g_bladeCounts = false;    // --bladeCounts: append the AP's idle-slot sum and gap count of the step (BLADE's N_idle and N_tx) to each per-AP info record (needs --extraTraces)
std::vector<uint64_t> g_apBladeIdle, g_apBladeGaps; // snapshots of g_apIdleSlots / g_apIdleGaps taken at the end of each step
bool g_extraTraces = false;    // --extraTraces: append retry,active,txfail to each per-AP info record
std::vector<uint64_t> g_apDataRx, g_apRetryRx, g_apTxFail; // data frames addressed to AP i / of those with Retry bit / failed data attempts in BSS i, this step
// v3.8.0 (M2b, drlCW): --delayWindow W > 0 measures per-packet app-to-sink delay (OnOff Tx time to the AP sink's Rx, matched by Packet uid) and, every W
// simulated seconds, publishes each AP's mean and 95th percentile (ms) and sample count of the window that just ended in the per-AP info record
// (after txfail: dmean,dp95,dn). The values are held until the next window ends. Off by default; defaults stay byte-identical.
double g_delayWindow = 0.0;
std::unordered_map<uint64_t, int64_t> g_sentAtNs;      // packet uid -> app send time (ns)
std::vector<std::vector<double>> g_apDelayWin;         // delays (ms) of packets received by AP i in the current window
std::vector<float> g_apDelayMean, g_apDelayP95;        // last completed window, ms
std::vector<uint32_t> g_apDelayN;
std::vector<std::set<Mac48Address>> g_apActiveSta;         // STAs whose data frames AP i decoded this step
std::vector<Mac48Address> g_apMac;                         // MAC address of AP i

uint32_t history_length = 20;
deque<float> history;

string type = "discrete";
bool non_zero_start = false;
Scenario *wifiScenario;


/*
Define observation space
*/
Ptr<OpenGymSpace> MyGetObservationSpace(void)
{
    float low = 0.0;
    float high = 10.0;
    std::vector<uint32_t> shape = {
        history_length,
    };
    if (g_apBss.size() > 1)
        shape = {static_cast<uint32_t>(g_apBss.size()), history_length}; // v0.6.0: row i = AP i
    std::string dtype = TypeNameGet<float>();
    Ptr<OpenGymBoxSpace> space = CreateObject<OpenGymBoxSpace>(low, high, shape, dtype);
    if (verbose)
        NS_LOG_UNCOND("MyGetObservationSpace: " << space);
    return space;
}

/*
Define action space
*/
Ptr<OpenGymSpace> MyGetActionSpace(void)
{
    float low = 0.0;
    float high = 10.0;
    std::vector<uint32_t> shape = {
        1,
    };
    if (g_apBss.size() > 1)
        shape = {static_cast<uint32_t>(g_apBss.size())}; // v0.6.0: one action per AP
    std::string dtype = TypeNameGet<float>();
    Ptr<OpenGymBoxSpace> space = CreateObject<OpenGymBoxSpace>(low, high, shape, dtype);
    if (verbose)
        NS_LOG_UNCOND("MyGetActionSpace: " << space);
    return space;
}

/*
Define extra info. Optional
*/
uint64_t g_rxPktNum = 0;
uint64_t g_txPktNum = 0;

// v0.4.0 per-AP accounting (index = AP index). Sized in main(); the globals above stay the network totals.
std::vector<uint64_t> g_apRxPkt;     // packets received by the sinks hosted on AP i
std::vector<uint64_t> g_apPhyTxPkt;  // PhyTxBegin on AP i and its STAs (beacons/ACKs included, like g_txPktNum)
std::vector<uint64_t> g_apAppTxPkt;  // data packets generated by the OnOff apps of AP i's STAs
// v0.6.0 per-AP gym state (multi-AP only). Filled once per step by recordHistory, read by obs/reward/info.
std::vector<std::deque<float>> g_apHistory; // loss ratio history per AP, newest first
std::vector<float> g_apLoss, g_apReward;
std::vector<uint64_t> g_apRxDelta, g_apTxDelta, g_apLastRx, g_apLastTx;
std::vector<uint32_t> g_apStaCounts;
double g_offeredLoadMbps = 0.0;
bool g_apCountersReset = false;      // set when the warm-up reset ran; sink GetReceived() is not reset

void resetApCounters(void)
{
    std::fill(g_apRxPkt.begin(), g_apRxPkt.end(), 0);
    std::fill(g_apPhyTxPkt.begin(), g_apPhyTxPkt.end(), 0);
    std::fill(g_apAppTxPkt.begin(), g_apAppTxPkt.end(), 0);
    g_apCountersReset = true;
}

double jain_index(void)
{
    double flowThr;
    Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());
    std::map<FlowId, FlowMonitor::FlowStats> stats = monitor->GetFlowStats();

    double nominator;
    double denominator;
    double n=0;
    double station_id = 0;
    for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator i = stats.begin(); i != stats.end(); ++i)
    {
        flowThr = i->second.rxBytes;
        flowThr /= wifiScenario->getStationUptime(station_id, current_time);
        if(flowThr>0){
            nominator += flowThr;
            denominator += flowThr*flowThr;
            n++;
        }
        station_id++;
    }
    nominator *= nominator;
    denominator *= n;
    return nominator/denominator;
}

std::string MyGetExtraInfo(void)
{
    static float ticks = 0.0;
    static float lastValue = 0.0;
    float obs = g_rxPktNum - lastValue;
    lastValue = g_rxPktNum;
    ticks += envStepTime;

    float sentMbytes = obs * (1500 - 20 - 8 - 8) * 8.0 / 1024 / 1024;

    std::string myInfo = std::to_string(sentMbytes);
    myInfo = myInfo + "|" + to_string(CW) + "|";
    myInfo = myInfo + to_string(wifiScenario->getActiveStationCount(ticks)) + "|";
    myInfo = myInfo + to_string(jain_index());

    if (g_apBss.size() > 1)
    {
        // v0.6.0: per-AP records "cwSet,cwReadbackAp,reward,loss,rxDelta,phyTxDelta,idleMean", AP order, ';'-separated.
        myInfo = myInfo + "|";
        for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
        {
            Config::MatchContainer match = Config::LookupMatches(beTxopPath(g_apBss.at(ap).Get(0)->GetId()));
            UintegerValue minV;
            if (match.GetN() == 1)
                match.Get(0)->GetAttribute("MinCw", minV);
            myInfo += (ap ? ";" : "") + to_string(g_apCwMin.at(ap)) + "," + to_string(minV.Get()) + "," +
                      to_string(g_apReward.at(ap)) + "," + to_string(g_apLoss.at(ap)) + "," +
                      to_string(g_apRxDelta.at(ap)) + "," + to_string(g_apTxDelta.at(ap)) + "," +
                      to_string(g_apIdleMean.at(ap));
            if (g_extraTraces)
                myInfo += "," + to_string(g_apRetryRate.at(ap)) + "," + to_string(g_apActive.at(ap)) + "," + to_string(g_apTxFailStep.at(ap));
            if (g_delayWindow > 0)
                myInfo += "," + to_string(g_apDelayMean.at(ap)) + "," + to_string(g_apDelayP95.at(ap)) + "," + to_string(g_apDelayN.at(ap));
            if (g_bladeCounts)
                myInfo += "," + to_string(g_apBladeIdle.at(ap)) + "," + to_string(g_apBladeGaps.at(ap));
        }
    }

    if (verbose)
        NS_LOG_UNCOND("MyGetExtraInfo: " << myInfo);

    return myInfo;
}

std::string beTxopPath(uint32_t nodeId)
{
    return "/NodeList/" + std::to_string(nodeId) + "/DeviceList/*/$ns3::WifiNetDevice/Mac/$ns3::RegularWifiMac/BE_Txop/$ns3::QosTxop";
}

// Write the BE MinCw/MaxCw of AP `ap` and every STA of its BSS. Other BSSs are not touched.
void setApCw(uint32_t ap, uint32_t cwMin, uint32_t cwMax)
{
    const NodeContainer &bss = g_apBss.at(ap);
    for (uint32_t n = 0; n < bss.GetN(); ++n)
    {
        std::string path = beTxopPath(bss.Get(n)->GetId());
        Config::Set(path + "/MinCw", UintegerValue(cwMin));
        Config::Set(path + "/MaxCw", UintegerValue(cwMax));
    }
    g_apCwMin.at(ap) = cwMin;
    g_apCwMax.at(ap) = cwMax;
}

// v4.2.0: number of directions AP `ap` offers its per-STA load in (1 for uplink or downlink, 2 for both).
uint32_t apDirFlows(uint32_t ap)
{
    return (ap < g_apDir.size() && g_apDir[ap] == 'b') ? 2 : 1;
}

// STAs overwrite their BE CW from their AP's EDCA parameter set, which carries CW as 2^ECW-1
// (ECW = floor(log2(CW+1))), so a STA legitimately reads CW or that rounded-down value.
uint32_t edcaRoundedCw(uint32_t cw)
{
    uint32_t p = 1;
    while (p * 2 <= cw + 1)
        p *= 2;
    return p - 1;
}

// Read MinCw/MaxCw back from the nodes. The AP must match the value written exactly; STAs may
// match it exactly or after EDCA rounding. Clears g_apCwOk on any mismatch.
double g_trafficStartTime = 0.0;      // see scenario.h
uint32_t g_staMaxMissedBeacons = 10;  // ns-3 default; --staMaxMissedBeacons (diagnostic)
double g_cwReadbackEvery = 0.0; // seconds between extra CW readbacks; 0 = off

void checkApCw(std::string label, bool recordResult = true)
{
    bool ok = true;
    NS_LOG_UNCOND("CW readback [" << label << "] t=" << Simulator::Now().GetSeconds() << " s:");
    for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
    {
        const uint32_t wantMin = g_apCwMin.at(ap);
        const uint32_t wantMax = g_apCwMax.at(ap);
        uint32_t apMin = 0, apMax = 0, exact = 0, edca = 0, other = 0, missing = 0;
        for (uint32_t n = 0; n < g_apBss.at(ap).GetN(); ++n)
        {
            Config::MatchContainer match = Config::LookupMatches(beTxopPath(g_apBss.at(ap).Get(n)->GetId()));
            if (match.GetN() != 1)
            {
                ++missing;
                continue;
            }
            UintegerValue minV, maxV;
            match.Get(0)->GetAttribute("MinCw", minV);
            match.Get(0)->GetAttribute("MaxCw", maxV);
            const uint32_t gotMin = minV.Get();
            const uint32_t gotMax = maxV.Get();
            if (n == 0) // node 0 of the BSS is the AP
            {
                apMin = gotMin;
                apMax = gotMax;
                if (gotMin != wantMin || gotMax != wantMax)
                    ++other;
            }
            else if (gotMin == wantMin && gotMax == wantMax)
                ++exact;
            else if ((gotMin == wantMin || gotMin == edcaRoundedCw(wantMin)) && (gotMax == wantMax || gotMax == edcaRoundedCw(wantMax)))
                ++edca;
            else
                ++other;
        }
        NS_LOG_UNCOND("  AP" << ap + 1 << " set=" << wantMin << "/" << wantMax << " ap=" << apMin << "/" << apMax
                            << " stas: exact=" << exact << " edcaRounded(" << edcaRoundedCw(wantMin) << "/" << edcaRoundedCw(wantMax)
                            << ")=" << edca << " other=" << other << " missing=" << missing);
        if (other != 0 || missing != 0)
            ok = false;
    }
    if (!ok && recordResult)
        g_apCwOk = false;
}

extern std::map<uint32_t, double> g_staFirstAssoc;
extern std::map<uint32_t, uint32_t> g_staDeAssocCount;

// Log-only: sample STA CWs during the run (does not affect the CW check result).
void periodicCwReadback()
{
    checkApCw("periodic", false);
    // Per AP: sinks (one per STA) that have received at least one packet so far.
    for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
    {
        uint32_t sinks = 0, active = 0;
        Ptr<Node> apNode = g_apBss.at(ap).Get(0);
        for (uint32_t i = 0; i < apNode->GetNApplications(); ++i)
        {
            Ptr<UdpServer> server = DynamicCast<UdpServer>(apNode->GetApplication(i));
            if (!server)
                continue;
            ++sinks;
            if (server->GetReceived() > 0)
                ++active;
            else
            {
                // Sinks are installed in STA order, so sink k belongs to BSS node k + 1 (node 0 is the AP).
                Ptr<Node> sta = g_apBss.at(ap).Get(sinks);
                Vector pos = sta->GetObject<MobilityModel>()->GetPosition();
                std::map<uint32_t, double>::const_iterator f = g_staFirstAssoc.find(sta->GetId());
                NS_LOG_UNCOND("  AP" << ap + 1 << " inactive sink " << sinks - 1 << " STA nodeId=" << sta->GetId() << " pos=(" << pos.x
                                     << "," << pos.y << ") firstAssoc="
                                     << (f == g_staFirstAssoc.end() ? -1.0 : f->second) << " deassoc="
                                     << (g_staDeAssocCount.count(sta->GetId()) ? g_staDeAssocCount[sta->GetId()] : 0));
            }
        }
        NS_LOG_UNCOND("  AP" << ap + 1 << " sinks with rx>0: " << active << "/" << sinks);
    }
    Simulator::Schedule(Seconds(g_cwReadbackEvery), &periodicCwReadback);
}

/*
Execute received actions
*/

bool MyExecuteActions(Ptr<OpenGymDataContainer> action)
{
    if (verbose)
        NS_LOG_UNCOND("MyExecuteActions: " << action);

    Ptr<OpenGymBoxContainer<float>> box = DynamicCast<OpenGymBoxContainer<float>>(action);
    std::vector<float> actionVector = box->GetData();

    if (g_apBss.size() > 1)
    {
        // v0.6.0 joint action: element i is AP i's action. No broadcast on a size mismatch.
        if (actionVector.size() != g_apBss.size())
        {
            NS_LOG_UNCOND("MyExecuteActions: expected " << g_apBss.size() << " actions, got " << actionVector.size());
            return false;
        }
        outfile << current_time;
        for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
        {
            float a = actionVector.at(ap);
            uint32_t cw;
            if (type == "discrete" || type == "continuous")
                cw = pow(2, 4 + a);
            else if (type == "direct_continuous")
                cw = a;
            else
            {
                std::cout << "Unsupported agent type!" << endl;
                exit(0);
            }
            if (g_residual)
                // v3.3.0: action 3 = the IdleSense CW; +-2 in log2 around it (a in 0..6 -> delta clipped to [-2, 2])
                cw = (uint32_t)std::lround(g_idleCw.at(ap) * pow(2.0, std::min(2.0f, std::max(-2.0f, a - 3.0f))));
            cw = min(g_cwHi, max(cw, g_cwLo));
            // v3.1.0: with --apCws the static CW set in set_phy stays; agent actions must not overwrite it.
            if (!dry_run && g_apCwOverride.empty())
            {
                if (g_cwGateC)
                {
                    // v4.1.0 Gate C: the AP advertises CW = 2^ECW-1 once per update period; STAs follow at the next beacon.
                    // Simplification (fact): the rounded value is written to AP and STAs at the same step, no beacon delay.
                    if (g_execCalls % g_gateCEvery == 0)
                    {
                        const uint32_t r = edcaRoundedCw(cw);
                        setApCw(ap, r, r);
                    }
                }
                else
                    setApCw(ap, cw, g_cwMinOnly ? max(cw, 1023u) : cw);
            }
            else if (!dry_run && (g_cwHold || g_schedPeriodSteps > 0))
            {
                // v4.1.0: static runs only. The schedule switches CW at step boundaries; --cwHold rewrites it every step.
                const uint32_t want = staticCwAt(ap, g_execCalls);
                if (g_cwHold || want != g_apCwMin.at(ap))
                    setApCw(ap, want, want);
            }
            outfile << "," << (dry_run ? cw : g_apCwMin.at(ap));
        }
        outfile << endl;
        ++g_execCalls;
        CW = g_apCwMin.at(0);
        return true;
    }

    if (type == "discrete")
    {
        CW = pow(2, 4+actionVector.at(0));
    }
    else if (type == "continuous")
    {
        CW = pow(2, actionVector.at(0) + 4);
    }
    else if (type == "direct_continuous")
    {
        CW = actionVector.at(0);
    }
    else
    {
        std::cout << "Unsupported agent type!" << endl;
        exit(0);
    }

    uint32_t min_cw = 16;
    uint32_t max_cw = 1024;

    CW = min(max_cw, max(CW, min_cw));
    outfile << current_time << "," << CW << endl;

    uint32_t cwmin = CW;
    uint32_t cwmax = CW;

    if(!dry_run){
        // Gym still sends one global action until v0.6.0: apply it to every AP's BSS.
        for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
            setApCw(ap, cwmin, cwmax);
    }
    return true;
}

float MyGetReward(void)
{
    if (g_apBss.size() > 1)
    {
        // v0.6.0: scalar gym reward is only the mean; the AP-indexed rewards travel in extraInfo.
        float sum = 0.0;
        for (float r : g_apReward)
            sum += r;
        return sum / g_apReward.size();
    }
    static float ticks = 0.0;
    static uint32_t last_packets = 0;
    static float last_reward = 0.0;
    ticks += envStepTime;

    float res = g_rxPktNum - last_packets;
    float reward = res * (1500 - 20 - 8 - 8) * 8.0 / 1024 / 1024 / (5 * 150 * envStepTime) * 10;  // bits/s


    last_packets = g_rxPktNum;

    if (ticks <= 2 * envStepTime)
        return 0.0;

    if (verbose)
        NS_LOG_UNCOND("MyGetReward: " << reward);

    if(reward>1.0f || reward<0.0f)
        reward = last_reward;
    last_reward = reward;
    return last_reward;
}

/*
Collect observations
*/

Ptr<OpenGymDataContainer> MyGetObservation()
{
    recordHistory();

    std::vector<uint32_t> shape = {
        history_length,
    };
    if (g_apBss.size() > 1)
    {
        shape = {static_cast<uint32_t>(g_apBss.size()), history_length};
        Ptr<OpenGymBoxContainer<float>> multi = CreateObject<OpenGymBoxContainer<float>>(shape);
        for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
        {
            const std::deque<float> &h = g_apHistory.at(ap);
            for (uint32_t i = 0; i < history_length; i++)
                multi->AddValue(i < h.size() && h[i] >= -100 && h[i] <= 100 ? h[i] : 0);
        }
        if (verbose)
            NS_LOG_UNCOND("MyGetObservation: " << multi);
        return multi;
    }
    Ptr<OpenGymBoxContainer<float>> box = CreateObject<OpenGymBoxContainer<float>>(shape);

    for (uint32_t i = 0; i < history.size(); i++)
    {
        if (history[i] >= -100 && history[i] <= 100)
            box->AddValue(history[i]);
        else
            box->AddValue(0);
    }
    for (uint32_t i = history.size(); i < history_length; i++)
    {
        box->AddValue(0);
    }
    if (verbose)
        NS_LOG_UNCOND("MyGetObservation: " << box);
    return box;
}

bool MyGetGameOver(void)
{

    return false;
}

void ScheduleNextStateRead(double envStepTime, Ptr<OpenGymInterface> openGymInterface)
{
    Simulator::Schedule(Seconds(envStepTime), &ScheduleNextStateRead, envStepTime, openGymInterface);
    openGymInterface->NotifyCurrentState();
}

void recordHistory()
{

    static uint32_t last_rx = 0;            // Previously received packets
    static uint32_t last_tx = 0;            // Previously transmitted packets
    static uint32_t calls = 0;              // Number of calls to this function
    calls++;
    current_time += envStepTime;

    float received = g_rxPktNum - last_rx;  // Received packets since the last observation
    float sent = g_txPktNum - last_tx;      // Sent (...)
    float errs = sent - received;           // Errors (...)
    float ratio;

    ratio = errs / sent;
    history.push_front(ratio);

    // Remove the oldest observation if we have filled the history
    if (history.size() > history_length)
    {
        history.pop_back();
    }

    // Replace the last observation with the current one
    last_rx = g_rxPktNum;
    last_tx = g_txPktNum;

    if (g_apBss.size() > 1)
    {
        // v0.6.0: per-AP snapshot from the AP-local counters only (design section 3).
        for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
        {
            g_apRxDelta[ap] = g_apRxPkt[ap] - g_apLastRx[ap];
            g_apTxDelta[ap] = g_apPhyTxPkt[ap] - g_apLastTx[ap];
            g_apLastRx[ap] = g_apRxPkt[ap];
            g_apLastTx[ap] = g_apPhyTxPkt[ap];
            g_apLoss[ap] = g_apTxDelta[ap] ? (float)((double)g_apTxDelta[ap] - (double)g_apRxDelta[ap]) / g_apTxDelta[ap] : 0.0f;
            double goodputMbit = g_apRxDelta[ap] * (1500 - 20 - 8 - 8) * 8.0 / 1e6;
            double perStaMbps = g_rewardNormMbps > 0 ? g_rewardNormMbps : (g_apLoadMbps.empty() ? g_offeredLoadMbps : g_apLoadMbps[ap]);
            double r = goodputMbit / (perStaMbps * g_apStaCounts[ap] * apDirFlows(ap) * envStepTime); // v4.2.0: 'both' offers the load in two directions
            if (g_extraTraces)
            {
                g_apRetryRate[ap] = g_apDataRx[ap] ? (float)g_apRetryRx[ap] / g_apDataRx[ap] : 0.0f;
                g_apActive[ap] = (uint32_t)g_apActiveSta[ap].size();
                g_apTxFailStep[ap] = (uint32_t)g_apTxFail[ap];
                g_apDataRx[ap] = g_apRetryRx[ap] = g_apTxFail[ap] = 0;
                g_apActiveSta[ap].clear();
            }
            if (g_delayWindow > 0 && calls % std::max<uint32_t>(1, (uint32_t)std::lround(g_delayWindow / envStepTime)) == 0) // window = whole env steps
            {
                std::vector<double> &w = g_apDelayWin[ap];
                g_apDelayN[ap] = (uint32_t)w.size();
                if (!w.empty())
                {
                    double sum = 0.0;
                    for (double d : w)
                        sum += d;
                    size_t k = (size_t)std::ceil(0.95 * w.size()) - 1; // nearest-rank 95th percentile
                    std::nth_element(w.begin(), w.begin() + k, w.end());
                    g_apDelayMean[ap] = (float)(sum / w.size());
                    g_apDelayP95[ap] = (float)w[k];
                }
                w.clear();
                if (ap + 1 == g_apBss.size())
                {
                    for (auto it = g_sentAtNs.begin(); it != g_sentAtNs.end();) // drop packets that never arrived (queue drops)
                        it = (Simulator::Now().GetNanoSeconds() - it->second > 5000000000LL) ? g_sentAtNs.erase(it) : std::next(it);
                }
            }
            g_apReward[ap] = (float)std::min(1.0, std::max(0.0, r));
            if (g_idleSense || g_obsIdle || g_extraTraces)
            {
                if (g_apIdleGaps[ap])
                    g_apIdleMean[ap] = (float)((double)g_apIdleSlots[ap] / g_apIdleGaps[ap]);
                // The CW state is updated in apPhyState (every maxtrans attempts); it is written to the BSS once per step.
                if (g_idleSense && !g_residual)
                {
                    uint32_t cw = (uint32_t)std::lround(g_idleCw[ap]);
                    if (cw != g_apCwMin.at(ap))
                        setApCw(ap, cw, cw);
                }
                g_apBladeIdle[ap] = g_apIdleSlots[ap];
                g_apBladeGaps[ap] = g_apIdleGaps[ap];
                g_apIdleSlots[ap] = 0;
                g_apIdleGaps[ap] = 0;
            }
            g_apHistory[ap].push_front(g_obsIdle ? std::min(1.0f, g_apIdleMean[ap] / 20.0f) : g_apLoss[ap]);
            if (g_apHistory[ap].size() > history_length)
                g_apHistory[ap].pop_back();
        }
    }

    if (calls < history_length && non_zero_start)
    {
        // Schedule the next observation if we are not at the end of the simulation
        Simulator::Schedule(Seconds(envStepTime), &recordHistory);
    }
    else if (calls == history_length && non_zero_start)
    {
        g_rxPktNum = 0;
        g_txPktNum = 0;
        resetApCounters();
        std::fill(g_apLastRx.begin(), g_apLastRx.end(), 0);
        std::fill(g_apLastTx.begin(), g_apLastTx.end(), 0);
        last_rx = 0;
        last_tx = 0;
    }
}

// v3.6.0: per-AP delay summary (mean/p50/p99, ms) from the flow monitor. In gym runs the trainer's stop request ends the
// process before the end-of-main summary, so main schedules this at the end of the traffic. Only with --extraTraces.
void printDelaySummary()
{
    std::map<Ipv4Address, uint32_t> apIp;
    for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
        apIp[g_apBss.at(ap).Get(0)->GetObject<Ipv4>()->GetAddress(1, 0).GetLocal()] = ap;
    std::vector<std::map<uint32_t, uint64_t>> bins(g_apBss.size());
    std::vector<double> sum(g_apBss.size(), 0.0);
    Ptr<Ipv4FlowClassifier> cls = DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());
    std::map<FlowId, FlowMonitor::FlowStats> st = monitor->GetFlowStats();
    for (const auto &f : st)
    {
        auto d = apIp.find(cls->FindFlow(f.first).destinationAddress);
        if (d == apIp.end())
            continue;
        sum[d->second] += f.second.delaySum.GetSeconds();
        Histogram h = f.second.delayHistogram;
        for (uint32_t b = 0; b < h.GetNBins(); ++b)
            bins[d->second][b] += h.GetBinCount(b);
    }
    for (uint32_t ap = 0; ap < g_apBss.size(); ++ap)
    {
        uint64_t total = 0, acc = 0;
        for (const auto &b : bins[ap])
            total += b.second;
        double p50 = 0, p99 = 0;
        for (const auto &b : bins[ap])
        {
            acc += b.second;
            if (!p50 && acc >= 0.5 * total)
                p50 = (b.first + 1) * 0.0002;
            if (!p99 && acc >= 0.99 * total)
                p99 = (b.first + 1) * 0.0002;
        }
        NS_LOG_UNCOND("DELAY AP" << ap + 1 << " n=" << total << " mean_ms=" << (total ? 1000.0 * sum[ap] / total : 0.0)
                                 << " p50_ms=" << 1000.0 * p50 << " p99_ms=" << 1000.0 * p99);
    }
}

void packetReceived(Ptr<const Packet> packet)
{
    NS_LOG_DEBUG("Client received a packet of " << packet->GetSize() << " bytes");
    g_rxPktNum++;
}

void packetSent(Ptr<const Packet> packet)
{
    g_txPktNum++;
}

void packetReceivedAp(uint32_t apIndex, Ptr<const Packet> packet)
{
    g_apRxPkt[apIndex]++;
    if (g_delayWindow > 0)
    {
        auto it = g_sentAtNs.find(packet->GetUid());
        if (it != g_sentAtNs.end())
        {
            g_apDelayWin[apIndex].push_back((Simulator::Now().GetNanoSeconds() - it->second) / 1e6);
            g_sentAtNs.erase(it);
        }
    }
}

void packetSentPhyAp(uint32_t apIndex, Ptr<const Packet> packet)
{
    g_apPhyTxPkt[apIndex]++;
}

void packetSentAppAp(uint32_t apIndex, Ptr<const Packet> packet)
{
    if (g_delayWindow > 0)
        g_sentAtNs[packet->GetUid()] = Simulator::Now().GetNanoSeconds();
    g_apAppTxPkt[apIndex]++;
}

// v3.3.0: the AP radio logs each IDLE interval when the medium turns busy. A gap longer than a SIFS-sized
// pause is a backoff gap; its idle slots are (gap - AIFS(BE) = SIFS + 3 slots = 43 us) / 9 us, floored.
// v4.1.0 --phyDurations (diagnostic, measures Ts and Tc): histogram of AP 1's PHY state durations in whole microseconds.
// Keys: TX, RX_OK, RX_ERR, CCA_BUSY and IDLE_AFTER_<previous state>. ns-3 logs TX and RX when they start and IDLE /
// CCA_BUSY when they end, and fires RxOk / RxError at the end of a reception, so the previous state is known at each IDLE.
bool g_phyDur = false;
std::map<std::pair<std::string, int64_t>, uint64_t> g_phyDurHist;
std::string g_phyDurPrev = "START";
int64_t g_phyDurRxUs = -1; // duration of the reception in progress

void phyDurRxEnd(bool ok)
{
    if (g_phyDurRxUs < 0)
        return;
    g_phyDurPrev = ok ? "RX_OK" : "RX_ERR";
    g_phyDurHist[std::make_pair(g_phyDurPrev, g_phyDurRxUs)]++;
    g_phyDurRxUs = -1;
}

void phyDurRxOk(Ptr<const Packet> packet, double snr, WifiMode mode, WifiPreamble preamble)
{
    phyDurRxEnd(true);
}

void phyDurRxError(Ptr<const Packet> packet, double snr)
{
    phyDurRxEnd(false);
}

void phyDurState(Time duration, WifiPhyState state)
{
    const int64_t us = (duration.GetNanoSeconds() + 500) / 1000;
    if (state == WifiPhyState::RX)
    {
        g_phyDurRxUs = us; // classified as RX_OK / RX_ERR when it ends
        return;
    }
    if (state == WifiPhyState::IDLE)
    {
        g_phyDurHist[std::make_pair("IDLE_AFTER_" + g_phyDurPrev, us)]++;
        return;
    }
    g_phyDurPrev = state == WifiPhyState::TX ? "TX" : state == WifiPhyState::CCA_BUSY ? "CCA_BUSY" : "OTHER";
    g_phyDurHist[std::make_pair(g_phyDurPrev, us)]++;
}

void phyDurPrint()
{
    for (const auto &kv : g_phyDurHist)
        NS_LOG_UNCOND("PHYDUR " << kv.first.first << " " << kv.first.second << " " << kv.second);
}

void apPhyState(uint32_t ap, Time start, Time duration, WifiPhyState state)
{
    if (g_phyDur && ap == 0)
        phyDurState(duration, state);
    if (state != WifiPhyState::IDLE || duration <= MicroSeconds(20))
        return;
    int64_t extra = duration.GetNanoSeconds() - 43000;
    uint64_t slots = extra > 0 ? extra / 9000 : 0;
    g_apIdleSlots[ap] += slots;
    g_apIdleGaps[ap]++;
    if (!g_idleSense)
        return;
    g_apSumSlots[ap] += slots;
    if (++g_apNTrans[ap] >= g_idleMaxTrans)
    {
        double n = (double)g_apSumSlots[ap] / g_apNTrans[ap];
        double &cw = g_idleCw[ap];
        cw = n < g_idleTarget ? cw * g_idleUp : 2.0 * cw / (2.0 + g_idleEps * cw);
        cw = std::min(1024.0, std::max(16.0, cw));
        g_apSumSlots[ap] = 0;
        g_apNTrans[ap] = 0;
    }
}

// --extraTraces: data frames decoded by AP radio `apIndex` and addressed to it (Retry bit, sender).
void apSnifferRx(uint32_t apIndex, Ptr<const Packet> packet, uint16_t, WifiTxVector, MpduInfo, SignalNoiseDbm)
{
    WifiMacHeader hdr;
    Ptr<Packet> copy = packet->Copy();
    uint8_t delim[4] = {0, 0, 0, 0};
    if (copy->GetSize() > 4)
        copy->CopyData(delim, 4);
    if (delim[3] == 0x4e)
        copy->RemoveAtStart(4); // A-MPDU subframe delimiter (4 bytes, signature 0x4e) precedes the MAC header in the sniffer packet
    if (copy->GetSize() < hdr.GetSerializedSize() || copy->PeekHeader(hdr) == 0 || !hdr.IsData() || hdr.GetAddr1() != g_apMac[apIndex])
        return;
    g_apDataRx[apIndex]++;
    if (hdr.IsRetry())
        g_apRetryRx[apIndex]++;
    g_apActiveSta[apIndex].insert(hdr.GetAddr2());
}

void apTxDataFailed(uint32_t apIndex, Mac48Address)
{
    g_apTxFail[apIndex]++;
}

// Hook the per-AP counters. Sinks live on the AP node, OnOff sources on its STAs, and every
// wifi device belongs to exactly one BSS, so each trace source maps to exactly one AP index.
void connectPerApStats(NodeContainer wifiApNode, std::vector<NodeContainer> apStaNodes)
{
    g_apRxPkt.assign(wifiApNode.GetN(), 0);
    g_apPhyTxPkt.assign(wifiApNode.GetN(), 0);
    g_apAppTxPkt.assign(wifiApNode.GetN(), 0);
    g_apHistory.assign(wifiApNode.GetN(), std::deque<float>());
    g_apLoss.assign(wifiApNode.GetN(), 0.0f);
    g_apReward.assign(wifiApNode.GetN(), 0.0f);
    g_apRxDelta.assign(wifiApNode.GetN(), 0);
    g_apTxDelta.assign(wifiApNode.GetN(), 0);
    g_apLastRx.assign(wifiApNode.GetN(), 0);
    g_apLastTx.assign(wifiApNode.GetN(), 0);
    g_apIdleSlots.assign(wifiApNode.GetN(), 0);
    g_apIdleGaps.assign(wifiApNode.GetN(), 0);
    g_apBladeIdle.assign(wifiApNode.GetN(), 0);
    g_apBladeGaps.assign(wifiApNode.GetN(), 0);
    g_apIdleMean.assign(wifiApNode.GetN(), 0.0f);
    g_apDataRx.assign(wifiApNode.GetN(), 0);
    g_apRetryRx.assign(wifiApNode.GetN(), 0);
    g_apTxFail.assign(wifiApNode.GetN(), 0);
    g_apActiveSta.assign(wifiApNode.GetN(), std::set<Mac48Address>());
    g_apMac.assign(wifiApNode.GetN(), Mac48Address());
    g_apRetryRate.assign(wifiApNode.GetN(), 0.0f);
    g_apActive.assign(wifiApNode.GetN(), 0);
    g_apTxFailStep.assign(wifiApNode.GetN(), 0);
    g_apDelayWin.assign(wifiApNode.GetN(), std::vector<double>());
    g_apDelayMean.assign(wifiApNode.GetN(), 0.0f);
    g_apDelayP95.assign(wifiApNode.GetN(), 0.0f);
    g_apDelayN.assign(wifiApNode.GetN(), 0);
    g_idleCw.assign(wifiApNode.GetN(), 16.0);
    g_apSumSlots.assign(wifiApNode.GetN(), 0);
    g_apNTrans.assign(wifiApNode.GetN(), 0);

    for (uint32_t apIndex = 0; apIndex < wifiApNode.GetN(); ++apIndex)
    {
        Ptr<Node> apNode = wifiApNode.Get(apIndex);
        for (uint32_t appIndex = 0; appIndex < apNode->GetNApplications(); ++appIndex)
        {
            Ptr<UdpServer> server = DynamicCast<UdpServer>(apNode->GetApplication(appIndex));
            if (server)
                server->TraceConnectWithoutContext("Rx", MakeBoundCallback(&packetReceivedAp, apIndex));
        }

        NodeContainer bss(apNode);
        bss.Add(apStaNodes.at(apIndex));
        for (uint32_t n = 0; n < bss.GetN(); ++n)
        {
            Ptr<Node> node = bss.Get(n);
            for (uint32_t d = 0; d < node->GetNDevices(); ++d)
            {
                Ptr<WifiNetDevice> dev = DynamicCast<WifiNetDevice>(node->GetDevice(d));
                if (dev)
                {
                    dev->GetPhy()->TraceConnectWithoutContext("PhyTxBegin", MakeBoundCallback(&packetSentPhyAp, apIndex));
                    if (g_extraTraces)
                    {
                        if (n == 0)
                        {
                            g_apMac[apIndex] = Mac48Address::ConvertFrom(dev->GetAddress());
                            dev->GetPhy()->TraceConnectWithoutContext("MonitorSnifferRx", MakeBoundCallback(&apSnifferRx, apIndex));
                        }
                        dev->GetRemoteStationManager()->TraceConnectWithoutContext("MacTxDataFailed", MakeBoundCallback(&apTxDataFailed, apIndex));
                    }
                    if (n == 0 && (g_idleSense || g_obsIdle || g_extraTraces || g_phyDur)) // AP radio only: sensing stays local to the AP
                    {
                        PointerValue st;
                        dev->GetPhy()->GetAttribute("State", st);
                        st.Get<WifiPhyStateHelper>()->TraceConnectWithoutContext("State", MakeBoundCallback(&apPhyState, apIndex));
                        if (g_phyDur && apIndex == 0)
                        {
                            st.Get<WifiPhyStateHelper>()->TraceConnectWithoutContext("RxOk", MakeCallback(&phyDurRxOk));
                            st.Get<WifiPhyStateHelper>()->TraceConnectWithoutContext("RxError", MakeCallback(&phyDurRxError));
                        }
                    }
                }
            }
            for (uint32_t appIndex = 0; appIndex < node->GetNApplications(); ++appIndex)
            {
                if (n > 0)
                {
                    // v4.2.0 downlink: the sinks live on the STAs and count towards the STA's own AP
                    Ptr<UdpServer> staServer = DynamicCast<UdpServer>(node->GetApplication(appIndex));
                    if (staServer)
                        staServer->TraceConnectWithoutContext("Rx", MakeBoundCallback(&packetReceivedAp, apIndex));
                }
                Ptr<OnOffApplication> source = DynamicCast<OnOffApplication>(node->GetApplication(appIndex));
                if (source)
                    source->TraceConnectWithoutContext("Tx", MakeBoundCallback(&packetSentAppAp, apIndex));
            }
        }
    }
}

// v3.4.0 diagnostic (only with --apHidden): successfully decoded frames per (receiving BSS, sending BSS),
// sender taken from the MAC header addr2 (frames without addr2, e.g. ACK, are not counted).
void snifferHeard(uint32_t rxBss, Ptr<const Packet> packet, uint16_t, WifiTxVector, MpduInfo, SignalNoiseDbm)
{
    WifiMacHeader hdr;
    Ptr<Packet> copy = packet->Copy();
    if (copy->GetSize() < hdr.GetSerializedSize() || copy->PeekHeader(hdr) == 0 || (!hdr.IsData() && !hdr.IsMgt()))
        return;
    std::map<Mac48Address, uint32_t>::const_iterator it = g_macBss.find(hdr.GetAddr2());
    if (it != g_macBss.end())
        g_heard[rxBss][it->second]++;
}

void connectHeardMatrix(NodeContainer wifiApNode, std::vector<NodeContainer> apStaNodes)
{
    uint32_t n = wifiApNode.GetN();
    g_heard.assign(n, std::vector<uint64_t>(n, 0));
    for (uint32_t b = 0; b < n; ++b)
    {
        NodeContainer bss(wifiApNode.Get(b));
        bss.Add(apStaNodes.at(b));
        for (uint32_t i = 0; i < bss.GetN(); ++i)
            for (uint32_t d = 0; d < bss.Get(i)->GetNDevices(); ++d)
            {
                Ptr<WifiNetDevice> dev = DynamicCast<WifiNetDevice>(bss.Get(i)->GetDevice(d));
                if (!dev)
                    continue;
                g_macBss[Mac48Address::ConvertFrom(dev->GetAddress())] = b;
                dev->GetPhy()->TraceConnectWithoutContext("MonitorSnifferRx", MakeBoundCallback(&snifferHeard, b));
            }
    }
}

// Loss (dB) seen by BSS rx for frames sent by BSS tx: 50 dB default unless an --apHidden entry covers that direction.
double linkLossDb(uint32_t rx, uint32_t tx)
{
    double loss = 50.0;
    for (const HiddenPair &hp : g_hiddenPairs)
        if ((hp.a == tx && hp.b == rx) || (hp.symmetric && hp.a == rx && hp.b == tx))
            loss = hp.lossDb;
    return loss;
}

// Loss thresholds of the pass/fail verdict at the default 16.02 dBm TX power: above 112 dB the frame is below the
// -96 dBm energy-detection threshold (must decode 0); at or below 80 dB it is strong (must decode some). Between
// them (graded links) the count is reported only, because decoding depends on the MCS.
const double kDeafLossDb = 112.0;
const double kStrongLossDb = 80.0;

// PASS when every direction with loss > kDeafLossDb decoded 0 frames and every direction with loss <= kStrongLossDb decoded some.
bool reportHeardMatrix()
{
    bool ok = true;
    uint32_t n = g_heard.size();
    for (uint32_t rx = 0; rx < n; ++rx)
        for (uint32_t tx = 0; tx < n; ++tx)
        {
            if (rx == tx)
                continue;
            double loss = linkLossDb(rx, tx);
            const char *kind = loss > kDeafLossDb ? " (hidden)" : (loss > kStrongLossDb ? " (graded)" : "");
            NS_LOG_UNCOND("Heard: BSS" << rx + 1 << " decoded " << g_heard[rx][tx] << " frames from BSS" << tx + 1 << " loss=" << loss << " dB" << kind);
            if (loss > kDeafLossDb)
                ok = ok && g_heard[rx][tx] == 0;
            else if (loss <= kStrongLossDb)
                ok = ok && g_heard[rx][tx] > 0;
        }
    return ok;
}

double jainFromValues(const std::vector<double> &values)
{
    double sum = 0.0, sumSq = 0.0;
    for (double v : values)
    {
        sum += v;
        sumSq += v * v;
    }
    return sumSq > 0.0 ? sum * sum / (values.size() * sumSq) : 0.0;
}

// v0.4.0 report: per-AP sent/received/loss/throughput, network totals and consistency checks.
bool reportPerApStats(NodeContainer wifiApNode, std::vector<uint32_t> apStaCounts, double elapsed)
{
    const double payloadBits = (1500 - 20 - 8 - 8) * 8.0;
    bool ok = true;
    uint64_t sumRx = 0, sumPhyTx = 0, sumAppTx = 0;
    double sumThr = 0.0;
    std::vector<double> apThr;

    NS_LOG_UNCOND("Per-AP statistics (v0.4.0), elapsed=" << elapsed << " s:");
    for (uint32_t apIndex = 0; apIndex < wifiApNode.GetN(); ++apIndex)
    {
        uint64_t rx = g_apRxPkt[apIndex], phyTx = g_apPhyTxPkt[apIndex], appTx = g_apAppTxPkt[apIndex];
        double thr = rx * payloadBits / elapsed / 1e6;
        double lossPhy = phyTx ? (double(phyTx) - rx) / phyTx : 0.0;
        double lossApp = appTx ? (double(appTx) - rx) / appTx : 0.0;

        uint64_t sinkRx = 0;
        std::vector<double> flowRx;
        for (uint32_t n = 0; n < g_apBss.at(apIndex).GetN(); ++n) // AP node = uplink sinks, STA nodes = downlink sinks (v4.2.0)
            for (uint32_t appIndex = 0; appIndex < g_apBss.at(apIndex).Get(n)->GetNApplications(); ++appIndex)
            {
                Ptr<UdpServer> server = DynamicCast<UdpServer>(g_apBss.at(apIndex).Get(n)->GetApplication(appIndex));
                if (server)
                {
                    sinkRx += server->GetReceived();
                    flowRx.push_back(server->GetReceived());
                }
            }
        bool sinkOk = g_apCountersReset || sinkRx == rx;
        bool apOk = sinkOk && rx <= appTx;
        ok = ok && apOk;

        NS_LOG_UNCOND("AP" << apIndex + 1 << " stas=" << apStaCounts.at(apIndex) << " sent_phy=" << phyTx << " sent_app=" << appTx
                           << " received=" << rx << " loss_phy=" << lossPhy << " loss_app=" << lossApp
                           << " throughput=" << thr << " Mbps jain_flows=" << jainFromValues(flowRx)
                           << " sinkMatch=" << (sinkOk ? "yes" : "NO"));
        sumRx += rx;
        sumPhyTx += phyTx;
        sumAppTx += appTx;
        sumThr += thr;
        apThr.push_back(thr);
    }
    double totalThr = g_rxPktNum * payloadBits / elapsed / 1e6;
    bool totalsOk = sumRx == g_rxPktNum && sumPhyTx == g_txPktNum;
    ok = ok && totalsOk;
    NS_LOG_UNCOND("Total sent_phy=" << g_txPktNum << " (sum of APs " << sumPhyTx << ") sent_app=" << sumAppTx
                                    << " received=" << g_rxPktNum << " (sum of APs " << sumRx << ")"
                                    << " aggregate_throughput=" << totalThr << " Mbps (sum of APs " << sumThr << ")"
                                    << " jain_aps=" << jainFromValues(apThr));
    NS_LOG_UNCOND("Per-AP statistics check: " << (ok ? "PASS" : "FAIL"));
    return ok;
}

std::vector<uint32_t> parseApStaCounts(std::string apStaCounts, int nWifi)
{
    std::vector<uint32_t> counts;
    std::stringstream ss(apStaCounts);
    std::string token;

    while (std::getline(ss, token, ','))
    {
        if (token.empty())
        {
            std::cout << "Invalid --apStaCounts: empty AP station count." << endl;
            exit(1);
        }

        int count = std::stoi(token);
        if (count <= 0)
        {
            std::cout << "Invalid --apStaCounts: station counts must be positive." << endl;
            exit(1);
        }
        counts.push_back(static_cast<uint32_t>(count));
    }

    if (counts.empty())
    {
        counts.push_back(static_cast<uint32_t>(nWifi));
    }

    return counts;
}

// --apCws: exactly one CW per AP, clamped to the same --cwLo..--cwHi range (default 16..1024) MyExecuteActions uses.
// --schedA / --schedB: comma-separated 1-based AP indices -> one flag per AP.
std::vector<bool> parseApList(std::string name, std::string arg, size_t apCount)
{
    std::vector<bool> on(apCount, false);
    std::stringstream ss(arg);
    std::string token;
    while (std::getline(ss, token, ','))
    {
        int ap = token.empty() ? 0 : std::stoi(token);
        if (ap < 1 || (size_t)ap > apCount)
        {
            std::cout << "Invalid --" << name << ": AP index must be 1.." << apCount << "." << endl;
            exit(1);
        }
        on[ap - 1] = true;
    }
    return on;
}

// v5.2.0: comma list of non-negative integers, one per AP (empty string = none)
std::vector<uint32_t> parseApList(const std::string &arg, size_t apCount, const char *name)
{
    std::vector<uint32_t> v;
    std::stringstream ss(arg);
    std::string token;
    while (std::getline(ss, token, ','))
        v.push_back(static_cast<uint32_t>(std::stoul(token)));
    if (!v.empty() && v.size() != apCount)
    {
        std::cout << "Invalid --" << name << ": need one value per AP." << endl;
        exit(1);
    }
    return v;
}

std::vector<uint32_t> parseApCws(std::string apCws, size_t apCount)
{
    std::vector<uint32_t> cws;
    std::stringstream ss(apCws);
    std::string token;

    while (std::getline(ss, token, ','))
    {
        if (token.empty())
        {
            std::cout << "Invalid --apCws: empty CW value." << endl;
            exit(1);
        }
        int cw = std::stoi(token);
        if (cw <= 0)
        {
            std::cout << "Invalid --apCws: CW values must be positive." << endl;
            exit(1);
        }
        cws.push_back(std::min<uint32_t>(g_cwHi, std::max<uint32_t>(g_cwLo, static_cast<uint32_t>(cw))));
    }

    if (!cws.empty() && cws.size() != apCount)
    {
        std::cout << "Invalid --apCws: got " << cws.size() << " values for " << apCount << " APs." << endl;
        exit(1);
    }
    return cws;
}

// --apHidden "1-3,2-4": 1-based BSS pairs that cannot hear each other (v3.4.0).
// v4.2.0 (ADR-0010): "a-b:dB" sets that symmetric pair's loss; "a>b:dB" sets only the a->b direction (one-way link).
// Without ":dB" the entry uses --hiddenLoss, so every v3.4.0 command line behaves as before.
std::vector<HiddenPair> parseApHidden(std::string apHidden, size_t apCount, double defaultLossDb)
{
    std::vector<HiddenPair> pairs;
    std::stringstream ss(apHidden);
    std::string token;

    while (std::getline(ss, token, ','))
    {
        std::string ends = token;
        double loss = defaultLossDb;
        size_t colon = token.find(':');
        if (colon != std::string::npos)
        {
            ends = token.substr(0, colon);
            std::string lossStr = token.substr(colon + 1);
            size_t used = 0;
            try
            {
                loss = std::stod(lossStr, &used);
            }
            catch (...)
            {
                used = 0;
            }
            if (lossStr.empty() || used != lossStr.size() || loss < 0.0 || loss > 400.0)
            {
                std::cout << "Invalid --apHidden: " << token << " has a bad loss; expected a-b:dB with 0 <= dB <= 400." << endl;
                exit(1);
            }
        }
        size_t dash = ends.find('-');
        bool symmetric = true;
        if (dash == std::string::npos)
        {
            dash = ends.find('>');
            symmetric = false;
        }
        if (dash == std::string::npos || dash == 0 || dash + 1 >= ends.size())
        {
            std::cout << "Invalid --apHidden: expected a-b, a-b:dB or a>b:dB entries, e.g. 1-3." << endl;
            exit(1);
        }
        int a = 0, b = 0;
        try
        {
            a = std::stoi(ends.substr(0, dash));
            b = std::stoi(ends.substr(dash + 1));
        }
        catch (...)
        {
            std::cout << "Invalid --apHidden: " << token << " is not two AP numbers." << endl;
            exit(1);
        }
        if (a < 1 || b < 1 || a == b || a > static_cast<int>(apCount) || b > static_cast<int>(apCount))
        {
            std::cout << "Invalid --apHidden: " << token << " is not two different APs in 1.." << apCount << "." << endl;
            exit(1);
        }
        HiddenPair hp;
        hp.a = static_cast<uint32_t>(a - 1);
        hp.b = static_cast<uint32_t>(b - 1);
        hp.lossDb = loss;
        hp.symmetric = symmetric;
        pairs.push_back(hp);
    }
    return pairs;
}

// --apLoads: exactly one per-STA offered load (Mbps) per AP.
// --staSchedule=ap:first-last:start:stop/...  (0-based AP and STA indices, STA range inclusive, seconds)
std::vector<StaWindow> g_staSchedule;
std::vector<StaWindow> parseStaSchedule(std::string arg, const std::vector<uint32_t> &counts)
{
    std::vector<StaWindow> out;
    std::stringstream ss(arg);
    std::string tok;
    while (std::getline(ss, tok, '/'))
    {
        unsigned ap, first, last;
        double start, stop;
        if (sscanf(tok.c_str(), "%u:%u-%u:%lf:%lf", &ap, &first, &last, &start, &stop) != 5 || ap >= counts.size() || first > last ||
            last >= counts[ap] || start < 0 || stop <= start)
        {
            std::cout << "Invalid --staSchedule entry '" << tok << "' (want ap:first-last:start:stop within the AP's STAs)." << endl;
            exit(1);
        }
        out.push_back({ap, first, last, start, stop});
    }
    return out;
}

std::vector<double> parseApLoads(std::string apLoads, size_t apCount)
{
    std::vector<double> loads;
    std::stringstream ss(apLoads);
    std::string token;

    while (std::getline(ss, token, ','))
    {
        double load = token.empty() ? -1.0 : std::stod(token);
        if (load <= 0.0)
        {
            std::cout << "Invalid --apLoads: loads must be positive numbers." << endl;
            exit(1);
        }
        loads.push_back(load);
    }

    if (!loads.empty() && loads.size() != apCount)
    {
        std::cout << "Invalid --apLoads: got " << loads.size() << " values for " << apCount << " APs." << endl;
        exit(1);
    }
    return loads;
}

// --apDir: one of u (uplink), d (downlink), b (both) per AP.
std::vector<char> parseApDir(std::string arg, size_t apCount)
{
    std::vector<char> dirs;
    std::stringstream ss(arg);
    std::string token;
    while (std::getline(ss, token, ','))
    {
        if (token != "u" && token != "d" && token != "b")
        {
            std::cout << "Invalid --apDir entry '" << token << "' (want u, d or b)." << endl;
            exit(1);
        }
        dirs.push_back(token[0]);
    }
    if (!dirs.empty() && dirs.size() != apCount)
    {
        std::cout << "Invalid --apDir: got " << dirs.size() << " values for " << apCount << " APs." << endl;
        exit(1);
    }
    return dirs;
}

void logTopology(NodeContainer wifiStaNode, NodeContainer wifiApNode, std::vector<NodeContainer> apStaNodes)
{
    NS_LOG_UNCOND("Multi-AP topology:");
    NS_LOG_UNCOND("--apCount: " << wifiApNode.GetN());
    NS_LOG_UNCOND("--totalStaCount: " << wifiStaNode.GetN());

    for (uint32_t apIndex = 0; apIndex < wifiApNode.GetN(); ++apIndex)
    {
        NS_LOG_UNCOND("AP" << apIndex + 1 << " nodeId=" << wifiApNode.Get(apIndex)->GetId()
                           << " staCount=" << apStaNodes.at(apIndex).GetN());
        for (uint32_t staIndex = 0; staIndex < apStaNodes.at(apIndex).GetN(); ++staIndex)
        {
            NS_LOG_UNCOND("AP" << apIndex + 1 << " STA" << staIndex + 1
                               << " nodeId=" << apStaNodes.at(apIndex).Get(staIndex)->GetId());
        }
    }
}

void set_phy(std::vector<uint32_t> apStaCounts, int guardInterval, NodeContainer &wifiStaNode, NodeContainer &wifiApNode, YansWifiPhyHelper &phy)
{
    Ptr<MatrixPropagationLossModel> lossModel = CreateObject<MatrixPropagationLossModel>();
    lossModel->SetDefaultLoss(50);
    g_lossModel = lossModel;

    uint32_t totalStaCount = 0;
    for (uint32_t count : apStaCounts)
    {
        totalStaCount += count;
    }

    wifiStaNode.Create(totalStaCount);
    wifiApNode.Create(apStaCounts.size());

    YansWifiChannelHelper channel = YansWifiChannelHelper::Default();
    Ptr<YansWifiChannel> chan = channel.Create();
    chan->SetPropagationLossModel(lossModel);
    chan->SetPropagationDelayModel(CreateObject<ConstantSpeedPropagationDelayModel>());

    phy = YansWifiPhyHelper::Default();
    phy.SetChannel(chan);

    // Set guard interval
    phy.Set("GuardInterval", TimeValue(NanoSeconds(guardInterval)));
}

void set_nodes(int channelWidth,
               int rng,
               int32_t simSeed,
               std::vector<uint32_t> apStaCounts,
               NodeContainer wifiStaNode,
               NodeContainer wifiApNode,
               YansWifiPhyHelper phy,
               WifiMacHelper mac,
               WifiHelper wifi,
               NetDeviceContainer &apDevice,
               std::vector<NodeContainer> &apStaNodes)
{
    NetDeviceContainer staDevice;
    uint32_t staOffset = 0;
    apStaNodes.clear();

    for (uint32_t apIndex = 0; apIndex < apStaCounts.size(); ++apIndex)
    {
        NodeContainer staGroup;
        for (uint32_t staIndex = 0; staIndex < apStaCounts.at(apIndex); ++staIndex)
        {
            staGroup.Add(wifiStaNode.Get(staOffset++));
        }
        apStaNodes.push_back(staGroup);

        Ssid ssid = Ssid("oscar-ap-" + std::to_string(apIndex + 1));
        mac.SetType("ns3::StaWifiMac",
                    "Ssid", SsidValue(ssid),
                    "ActiveProbing", BooleanValue(false),
                    "MaxMissedBeacons", UintegerValue(g_staMaxMissedBeacons),
                    "BE_MaxAmpduSize", UintegerValue(g_staAmpdu));
        staDevice.Add(wifi.Install(phy, mac, staGroup));

        NodeContainer apGroup;
        apGroup.Add(wifiApNode.Get(apIndex));
        // Identical beacon times make multiple APs collide on every beacon; jitter only when >1 AP
        // so the single-AP baseline stays unchanged.
        // v5.0.0: the AP attribute is set only when --apAmpdu >= 0. Left unset the AP aggregates nothing (measured:
        // identical to --apAmpdu=0), so the old default is kept byte for byte; --apAmpdu=65535 turns it on.
        if (g_apAmpdu >= 0)
            mac.SetType("ns3::ApWifiMac",
                        "EnableBeaconJitter", BooleanValue(apStaCounts.size() > 1),
                        "Ssid", SsidValue(ssid),
                        "BE_MaxAmpduSize", UintegerValue(g_apAmpdu));
        else
            mac.SetType("ns3::ApWifiMac",
                        "EnableBeaconJitter", BooleanValue(apStaCounts.size() > 1),
                        "Ssid", SsidValue(ssid));
        apDevice.Add(wifi.Install(phy, mac, apGroup));
    }

    // Set channel width
    Config::Set("/NodeList/*/DeviceList/*/$ns3::WifiNetDevice/Phy/ChannelWidth", UintegerValue(channelWidth));

    if (g_beTxopUs > 0)
        Config::Set("/NodeList/*/DeviceList/*/$ns3::WifiNetDevice/Mac/BE_Txop/TxopLimit", TimeValue(MicroSeconds(g_beTxopUs)));

    // mobility.
    MobilityHelper mobility;
    Ptr<ListPositionAllocator> positionAlloc = CreateObject<ListPositionAllocator>();

    for (uint32_t apIndex = 0; apIndex < apStaCounts.size(); ++apIndex)
    {
        positionAlloc->Add(Vector(apIndex * 50.0, 0.0, 0.0));
    }
    for (uint32_t apIndex = 0; apIndex < apStaCounts.size(); ++apIndex)
    {
        double baseX = apIndex * 50.0;
        for (uint32_t staIndex = 0; staIndex < apStaCounts.at(apIndex); ++staIndex)
        {
            double x = baseX + (static_cast<int>(staIndex % 10) - 4.5);
            double y = 3.0 + static_cast<int>(staIndex / 10) * 2.0;
            positionAlloc->Add(Vector(x, y, 0.0));
        }
    }
    mobility.SetPositionAllocator(positionAlloc);

    mobility.SetMobilityModel("ns3::ConstantPositionMobilityModel");

    mobility.Install(wifiApNode);
    mobility.Install(wifiStaNode);

    // v3.4.0: hidden BSS pairs. SetLoss needs the mobility models, so it runs here, after Install.
    // Default (no --apHidden): no SetLoss call, every pair keeps the 50 dB default.
    for (const HiddenPair &hp : g_hiddenPairs)
    {
        NodeContainer bssA(wifiApNode.Get(hp.a));
        bssA.Add(apStaNodes.at(hp.a));
        NodeContainer bssB(wifiApNode.Get(hp.b));
        bssB.Add(apStaNodes.at(hp.b));
        for (uint32_t i = 0; i < bssA.GetN(); ++i)
            for (uint32_t j = 0; j < bssB.GetN(); ++j)
                g_lossModel->SetLoss(bssA.Get(i)->GetObject<MobilityModel>(), bssB.Get(j)->GetObject<MobilityModel>(), hp.lossDb, hp.symmetric);
    }
    /* Internet stack*/
    InternetStackHelper stack;
    stack.Install(wifiApNode);
    stack.Install(wifiStaNode);

    Ipv4AddressHelper address;
    address.SetBase("192.168.1.0", "255.255.255.0");
    Ipv4InterfaceContainer staNodeInterface;
    Ipv4InterfaceContainer apNodeInterface;

    staNodeInterface = address.Assign(staDevice);
    apNodeInterface = address.Assign(apDevice);

    logTopology(wifiStaNode, wifiApNode, apStaNodes);

    // v0.5.0: one BSS (AP + its STAs) per AP index, each with its own CW.
    g_apBss.clear();
    for (uint32_t apIndex = 0; apIndex < apStaCounts.size(); ++apIndex)
    {
        NodeContainer bss(wifiApNode.Get(apIndex)); // AP first: checkApCw relies on it
        bss.Add(apStaNodes.at(apIndex));
        g_apBss.push_back(bss);
    }
    g_apCwMin.assign(g_apBss.size(), 0);
    g_apCwMax.assign(g_apBss.size(), 0);

    if (dry_run)
        NS_LOG_UNCOND("Default CW");
    for (uint32_t apIndex = 0; apIndex < g_apBss.size(); ++apIndex)
    {
        if (dry_run)
            setApCw(apIndex, 16, 1024);
        else if (!g_apCwOverride.empty() && g_cwMinOnly)
            setApCw(apIndex, g_apCwOverride.at(apIndex), std::max(g_apCwOverride.at(apIndex), 1023u)); // v4.1.0: static CWmin, BEB doubling kept
        else if (!g_apCwOverride.empty())
            setApCw(apIndex, staticCwAt(apIndex, 0), staticCwAt(apIndex, 0));
        else if (CW == 0 && g_apBss.size() > 1)
            setApCw(apIndex, 16, 1024); // v2.0.0: CW 0/0 (no backoff) starves most STAs during warm-up; start like BEB until the first action
        else
            setApCw(apIndex, CW, CW);
    }
    // v5.2.0 (ADR-0011): AP-node-only BE access parameters, after the BSS-wide CW. Default: nothing changes.
    for (uint32_t apIndex = 0; apIndex < g_apBss.size(); ++apIndex)
    {
        std::string path = beTxopPath(g_apBss.at(apIndex).Get(0)->GetId());
        if (!g_apOwnCw.empty() && g_apOwnCw.at(apIndex) > 0)
        {
            Config::Set(path + "/MinCw", UintegerValue(g_apOwnCw.at(apIndex)));
            Config::Set(path + "/MaxCw", UintegerValue(g_apOwnCw.at(apIndex)));
        }
        if (!g_apAifsn.empty() && g_apAifsn.at(apIndex) > 0)
            Config::Set(path + "/Aifsn", UintegerValue(g_apAifsn.at(apIndex)));
        if (!g_apTxopUs.empty() && g_apTxopUs.at(apIndex) > 0)
            Config::Set(path + "/TxopLimit", TimeValue(MicroSeconds(g_apTxopUs.at(apIndex))));
    }
}

void set_sim(bool tracing, bool dry_run, bool disableGym, int warmup, uint32_t openGymPort, YansWifiPhyHelper phy, NetDeviceContainer apDevice, int end_delay, Ptr<FlowMonitor> &monitor, FlowMonitorHelper &flowmon)
{
    if (g_extraTraces)
        flowmon.SetMonitorAttribute("DelayBinWidth", DoubleValue(0.0002)); // 0.2 ms bins for the per-AP delay percentiles
    monitor = flowmon.InstallAll();
    monitor->SetAttribute("StartTime", TimeValue(Seconds(warmup)));

    if (tracing)
    {
        phy.SetPcapDataLinkType(WifiPhyHelper::DLT_IEEE802_11_RADIO);
        for (uint32_t apIndex = 0; apIndex < apDevice.GetN(); ++apIndex)
        {
            phy.EnablePcap("cw-ap" + std::to_string(apIndex + 1), apDevice.Get(apIndex));
        }
    }

    if (!disableGym)
    {
        Ptr<OpenGymInterface> openGymInterface = CreateObject<OpenGymInterface>(openGymPort);
        openGymInterface->SetGetActionSpaceCb(MakeCallback(&MyGetActionSpace));
        openGymInterface->SetGetObservationSpaceCb(MakeCallback(&MyGetObservationSpace));
        openGymInterface->SetGetGameOverCb(MakeCallback(&MyGetGameOver));
        openGymInterface->SetGetObservationCb(MakeCallback(&MyGetObservation));
        openGymInterface->SetGetRewardCb(MakeCallback(&MyGetReward));
        openGymInterface->SetGetExtraInfoCb(MakeCallback(&MyGetExtraInfo));
        openGymInterface->SetExecuteActionsCb(MakeCallback(&MyExecuteActions));

        if (non_zero_start)
        {
            Simulator::Schedule(Seconds(1.0), &recordHistory);
            Simulator::Schedule(Seconds(envStepTime * history_length + 1.0), &ScheduleNextStateRead, envStepTime, openGymInterface);
        }
        else
        {
            Simulator::Schedule(Seconds(1.0), &ScheduleNextStateRead, envStepTime, openGymInterface);
        }
    }
    else
    {
        NS_LOG_UNCOND("OpenGym disabled");
    }


    Simulator::Stop(Seconds(simulationTime + end_delay + 1.0 + envStepTime*(history_length+1)));

    NS_LOG_UNCOND("Simulation started");
    Simulator::Run();
    if (g_phyDur)
        phyDurPrint();
}

// STA node id -> BSSID of the AP it last associated with, and per-STA DeAssoc counts.
std::map<uint32_t, Mac48Address> g_staBssid;
std::map<uint32_t, uint32_t> g_staDeAssocCount;
std::map<uint32_t, double> g_staFirstAssoc; // STA node id -> time of first association

uint32_t nodeIdFromContext(std::string context)
{
    const std::string key = "/NodeList/";
    size_t start = context.find(key);
    if (start == std::string::npos)
    {
        std::cout << "Unexpected trace context: " << context << endl;
        exit(1);
    }
    return static_cast<uint32_t>(std::stoul(context.substr(start + key.size())));
}

void staAssociated(std::string context, Mac48Address bssid)
{
    uint32_t nodeId = nodeIdFromContext(context);
    g_staBssid[nodeId] = bssid;
    if (!g_staFirstAssoc.count(nodeId))
        g_staFirstAssoc[nodeId] = Simulator::Now().GetSeconds();
    if (g_staDeAssocCount.count(nodeId))
    {
        std::cout << "STA nodeId=" << nodeId << " re-associated with " << bssid << " at t=" << Simulator::Now().GetSeconds() << "s" << endl;
    }
}

void staDeAssociated(std::string context, Mac48Address bssid)
{
    uint32_t nodeId = nodeIdFromContext(context);
    g_staDeAssocCount[nodeId]++;
    std::cout << "STA nodeId=" << nodeId << " deassociated from " << bssid << " at t=" << Simulator::Now().GetSeconds() << "s" << endl;
}

// Log-only v0.3.0 checks: every STA associated with exactly its own AP.
bool reportAssociation(std::vector<NodeContainer> apStaNodes, NetDeviceContainer apDevice)
{
    bool ok = true;
    for (uint32_t apIndex = 0; apIndex < apStaNodes.size(); ++apIndex)
    {
        Mac48Address apBssid = Mac48Address::ConvertFrom(apDevice.Get(apIndex)->GetAddress());
        uint32_t associated = 0, mismatched = 0, unassociated = 0, deassoc = 0;
        for (uint32_t staIndex = 0; staIndex < apStaNodes.at(apIndex).GetN(); ++staIndex)
        {
            uint32_t nodeId = apStaNodes.at(apIndex).Get(staIndex)->GetId();
            std::map<uint32_t, Mac48Address>::const_iterator it = g_staBssid.find(nodeId);
            if (it == g_staBssid.end())
                ++unassociated;
            else if (it->second == apBssid)
                ++associated;
            else
                ++mismatched;
            if (g_staDeAssocCount.count(nodeId))
                deassoc += g_staDeAssocCount[nodeId];
        }
        double latest = 0.0;
        uint32_t after1s = 0;
        for (uint32_t staIndex = 0; staIndex < apStaNodes.at(apIndex).GetN(); ++staIndex)
        {
            std::map<uint32_t, double>::const_iterator f = g_staFirstAssoc.find(apStaNodes.at(apIndex).Get(staIndex)->GetId());
            if (f == g_staFirstAssoc.end())
                continue;
            latest = std::max(latest, f->second);
            if (f->second > 1.0)
                ++after1s;
        }
        NS_LOG_UNCOND("AP" << apIndex + 1 << " first association: latest=" << latest << "s after1s=" << after1s);
        NS_LOG_UNCOND("AP" << apIndex + 1 << " association: ok=" << associated << "/" << apStaNodes.at(apIndex).GetN()
                           << " wrongAp=" << mismatched << " unassociated=" << unassociated << " deassoc=" << deassoc);
        ok = ok && mismatched == 0 && unassociated == 0;
    }
    return ok;
}

void signalHandler(int signum)
{
    cout << "Interrupt signal " << signum << " received.\n";
    exit(signum);
}

int main(int argc, char *argv[])
{
    int nWifi = 5;
    bool tracing = false;
    bool useRts = false;
    string staScheduleArg;
    int mcs = 11;
    int channelWidth = 20;
    int guardInterval = 800;
    string offeredLoad = "150";
    int port = 1025;
    string outputCsv = "cw.csv";
    string scenario = "basic";
    string apStaCountsArg = "";
    string apCwsArg = "";
    string apOwnCwArg = "", apAifsnArg = "", apTxopArg = "";
    string schedAArg = "";
    string schedBArg = "";
    string apHiddenArg = "";
    string apLoadsArg = "";
    string apDirArg = "";
    dry_run = false;

    int rng = 1;
    int warmup = 1;

    uint32_t openGymPort = 5555;
    int32_t simSeed = -1;

    signal(SIGTERM, signalHandler);
    outfile << "SimulationTime,CW" << endl;

    CommandLine cmd;
    cmd.AddValue("openGymPort", "Specify port number. Default: 5555", openGymPort);
    cmd.AddValue("CW", "Value of Contention Window", CW);
    cmd.AddValue("historyLength", "Length of history window", history_length);
    cmd.AddValue("nWifi", "Number of wifi 802.11ax STA devices", nWifi);
    cmd.AddValue("verbose", "Tell echo applications to log if true", verbose);
    cmd.AddValue("tracing", "Enable pcap tracing", tracing);
    cmd.AddValue("rng", "Number of RngRun", rng);
    cmd.AddValue("simTime", "Simulation time in seconds. Default: 10s", simulationTime);
    cmd.AddValue("envStepTime", "Step time in seconds. Default: 0.1s", envStepTime);
    cmd.AddValue("agentType", "Type of agent actions: discrete, continuous", type);
    cmd.AddValue("nonZeroStart", "Start only after history buffer is filled", non_zero_start);
    cmd.AddValue("scenario", "Scenario for analysis: basic, convergence, reaction", scenario);
    cmd.AddValue("dryRun", "Execute scenario with BEB and no agent interaction", dry_run);
    cmd.AddValue("disableGym", "Run ns-3 without OpenGym/ZMQ interaction", disable_gym);
    cmd.AddValue("apStaCounts", "Comma-separated station counts per AP, e.g. 20,40. Default: empty = single AP with nWifi stations", apStaCountsArg);
    cmd.AddValue("cwMinOnly", "Multi-AP agent actions set MinCw only; MaxCw stays 1023 so BEB doubling is kept. Default: false (MinCw = MaxCw = action)", g_cwMinOnly);
    cmd.AddValue("apHidden", "Comma-separated 1-based AP pairs whose BSSs cannot hear each other, e.g. 1-3 (3-AP chain). v4.2.0: a-b:dB sets that pair's loss (graded), a>b:dB sets only the a->b direction (one-way). Default: empty = one collision domain", apHiddenArg);
    cmd.AddValue("hiddenLoss", "Path loss in dB between hidden BSS pairs. Default: 200", g_hiddenLossDb);
    cmd.AddValue("apLoads", "Comma-separated per-STA offered load in Mbps per AP, e.g. 150,150,5 (one per AP). Default: empty = offeredLoad for every AP", apLoadsArg);
    cmd.AddValue("apDir", "v4.2.0: comma-separated traffic direction per AP: u = uplink STA->AP (default), d = downlink AP->STA, b = both (the per-STA load in each direction), e.g. u,d,b. Default: empty = every AP uplink", apDirArg);
    cmd.AddValue("idleSense", "v3.3.0: per-AP IdleSense AIMD on CW from the AP's own idle-slot count (multi-AP; use with dryRun=true for the non-RL baseline). Default: false", g_idleSense);
    cmd.AddValue("idleTarget", "IdleSense target mean idle slots per backoff gap. Default: 5.68", g_idleTarget);
    cmd.AddValue("idleEps", "IdleSense eps in CW = 2 CW / (2 + eps CW) (applied when idle >= target). Default: 0.001", g_idleEps);
    cmd.AddValue("idleUp", "IdleSense multiplicative CW increase 1/alpha (applied when idle < target). Default: 1.2", g_idleUp);
    cmd.AddValue("idleMaxTrans", "IdleSense observed transmission attempts per CW update. Default: 5", g_idleMaxTrans);
    cmd.AddValue("residual", "v3.3.0: agent action is a Delta log2(CW) in [-2, 2] around the IdleSense CW (needs --idleSense and an agent). Default: false", g_residual);
    cmd.AddValue("staSchedule", "v3.5.0: per-STA on/off windows ap:first-last:start:stop[/...] (0-based, simulated seconds; outside the window those STAs are silent). Default: empty = always on", staScheduleArg);
    cmd.AddValue("useRts", "v3.5.0: enable RTS/CTS for every frame (RtsCtsThreshold=0). Default: false", useRts);
    cmd.AddValue("rewardNorm", "v3.5.0: fixed per-STA reward divisor in Mbps (multi-AP). Default: 0 = per-AP offered load", g_rewardNormMbps);
    cmd.AddValue("extraTraces", "v3.5.0: append retry rate, active STAs and failed data attempts to each per-AP info record. Default: false", g_extraTraces);
    cmd.AddValue("bladeCounts", "v3.8.0: append the AP's per-step idle-slot sum and backoff-gap count (BLADE N_idle, N_tx) to each per-AP info record, after all other fields (needs --extraTraces). Default: false", g_bladeCounts);
    cmd.AddValue("delayWindow", "v3.8.0: per-AP delay mean / p95 (ms) over windows of this many simulated seconds, appended to each per-AP info record after txfail (needs --extraTraces). Default: 0 = off", g_delayWindow);
    cmd.AddValue("obsIdle", "v3.3.0: per-AP observation = mean idle slots / 20 (clipped to 1) instead of the loss ratio. Default: false", g_obsIdle);
    cmd.AddValue("apCws", "Comma-separated fixed CW per AP, e.g. 32,256 (one per AP, clamped 16..1024). Ignored when dryRun=true. Default: empty = every AP uses CW", apCwsArg);
    cmd.AddValue("cwLo", "v4.1.0: lower CW clamp for --apCws and multi-AP agent actions. Default: 16", g_cwLo);
    cmd.AddValue("cwHi", "v4.1.0: upper CW clamp for --apCws and multi-AP agent actions (at most 32767). Default: 1024", g_cwHi);
    cmd.AddValue("cwHold", "v4.1.0: with --apCws, rewrite each AP's CW to its BSS every env step so STAs keep the exact value (needs Gym stepping). Default: false", g_cwHold);
    cmd.AddValue("cwGateC", "v4.1.0 Gate C: apply multi-AP agent CW actions only every --gateCEvery steps and rounded down to 2^k-1. Default: false", g_cwGateC);
    cmd.AddValue("gateCEvery", "v4.1.0: update period in env steps for --cwGateC. Default: 10", g_gateCEvery);
    cmd.AddValue("schedA", "v4.1.0: two-phase CW schedule for --apCws runs: 1-based APs that use their CW in phase A; the others use --schedMuteCw. Default: empty = no schedule", schedAArg);
    cmd.AddValue("schedB", "v4.1.0: 1-based APs that use their CW in phase B. Default: empty = the APs not in --schedA", schedBArg);
    cmd.AddValue("schedPeriodSteps", "v4.1.0: schedule period in env steps", g_schedPeriodSteps);
    cmd.AddValue("schedASteps", "v4.1.0: length of phase A in env steps (phase A starts each period)", g_schedASteps);
    cmd.AddValue("schedMuteCw", "v4.1.0: CW of an AP outside its phase. Default: 32767", g_schedMuteCw);
    cmd.AddValue("phyDurations", "v4.1.0 diagnostic: print a histogram of AP 1's PHY state durations (PHYDUR lines) at the end. Default: false", g_phyDur);
    cmd.AddValue("seed", "Random seed", simSeed);
    cmd.AddValue("trafficStart", "Diagnostic: time (s) at which the data sources start. Default: 0", g_trafficStartTime);
    cmd.AddValue("staMaxMissedBeacons", "Diagnostic: StaWifiMac MaxMissedBeacons. Default: 10 (ns-3 default)", g_staMaxMissedBeacons);
    cmd.AddValue("cwReadbackEvery", "Log STA CW readback every N seconds (diagnostic). Default: 0 = off", g_cwReadbackEvery);
    cmd.AddValue("staAmpdu", "STA A-MPDU max bytes (0 = off). Default: 0", g_staAmpdu);
    cmd.AddValue("apAmpdu", "AP A-MPDU max bytes (0 = off, 65535 = on). Default: -1 = not set, which behaves like 0 (v4.2.0)", g_apAmpdu);
    cmd.AddValue("addBaVo", "v5.0.0 (ADR-0011): send ADDBA responses through AC_VO so a saturated BE queue cannot starve them. Default: false", g_addBaVo);
    cmd.AddValue("apOwnCw", "v5.2.0: comma list, BE CW (min=max) of the AP node only (STAs keep the BSS CW); 0 = leave. Default: none", apOwnCwArg);
    cmd.AddValue("apAifsn", "v5.2.0: comma list, BE AIFSN of the AP node only; 0 = leave. Default: none", apAifsnArg);
    cmd.AddValue("apTxopUs", "v5.2.0: comma list, BE TXOP limit (us) of the AP node only; 0 = leave. Default: none", apTxopArg);
    cmd.AddValue("beTxopUs", "BE TXOP limit in us (0 = off). Default: 0", g_beTxopUs);
    cmd.AddValue("offeredLoad", "Per-STA offered load in Mbps. Default: 150", offeredLoad);

    cmd.Parse(argc, argv);

    std::vector<uint32_t> apStaCounts = parseApStaCounts(apStaCountsArg, nWifi);
    if (g_cwLo < 1 || g_cwLo > g_cwHi || g_cwHi > 32767)
    {
        std::cout << "Invalid --cwLo/--cwHi: need 1 <= cwLo <= cwHi <= 32767." << endl;
        exit(1);
    }
    g_apCwOverride = parseApCws(apCwsArg, apStaCounts.size());
    g_apOwnCw = parseApList(apOwnCwArg, apStaCounts.size(), "apOwnCw");
    g_apAifsn = parseApList(apAifsnArg, apStaCounts.size(), "apAifsn");
    g_apTxopUs = parseApList(apTxopArg, apStaCounts.size(), "apTxopUs");
    if (!schedAArg.empty())
    {
        g_schedA = parseApList("schedA", schedAArg, apStaCounts.size());
        g_schedB = parseApList("schedB", schedBArg, apStaCounts.size());
        if (schedBArg.empty())
            for (size_t i = 0; i < g_schedA.size(); ++i)
                g_schedB[i] = !g_schedA[i];
        if (g_schedPeriodSteps < 2 || g_schedASteps < 1 || g_schedASteps >= g_schedPeriodSteps || g_schedMuteCw < 1 || g_schedMuteCw > 32767)
        {
            std::cout << "Invalid schedule: need 1 <= schedASteps < schedPeriodSteps and 1 <= schedMuteCw <= 32767." << endl;
            exit(1);
        }
    }
    else
        g_schedPeriodSteps = 0;
    if ((g_cwHold || g_schedPeriodSteps > 0) && (g_apCwOverride.empty() || dry_run || disable_gym || g_cwMinOnly))
    {
        std::cout << "--cwHold and the --sched* options need --apCws and Gym stepping, without --dryRun or --cwMinOnly." << endl;
        exit(1);
    }
    if (g_cwMinOnly && !g_apCwOverride.empty())
        for (uint32_t cw : g_apCwOverride)
            if (cw > 1023 || edcaRoundedCw(cw) != cw)
            {
                std::cout << "--apCws with --cwMinOnly: every CW must be 2^k - 1 and at most 1023 (STAs take CWmin from beacons)." << endl;
                exit(1);
            }
    g_hiddenPairs = parseApHidden(apHiddenArg, apStaCounts.size(), g_hiddenLossDb);
    g_apLoadMbps = parseApLoads(apLoadsArg, apStaCounts.size());
    g_apDir = parseApDir(apDirArg, apStaCounts.size());
    g_staSchedule = parseStaSchedule(staScheduleArg, apStaCounts);
    nWifi = 0;
    for (uint32_t count : apStaCounts)
    {
        nWifi += count;
    }

    NS_LOG_UNCOND("Ns3Env parameters:");
    NS_LOG_UNCOND("--nWifi: " << nWifi);
    NS_LOG_UNCOND("--apStaCounts: " << (apStaCountsArg.empty() ? "(single AP, nWifi stations)" : apStaCountsArg));
    NS_LOG_UNCOND("--apCws: " << (apCwsArg.empty() ? "(none, every AP uses CW)" : apCwsArg) << (dry_run && !apCwsArg.empty() ? " (ignored: dryRun)" : ""));
    NS_LOG_UNCOND("--cwMinOnly: " << g_cwMinOnly);
    if (g_cwLo != 16 || g_cwHi != 1024 || g_cwHold || g_schedPeriodSteps > 0)
        NS_LOG_UNCOND("--cwLo/--cwHi: " << g_cwLo << "/" << g_cwHi << " cwHold=" << g_cwHold << " schedule: A=" << (schedAArg.empty() ? "(none)" : schedAArg) << " B=" << (schedBArg.empty() ? "(rest)" : schedBArg)
                                        << " period=" << g_schedPeriodSteps << " steps, A=" << g_schedASteps << " steps, mute CW " << g_schedMuteCw);
    if ((g_idleSense || g_residual || g_obsIdle) && apStaCounts.size() < 2)
    {
        std::cout << "--idleSense/--residual/--obsIdle need --apStaCounts with at least 2 APs." << endl;
        exit(1);
    }
    if (g_residual && (!g_idleSense || dry_run || !g_apCwOverride.empty() || g_cwMinOnly))
    {
        std::cout << "--residual needs --idleSense, an agent (no dryRun), no --apCws and no --cwMinOnly." << endl;
        exit(1);
    }
    if (g_idleSense)
        NS_LOG_UNCOND("--idleSense: target " << g_idleTarget << ", eps " << g_idleEps << ", up " << g_idleUp << ", maxtrans " << g_idleMaxTrans << ", residual " << g_residual);
    NS_LOG_UNCOND("--apHidden: " << (apHiddenArg.empty() ? "(none, one collision domain)" : apHiddenArg) << " hiddenLoss=" << g_hiddenLossDb);
    NS_LOG_UNCOND("--apDir: " << (apDirArg.empty() ? "(none, every AP uplink)" : apDirArg));
    NS_LOG_UNCOND("--apLoads: " << (apLoadsArg.empty() ? "(none, every AP uses offeredLoad)" : apLoadsArg));
    NS_LOG_UNCOND("--simulationTime: " << simulationTime);
    NS_LOG_UNCOND("--openGymPort: " << openGymPort);
    NS_LOG_UNCOND("--envStepTime: " << envStepTime);
    NS_LOG_UNCOND("--seed: " << simSeed);
    NS_LOG_UNCOND("--agentType: " << type);
    NS_LOG_UNCOND("--scenario: " << scenario);
    NS_LOG_UNCOND("--dryRun: " << dry_run);
    NS_LOG_UNCOND("--disableGym: " << disable_gym);

    if (verbose)
    {
        LogComponentEnable("UdpEchoClientApplication", LOG_LEVEL_INFO);
        LogComponentEnable("UdpEchoServerApplication", LOG_LEVEL_INFO);
    }

    if (useRts)
    {
        Config::SetDefault("ns3::WifiRemoteStationManager::RtsCtsThreshold", StringValue("0"));
    }

    if (g_addBaVo)
    {
        Config::SetDefault("ns3::RegularWifiMac::AddBaResponseOnVo", BooleanValue(true));
    }

    // v1.1.0: seed/run must be set BEFORE any node, channel or MAC object exists. Random variable streams
    // read the seed when they are created, so setting it later (as before) left backoff/channel streams on the default seed.
    if (simSeed != -1)
        RngSeedManager::SetSeed(simSeed);
    RngSeedManager::SetRun(rng);

    NodeContainer wifiStaNode;
    NodeContainer wifiApNode;
    YansWifiPhyHelper phy;
    set_phy(apStaCounts, guardInterval, wifiStaNode, wifiApNode, phy);

    WifiMacHelper mac;
    WifiHelper wifi;

    wifi.SetStandard(WIFI_PHY_STANDARD_80211ax_5GHZ);

    std::ostringstream oss;
    oss << "HeMcs" << mcs;
    wifi.SetRemoteStationManager("ns3::ConstantRateWifiManager", "DataMode", StringValue(oss.str()),
                                 "ControlMode", StringValue(oss.str()));


    NetDeviceContainer apDevice;
    std::vector<NodeContainer> apStaNodes;
    set_nodes(channelWidth, rng, simSeed, apStaCounts, wifiStaNode, wifiApNode, phy, mac, wifi, apDevice, apStaNodes);

    Config::Connect("/NodeList/*/DeviceList/*/$ns3::WifiNetDevice/Mac/$ns3::StaWifiMac/Assoc", MakeCallback(&staAssociated));
    Config::Connect("/NodeList/*/DeviceList/*/$ns3::WifiNetDevice/Mac/$ns3::StaWifiMac/DeAssoc", MakeCallback(&staDeAssociated));

    ScenarioFactory helper = ScenarioFactory(nWifi, wifiStaNode, wifiApNode, apStaNodes, port, offeredLoad, history_length);
    wifiScenario = helper.getScenario(scenario);


    if (non_zero_start)
        end_delay = envStepTime * history_length + 1.0;
    else
        end_delay = 0.0;


    wifiScenario->installScenario(simulationTime + end_delay + envStepTime, envStepTime, MakeCallback(&packetReceived));

    Config::ConnectWithoutContext("/NodeList/*/DeviceList/*/$ns3::WifiNetDevice/Phy/PhyTxBegin", MakeCallback(&packetSent));
    g_apStaCounts = apStaCounts;
    g_offeredLoadMbps = std::stod(offeredLoad);
    connectPerApStats(wifiApNode, apStaNodes);
    if (!g_hiddenPairs.empty())
        connectHeardMatrix(wifiApNode, apStaNodes);
    if (apStaCounts.size() > 1)
        for (uint32_t ap = 0; ap < apStaCounts.size(); ++ap)
            NS_LOG_UNCOND("Gym map: AP" << ap + 1 << " nodeId=" << wifiApNode.Get(ap)->GetId() << " stas=" << apStaCounts[ap]
                                        << " obsRow=" << ap << " actionIdx=" << ap << " rewardIdx=" << ap);

    wifiScenario->PopulateARPcache();
    Ipv4GlobalRoutingHelper::PopulateRoutingTables();


    Simulator::Schedule(Seconds(0), &checkApCw, std::string("start"), true);
    Simulator::Schedule(Seconds(warmup), &checkApCw, std::string("warmup"), true);
    if (g_cwReadbackEvery > 0)
        Simulator::Schedule(Seconds(warmup + g_cwReadbackEvery), &periodicCwReadback);

    if (g_extraTraces && !disable_gym)
        Simulator::Schedule(Seconds((non_zero_start ? end_delay : 1.0) + simulationTime - 1.5 * envStepTime), &printDelaySummary); // state reads run from that start for simTime; the last one is a step before the end
    set_sim(tracing, dry_run, disable_gym, warmup, openGymPort, phy, apDevice, end_delay, monitor, flowmon);

    double flowThr;
    float res =  g_rxPktNum * (1500 - 20 - 8 - 8) * 8.0 / 1024 / 1024;
    printf("Sent mbytes: %.2f\tThroughput: %.3f", res, res/simulationTime);
    ofstream myfile;
    myfile.open(outputCsv, ios::app);


    // v0.3.0 validation maps: IPv4 address -> AP index (sinks) and STA -> owning AP index.
    std::map<Ipv4Address, uint32_t> apIpToIndex;
    std::map<Ipv4Address, uint32_t> staIpToAp;
    for (uint32_t apIndex = 0; apIndex < wifiApNode.GetN(); ++apIndex)
    {
        apIpToIndex[wifiApNode.Get(apIndex)->GetObject<Ipv4>()->GetAddress(1, 0).GetLocal()] = apIndex;
        for (uint32_t staIndex = 0; staIndex < apStaNodes.at(apIndex).GetN(); ++staIndex)
        {
            staIpToAp[apStaNodes.at(apIndex).Get(staIndex)->GetObject<Ipv4>()->GetAddress(1, 0).GetLocal()] = apIndex;
        }
    }
    std::vector<uint32_t> apFlowCount(wifiApNode.GetN(), 0);
    std::vector<uint64_t> apRxPackets(wifiApNode.GetN(), 0);
    std::vector<double> apThroughput(wifiApNode.GetN(), 0.0);
    uint32_t crossApFlows = 0;
    std::vector<std::map<uint32_t, uint64_t>> apDelayBins(wifiApNode.GetN()); // --extraTraces: merged delay histogram per AP
    std::vector<double> apDelaySum(wifiApNode.GetN(), 0.0);

    Ptr<Ipv4FlowClassifier> classifier = DynamicCast<Ipv4FlowClassifier>(flowmon.GetClassifier());
    std::map<FlowId, FlowMonitor::FlowStats> stats = monitor->GetFlowStats();
    for (std::map<FlowId, FlowMonitor::FlowStats>::const_iterator i = stats.begin(); i != stats.end(); ++i)
    {
        auto time = std::time(nullptr);
        auto tm = *std::localtime(&time);
        Ipv4FlowClassifier::FiveTuple t = classifier->FindFlow(i->first);
        flowThr = i->second.rxBytes * 8.0 / simulationTime / 1000 / 1000;
        NS_LOG_UNCOND("Flow " << i->first << " (" << t.sourceAddress << " -> " << t.destinationAddress << ")\tThroughput: " << flowThr << " Mbps\tTime: " << i->second.timeLastRxPacket.GetSeconds() - i->second.timeFirstTxPacket.GetSeconds() << " s\tRx packets " << i->second.rxPackets);
        myfile << std::put_time(&tm, "%Y-%m-%d %H:%M") << "," << CW << "," << nWifi << "," << RngSeedManager::GetRun() << "," << t.sourceAddress << "," << t.destinationAddress << "," << flowThr;
        myfile << std::endl;

        std::map<Ipv4Address, uint32_t>::const_iterator dstAp = apIpToIndex.find(t.destinationAddress);
        std::map<Ipv4Address, uint32_t>::const_iterator srcAp = staIpToAp.find(t.sourceAddress);
        if (dstAp == apIpToIndex.end() || srcAp == staIpToAp.end()) // v4.2.0: a downlink flow runs AP -> STA of the same BSS
        {
            dstAp = staIpToAp.find(t.destinationAddress);
            srcAp = apIpToIndex.find(t.sourceAddress);
            if (dstAp == staIpToAp.end() || srcAp == apIpToIndex.end())
            {
                ++crossApFlows;
                continue;
            }
        }
        if (dstAp->second != srcAp->second)
        {
            ++crossApFlows;
            continue;
        }
        apFlowCount[dstAp->second]++;
        apRxPackets[dstAp->second] += i->second.rxPackets;
        apThroughput[dstAp->second] += flowThr;
        if (g_extraTraces)
        {
            apDelaySum[dstAp->second] += i->second.delaySum.GetSeconds();
            Histogram h = i->second.delayHistogram; // copy: the accessors are non-const
            for (uint32_t b = 0; b < h.GetNBins(); ++b)
                apDelayBins[dstAp->second][b] += h.GetBinCount(b);
        }
    }
    myfile.close();
    if (g_extraTraces)
    {
        for (uint32_t ap = 0; ap < wifiApNode.GetN(); ++ap)
        {
            uint64_t total = 0;
            for (const auto &b : apDelayBins[ap])
                total += b.second;
            double p50 = 0, p99 = 0;
            uint64_t acc = 0;
            for (const auto &b : apDelayBins[ap]) // bin upper edge = (index + 1) * width
            {
                acc += b.second;
                if (!p50 && acc >= 0.5 * total)
                    p50 = (b.first + 1) * 0.0002;
                if (!p99 && acc >= 0.99 * total)
                    p99 = (b.first + 1) * 0.0002;
            }
            NS_LOG_UNCOND("DELAY AP" << ap + 1 << " n=" << total << " mean_ms=" << (total ? 1000.0 * apDelaySum[ap] / total : 0.0)
                                     << " p50_ms=" << 1000.0 * p50 << " p99_ms=" << 1000.0 * p99);
        }
    }

    NS_LOG_UNCOND("Per-AP sink check (flow-monitor, v0.3.0 validation only):");
    for (uint32_t apIndex = 0; apIndex < wifiApNode.GetN(); ++apIndex)
    {
        // UdpServer counts every packet its sink received over the whole run (FlowMonitor only counts after warmup).
        uint64_t sinkReceived = 0;
        for (uint32_t n = 0; n < g_apBss.at(apIndex).GetN(); ++n)
            for (uint32_t appIndex = 0; appIndex < g_apBss.at(apIndex).Get(n)->GetNApplications(); ++appIndex)
            {
                Ptr<UdpServer> server = DynamicCast<UdpServer>(g_apBss.at(apIndex).Get(n)->GetApplication(appIndex));
                if (server)
                    sinkReceived += server->GetReceived();
            }
        NS_LOG_UNCOND("AP" << apIndex + 1 << " sinks=" << apStaCounts.at(apIndex) << " sinkReceivedPackets=" << sinkReceived
                           << " | flowmon flows=" << apFlowCount[apIndex] << " rxPackets=" << apRxPackets[apIndex]
                           << " throughput=" << apThroughput[apIndex] << " Mbps");
    }
    NS_LOG_UNCOND("Flows not terminating at their own AP: " << crossApFlows);
    bool associationOk = reportAssociation(apStaNodes, apDevice);
    NS_LOG_UNCOND("Association check: " << (associationOk ? "PASS" : "FAIL"));
    reportPerApStats(wifiApNode, apStaCounts, Simulator::Now().GetSeconds());
    checkApCw("end");
    NS_LOG_UNCOND("Per-AP CW check: " << (g_apCwOk ? "PASS" : "FAIL"));
    if (!g_hiddenPairs.empty())
    {
        bool heardOk = reportHeardMatrix();
        NS_LOG_UNCOND("Hidden-pair check: " << (heardOk ? "PASS" : "FAIL"));
    }

    Simulator::Destroy();
    NS_LOG_UNCOND("Packets registered by handler: " << g_rxPktNum << " Packets" << endl);

    return 0;
}
