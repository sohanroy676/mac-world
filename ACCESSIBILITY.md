# Accessibility

We want this project to be usable and contributable by everyone, including people who use
screen readers, keyboard-only navigation, high zoom or low-bandwidth connections.

## What this project is
A command-line research simulation (ns-3, Python). It has no graphical or web interface.
Accessibility here means readable docs, usable outputs and an inclusive contribution process.

## Our commitments
- **Docs:** Markdown with a clear heading hierarchy, descriptive link text (no "click here"),
  and no information conveyed by color alone.
- **Figures:** every figure in the docs has a text description or the data behind it in a table.
  Plots use colorblind-safe palettes and distinct line styles or markers, not color only.
- **Commands and output:** copyable code blocks, plain-text logs and CSV results, no
  required GUI tools.
- **Language:** plain, concise English; abbreviations (AP, STA, CW, BEB, DDPG) are expanded
  on first use in new docs.
- **Contribution process:** issues and PRs can be done entirely from the keyboard or
  command line (`gh`, `git`). No contribution requires a mouse or a specific tool.

## Reporting an accessibility problem
Open an issue with the
[Accessibility template](https://github.com/sohanroy676/mac-world/issues/new?template=accessibility.yml).
Say what you tried to use, what blocked you, and any assistive technology involved.
We aim to respond within 7 days and to fix doc and figure issues in the next change.

## Known limitations
- Some older figures lack text descriptions.
- Some older docs use color-coded tables without a text marker.

Pull requests that fix these are welcome.
