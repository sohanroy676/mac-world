# ns-3.36 trial (v5.0.0, gate G0b)

Trial only; the project stays on ns-3.29. See `docs/results/p0-blockack-v5.0.0.md` section "ns-3.36 trial".

Steps used (Ubuntu 24.04, GCC 13, cmake 3.28, libprotobuf 3.21, libzmq):
1. Source: `https://gitlab.com/nsnam/ns-3-dev/-/archive/ns-3.36/ns-3-dev-ns-3.36.tar.gz` (nsnam.org is not reachable from the cloud sandbox).
2. Copy `ns-3.29/contrib/opengym/{model,helper}` to `contrib/opengym/`, delete the generated `messages.pb.*` and `model/ns3gym`, run `protoc -I=model --cpp_out=model model/messages.proto`, add `opengym-CMakeLists.txt` as `contrib/opengym/CMakeLists.txt`. The C++ module compiled unchanged (ns3-gym 1.0.2 was not fetched; the Python side was not tried).
3. Copy `scratch/linear-mesh/{cw.cc,scenario.h}` and apply `cw-ns336.patch` (YansWifiPhyHelper(), WIFI_STANDARD_80211ax, trace signatures with extra `double`/`uint16_t`, GuardInterval and ChannelSettings via Config).
4. `CXXFLAGS="-include cstdint -w" ./ns3 configure -d optimized --enable-logs --enable-modules=wifi,flow-monitor,mobility,applications,internet,network,point-to-point,opengym` then `ninja -C cmake-cache scratch_linear-mesh_cw`.
Not ported: CW attribute paths (CW readback fails: `ap=0/0`), so per-AP CW control does not work on 3.36 yet; the `--addBaVo` and A-MPDU flags are only in the 3.29 tree.
