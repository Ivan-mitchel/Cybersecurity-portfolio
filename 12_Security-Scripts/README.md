# Security Scripts

A collection of original, reviewed scripts developed to support cybersecurity learning, authorised lab work, system administration, security analysis, and workflow automation.

## Purpose

This section is a practical toolkit maintained alongside the portfolio. Scripts are added incrementally after their purpose, code, dependencies, execution requirements, and safety implications have been reviewed.

## Planned categories

- **01_Network-Tools** — network diagnostics and authorised network assessment helpers
- **02_Linux-Tools** — Linux administration, diagnostics, and log processing
- **03_Windows-Tools** — Windows administration, PowerShell utilities, and event-log analysis
- **04_Web-Security** — helpers for controlled web-security testing
- **05_Blue-Team** — defensive analysis, triage, and monitoring utilities
- **06_Automation** — repeatable workflows and task automation
- **07_Utilities** — general-purpose helper scripts

Directories will be added when there are reviewed scripts to put in them.

## Script documentation standard

Each script should include, as applicable:

- Purpose and scope
- Supported operating systems and tested versions
- Requirements and dependencies
- Installation and execution instructions
- Usage examples and expected output
- Input validation and error handling
- Known limitations and safety considerations
- References for non-obvious technical behaviour

## Quality and safety

Scripts are reviewed before publication. Testing is performed in a controlled environment or on systems for which authorisation exists.

Never commit passwords, API tokens, private keys, personal data, sensitive logs, or confidential scan results. Use placeholders and sanitise sample output. Network and web-security tools must only be used within an explicitly authorised scope.

A script being present here does not imply that it is production-ready or suitable for every environment. Its tested scope and limitations must be stated honestly.

## Portability

The repository can be cloned or downloaded on another computer. Running a script may still require its interpreter, dependencies, permissions, and a compatible operating system. See each script's instructions before execution.

---

*This library grows through reviewed, documented tools rather than untested code dumps.*
