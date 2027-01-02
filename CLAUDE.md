# Claude / AI Agent Instructions

Follow [`AGENTS.md`](./AGENTS.md) for repository instructions.

Key rule: **always use subagents** (task/subagent delegation) for investigation, parallel checks, and implementation where useful.

- NEVER redirect console output (no `| tail`, `| head`, `> file` to hide output, no silent backgrounding). Run builds/commands in foreground with full visible output so hangs/failures are visible.
