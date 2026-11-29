# Briefs

Self-contained job briefs for worker sessions that run without the maintainer's local files (no game data, no API key). One file per job. Each states its budget cap at the top, what the job is, the checks to run, how to deliver, and what to report.

A brief is removed once its job has landed; its outcome is in the pull requests it names and in `docs/JOURNAL.md`.

| Brief | Budget cap | Depends on |
|---|---|---|
| `A2_reflection_compat_sweep.md` | $90 | nothing; its generator step waits for open `claude/refl-pass-*` pull requests |
| `C_first_draft_tooling.md` | $100 | nothing |
| `E_name_batch_prefix_gate.md` | $60 | nothing |
