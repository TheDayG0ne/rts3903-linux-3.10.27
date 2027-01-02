# Agent Instructions (rts3903-kernel)

## Required: use subagents

AI agents working in this repository **must always use subagents** (task/subagent delegation) as part of their workflow.

- **Investigate with subagents:** delegate code/config/log searches, file reads, and fact gathering (e.g. compare `notes/`, `patches/`, `config/`, `src/`) to subagents.
- **Parallel checks:** run independent checks in parallel via subagents (build/script review, patch inspection, symbol/config verification, git status/history).
- **Implementation:** delegate self-contained implementation or edit tasks to subagents when useful; keep the main thread for coordination, decisions, and final verification.
- **Practice:** give each subagent a clear scope and expected output; avoid duplicating work; summarize results before acting.

Keep changes minimal, do not revert unrelated dirty work, and verify before committing.

- NEVER redirect console output (no `| tail`, `| head`, `> file` to hide output, no silent backgrounding). Run builds/commands in foreground with full visible output so hangs/failures are visible.
