# dread-decomp

A readable decompilation of Metroid Dread 2.1.0 (Switch) and a true source port.

Open these when a job needs them, not at the start: `docs/reference.md` (reasons, decisions in force, setup,
gotchas), `tools/batch/lean/COORDINATOR.md` (running a batch), `.claude/skills/` (matching, headers, worker setup,
merging), `docs/maintaining.md` (CI, runners), `CONTRIBUTING.md`, `CLAUDE.local.md` (machine paths). A tool's usage
is its `--help`. Once per clone: `git config core.hooksPath tools/hooks && git submodule update --init`.

## Purpose and completion

- **Goal.** Anyone builds a native port from their own files; the project hosts none. No translation layer in the
  product: lifts are scaffolding and shrink to zero. `nn::atk` is decompiled too.
- **Done** = matching or verified equivalent; steer by it. **Complete** = matching and real source, with nothing in
  it false: each name is proven or plainly shown as unknown. Names the compiler threw away are not required.
- **Proof tiers.** 1: a byte match, tried first. 2: a registers-or-order difference `tools/equiv_test.py` records as
  `proved`; its match is then the permuter's job, not a model's. 3: anything else, never done. The proof machinery
  is frozen unless a counted row is shown wrong.
- **Readable:** no `fn_<addr>` or `Unk` name, no offset cast, typed members, no steering form, whoever wrote it; a
  template family once its template reads so; a transliterated lift of a large function never. **Headline,
  "matched, clean code":** no steering form, and hand-written, a generated class description
  (`reflection-declared`) or another generated family whose sampled read passed (`tools/family_read.py`); names and
  comments are not looked at in the first two. **Read and right:** names and comments
  read against the original by someone other than the writer; not counted yet, for want of a record.
- **Order: behaviour, then readability, then bytes.** Never keep a text that behaves otherwise. Of texts that behave
  alike keep the readable one, except that a byte match needing a steering form lands, marked.

## Hard rules (never break these)

- **No game data in git.** Never commit, copy into tracked files, or print in full any game file, asset, assembly
  listing, decompiler output dump, key, or firmware. It lives only in `orig/` and `build/`, both gitignored.
- **Our own code only.** `src/` and `include/` are our own C++. Read any disassembly or decompiler output you need;
  paste none of it into a tracked file, commit message or pull request. Describe a difference in words (the `KIND`
  line, the registers, the callee by address). A short excerpt is fine in conversation.
- **No downloads of protected material** (game images, keys, firmware, Nintendo SDK files), and **no distribution** of
  binaries that contain game code.
- **Never bypass or edit around a hook, a check or a denied permission:** no `--no-verify`, `--admin` or force-push.

## Working without the owner

- **The coordinator decides, acts and reports.** Starting, refilling and landing batches, starting jobs, pushing,
  opening and merging its own pull requests, and any other reversible call need no go-ahead. When the next step is
  clear, take it; don't end a turn by asking whether to. A subagent follows its brief instead and never writes
  the state file.
- **Only the owner decides:** anything the hard rules touch; `.claude/settings.json`, `tools/hooks/` and the machine's
  permissions; a relocation class `data/reloc_classes.csv` does not approve; other repositories and branches; paid API
  jobs; when the port restarts (then one session at a time, on 10-15% of the weekly allowance).
- **Park, don't wait.** Put the owner's question, or an input nobody gave you (never guess one), in the state file,
  say so once, and go on with the next job. Otherwise message the owner only for a merge or a blocker.

## Order of work

Agents run on Sonnet and Opus, never Fable.

1. **Keep every worker slot full.** Refill as each worker returns; when a batch's queue runs dry, fill the slots from
   the next one, in its own worktree. Only `check.py`, generators and `merge.sh` run one at a time.
2. **Land what is finished.** Drafts that already match or are proved come before new attempts at others.
3. **Match** any `U` function, the biggest and the boot path first, and the `M` last mile; the minors stay parked. No
   function has a limit of tries, but a retry needs something new to go on. When a round lands fewer than one in ten,
   finish it and ask the owner before the next. When several drafts stop on one cause, give the cause one Opus job.
4. **Make generated and lifted code readable** through the generator or its data tables, so a whole family reads as
   source at once: most bytes first (`src/lifted/` is the largest), byte-identical after each change; a `src/reflection/`
   family then gets its read.
5. **Tool work only** to unblock landing, yield matches or readable code, or fix game data in git, wrong bytes
   counted, a lost match or corrupted state. New tests only for code that judges or counts bytes. No other new gate,
   tracker, report or document. A rule added here replaces one.

