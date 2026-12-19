# Security Policy

## Scope
Multi-AP OSCAR is a research simulation (ns-3.29 + ns3-gym + PyTorch). It exposes no
network service and handles no user data. Relevant issues include:
- Leaked secrets or credentials in the repository or its history (for example W&B keys, tokens)
- Unsafe handling of untrusted input in the project's scripts or the ns3-gym ZMQ bridge
- Vulnerable or malicious dependencies in the pinned stack
- Insecure GitHub Actions workflows

Vulnerabilities in upstream ns-3 or ns3-gym should also be reported to those projects.

## Supported versions
Only the latest tagged release and the current integration branch receive fixes.

| Version | Supported |
|---|---|
| Latest tag / integration branch | Yes |
| Older tags | No |

## Reporting a vulnerability
- Do not open a public issue.
- Use GitHub's [private vulnerability reporting](https://github.com/sohanroy676/mac-world/security/advisories/new).
- Include: affected file or version, steps to reproduce, impact, and a suggested fix if you have one.

## What to expect
- Acknowledgement within 5 business days.
- An assessment and a planned fix or mitigation within 30 days.
- Credit in the release notes if you want it.

## Secrets hygiene
- Never commit API keys, tokens or passwords. W&B uses an environment variable or local login.
- If you find a committed secret, report it privately and rotate the secret.
