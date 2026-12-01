# Briefs

Self-contained job briefs for worker sessions that run without the maintainer's local files (no game data, no API key). One file per job. Each states its budget cap at the top, what the job is, the checks to run, how to deliver and what to report.

A brief is removed once its job has landed or has been taken over elsewhere; its outcome is in the pull requests it names and in `docs/JOURNAL.md`.

| Brief | Budget cap | Depends on |
|---|---|---|
| `E_name_batch_prefix_gate.md` | $60 | nothing |
| `F_type_name_conflicts.md` | $60 | nothing |
| `G_one_declaration_per_symbol.md` | $50 | nothing; F and G both touch headers, so each merges `origin/main` before every PR |
| `H_unprefixed_name_read.md` | $30 | nothing |
| `I_overnight_name_read.md` | $25 | nothing |
| `J_equiv_digest_type_renames.md` | $25 | nothing; the maintainer merges it after a run with the game files |

Retired: A2 (reflection compatibility sweep) was taken over by a local worker after its pull requests failed the byte check; C (first-draft tooling) landed as PRs #716, #732 and #736.