## State and handoffs

- **One state file,** `build/coordinator-state.md` in the main checkout (in the cloud, `decomp-lanes/`
  in the project's shared folder): `main`'s head; each open batch and job (worktree, branch, tag, step); what is
  next, in order; functions held and why; what needs the owner. Update it whenever one changes, so a crash loses one
  step at most. It is untracked: read it before you rewrite it.
- **Starting,** whether new, after a restart or after compaction: read it, and `COORDINATOR.md` if a batch is open;
  check it against `git fetch`, the open pull requests, `git worktree list` and each batch's `build/lean/queue.json`;
  then go on with what is next.
- **Hand over after the second compaction.** After each, count them:
  `grep -c '"subtype":"compact_boundary"' '<the transcript the summary names>'`. From two on, unless the state file
  says this transcript handed over, list there the agents still running, start a new coordinator on it
  (`start_session`) and mark this transcript handed over. Then start nothing, send the new one each agent's report
  (`SendMessage`), and stop after the last. If none starts, park it ("say: hand over"), leave tool work alone unless
  landing is blocked, and retry when the owner says so.
- **Keep the context clean.** Landing, finishing and long reading go to a `dread-job`; long output goes
  to a file.
- **One coordinator at a time.**
- **Nothing finished stays only on this machine.** Push a batch's branch as soon as its finish passes, and never
  remove a worktree that holds results not yet landed or filed as drafts. Undo landed work
  only if it breaks a rule or a check, an owner's decision only if they ask.

## Pushing and merging

- Push only `claude/*` branches of var-flotsam/dread-decomp, never to its archive or to MPT-Decomp.
- **The coordinator merges its own work,** one pull request at a time, only with
  `bash .claude/skills/dread-merge/merge.sh <n>`: `policy`, `compile` and `check` green on the current head, and
  `CLEAN`. If it stops, say why. From the cloud, where the self-hosted `check` is off: `docs/maintaining.md`,
  "Merging from the cloud". A pull request touching `.claude/settings.json` or `tools/hooks/` waits for the
  owner's review.
- Fix or revert a red `main` before the next merge. A nightly full check that has not passed for two days comes before
  other tool work: only it catches a fault in `check.py`'s cache.

## Conventions

The detail is in `.claude/skills/dread-match`, `CONTRIBUTING.md` and `docs/reference.md`, "The rules explained".

- **Generated sources** (`.gitattributes` lists them) are regenerated only through
  `tools/verify.py --regen`, never hand-edited; a `RELOC` line in one is a generator bug.
- **Names.** A new name or comment only when the game or the code proves it; else a placeholder (`fn_<addr>`,
  `UnkStruct_0x40`, `field_0x18`) and no comment. Proving is no job of its own: whoever finishes the code does it.
  Real ones come from RTTI, reflection, strings, mercury-engine-data-structures or, for `nn::atk`, its relatives with
  symbols; an inferred one only through `tools/rename.py`, and it is uncertain until its evidence ends in
  `(checked #N)`. A member the binary gives no meaning for is a "Documented unknown", with a row in
  `data/documented_unknowns.csv`.
- **Matching standard.** `O` means the bytes match and `check.py` passes. A `proved` registers-only function stays in
  `src/`, marked `// NON_MATCHING(minor): <reason>` directly above it; any other new non-match goes to `drafts/`
  (`tools/drafts.py add`).
- **Check before committing `src/`:** `python tools/check.py --version 2.1.0`: no `REGRESSION`, `DUPLICATE` or
  hand-written `RELOC` line. Only the coordinator raises a relocation ceiling, in an approved class.
- **Readable source.** Undo what the compiler did (an inlined helper, an unrolled loop, a duplicated tail). A steering
  form (an empty barrier, a union around a member, an inlining attribute, a `goto` with no comment) only when nothing
  else gives the bytes, with `// CLEANUP(steering): <form>: <what it reproduces>` above every function that needs it.
  A kept barrier or `goto` has its reason directly above. Never inline asm with instructions.
- **No unset values.** Never read, pass or return an unset local: an argument the original leaves unloaded is
  `UnkNoArg()`. A variable the original itself leaves unset stays, commented "unset in the original".
- **One declaration per shared symbol,** in an `include/` header, with its definition's types.
- **Files by unit:** `src/<subsystem>/`, named for the class or unit (`tools/tu_map.py`), never by address.
- Leave `docs/HANDOFF.md`, `docs/JOURNAL.md` and `data/tu_status.csv` to the merging session (`tools/refresh.py`).
