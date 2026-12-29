#!/usr/bin/env python3
"""The machine test for tier 2: is a hand-written function that does not match equivalent to the original?

`CLAUDE.md`, "Purpose and completion": a function whose only difference from the original is register choice or
instruction order (`trymatch.py`'s KIND line says `registers` or `order`) counts as done when it is PROVED to do
what the original does (owner, 2026-12-01: only a proof grants "verified equivalent"; a pass of the emulator test
alone does not, since the test was broken in each of the review rounds that attacked it). This is that check. It
compiles the source with the project compiler and then tries the two proofs, in this order:

  walk               asmdiff.classify says `registers`: the same instructions in the same order, only the
                     registers differ. tools/dread/renaming.py walks the control-flow graph carrying the register
                     pairs that hold the same value (its docstring has the rules and what they assume), with every
                     relocation naming the original's target (asmdiff.check_relocs, nothing left unchecked).
  symbolic           asmdiff.classify says `registers` or `order` (the same instructions, in another order) and the
                     walk did not prove it: tools/dread/symbolic.py pairs blocks along the same control-flow graph
                     and runs them on uninterpreted terms, every store, call and barrier in an equivalent order,
                     every load reading what it read, every value that reaches an effect, a branch or a register
                     live out the same (its docstring has the rules and what they assume), our relocations placed
                     at the original's targets (linked_code).

Either proof makes the verdict `proved` (tier 2), its detail naming the proof (`walk: ...` or `symbolic: ...`).
A proved pair is still run through the emulator test below, as a cross-check: a proof never overrides a test that
finds a difference. Should the test say `fail` for a proved pair, that is a contradiction (a bug in one of them):
nothing is recorded for the function, its row (if any) is removed, the run prints it and exits 1. The
cross-check is bounded (cross_check(), since RULES 10): past --cross-check-memory GB (default 12) or
CROSS_CHECK_SLACK times the function's budget, it is stopped and the verdict stays `proved`, its detail saying
"cross-check not completed (memory limit ...)" or "(time limit ...)", and its `crosscheck` column "not completed".
Only a proof grants the tier, so a check that could not finish neither grants nor takes it away (owner,
2026-12-09: such a row stands, and tools/progress.py lists it apart); one that finishes and finds a difference is
still a contradiction. A
`registers` or `order` pair no proof proves is only TESTED: a pass of the emulator test is `tested`, tier 3 with a
figure of its own (tools/progress.py), not done. --prove-only runs the two proofs alone and writes nothing (a dry
run); --symbolic is accepted and does nothing (the proofs run by default since 2026-12-01).

The test lays the object out beside the original (tools/pcode_emu.py, the engine tools/port_lift.py's oracle uses
for lifts) and runs both from the same register and memory states. A function passes only under all of these
rules (2026-12-01, RULES 3: the review's finding V2 showed that a load moved across a call, and a store moved
across a load through another pointer, passed the rules before):

  the same instructions  `registers` or `order`. Anything else is not judged (or, --any-kind, is at most
                     `behaves`): outside this class the test accepts wrong code (a wrong array index, an
                     off-by-one survived the calibration with full coverage).
  anchored           the object's own strings, statics, vtables and functions sit at the original's
                     addresses, so an address that escapes into memory or a call is the same number: a string
                     of any character width, read-only data whose bytes the original function points at, a
                     function through the fn_<addr> alias beside it, a call to the function itself (since
                     2026-12-02; Machine.call; since RULES 11 compared only in the argument registers our IR gives
                     the function, pcode_emu.SELF_ARGS), and an import by its mangled symbol (by_symbol). Since
                     RULES 11, of several places the original function points at that hold the same bytes (empty
                     strings), one our object does not reach by name, first one ending a literal our object also
                     holds (the linker's tail merge; original_place). Since
                     2026-12-02 also: an ordinary member its class declares with a trailing `// fn_<addr>`
                     comment (member_address), and a clone instance by the name src/clones/ instantiates
                     (clone_address). A function of the object's own that has no address in the original and
                     that the function calls or branches to directly (an out-of-line copy of an inline function
                     the original inlines) runs in place, its loads, stores and calls part of ours and compared
                     with the original's (helper_verdict: only when nothing in it is unresolved and the original
                     calls nothing ours never names); any other reference to it is still unresolved.
  every write        every byte either version writes to memory is compared, and every byte of a stack object
                     whose address is passed to a call, up to where the object ends in the original's frame:
                     the next frame address the original's code forms anywhere (pcode_emu.frame_forms; since
                     2026-12-02, before only those formed so far), a save slot or the frame record (either
                     frame's). An unknown callee's out-parameter pattern fills that object (in our run, to the
                     original's end) and since RULES 11 no further: no 8-byte floor, and never past another
                     stack object passed to the same call. Not the bytes of an
                     indirect result buffer (x8, to a callee that reads it) before the call: no input of it.
                     Not a byte the original stored from an undefined value (a save slot or an unwritten stack
                     byte its code read, an index run past a local): in memory, as before, and since 2026-12-02
                     in a call's stack object too (strict_same_arg); a byte only ours stores so still differs.
                     Since 2026-12-02 (the triage's class D), not a byte of a call's stack object, in the
                     function's own frame, that the original has not stored since the entry, itself or by a
                     modelled callee given a pointer (a leftover: the object is passed to its constructor before
                     anything fills it); a byte the original set must hold the same value in ours. And (class
                     H) not the bytes of the object returned through x8, its extent from our IR's `sret` type
                     (result_size; unknown: nothing relaxed), at a call where in neither build the callee can see
                     it (no address inside it in x0-x8 or v0-v7, none stored to memory before): those are
                     compared at the next event that compares them, the return at the latest, and such a callee
                     does not change them in the rounds where callees write memory. A verdict that rests on
                     either says so ("rules D+H relaxed" in its detail, "relaxed" in --json).
  the result         compared as the compiler's IR declares our function's result (ir_signature): an integer
                     of its width, a pointer, a float, a small aggregate in registers; a result whose shape the
                     IR does not give is `inconclusive`, never left uncompared. A void result (not through x8)
                     whose callers may read one (result_used not False: a direct caller reads it, or the
                     function's address is stored in data, so a call through a pointer may) still has x0, and
                     s0/d0 when the original writes them, compared at the return (void_registers): a
                     difference there is `inconclusive`, not `fail` (it may be scratch). Since RULES 5.
  every call         library calls such as memcpy are calls like any other: target and arguments compared.
                     Since RULES 11 (owner, 2026-12-02: these six and no other) strcmp, strlen and memcmp then
                     write nothing and memcpy, memmove and memset only the bytes their length covers from their
                     destination, as the C library does (LIBC_EFFECTS; pcode_emu.KNOWN_EFFECTS): no
                     out-parameter pattern, and they change no other memory in the rounds below.
  callees write      every input of a function that calls is run twice: as it is, and with every call changing
                     all the memory a callee could reach (pcode_emu.CLOBBER: all but the stack, code, read-only
                     data and relocated words take new values after the call, the same in both runs; and every
                     stack object whose address escaped earlier, passed to a call or stored outside the stack,
                     since RULES 4). A version that reads a word before a call where the other reads it after
                     sees two values. Since RULES 11 our run rewrites an escaped stack object as far as the
                     original's run did (its own frame may place an unrelated local inside the object).
  pointers alias     rounds in which two pointers alias (alias_variants, hardened_inputs): pointer argument with
                     pointer argument, with a pointer word the function reads, and pointer word with pointer
                     word, and either with a global the function addresses directly, q placed so that an
                     access the base run TRACED near q lands on a store it traced near p (or a store near q on an
                     access near p), however the address was formed (since RULES 5; before, from the
                     instructions' displacements). A store moved across a load through another pointer, or two
                     stores swapped, show there.
  full coverage      every instruction of the original ran, and every conditional branch went both ways, over
                     the inputs whose comparison reached a verdict (an input skipped counts for nothing), with
                     at least MIN_COMPARED of them; for a function that calls, one round where callees wrote
                     memory; for one with a way for its pointers (or a pointer and a global) to alias, every
                     base trace whole (at most pcode_emu.MAX_TRACE accesses; since 2026-12-11, #1183, a base
                     cut there is traced again up to WHOLE_TRACE when every input agreed, and the alias inputs
                     of its whole trace are run and compared too: longer_trace()), every such way tried (at most
                     ALIAS_LIMIT) and one alias round compared. Without that the verdict is
                     `inconclusive`, never `pass`. Since 2026-12-13 (owner, 2026-12-12: one branch at a time,
                     never by pattern) a branch outcome no input can take counts as covered when
                     data/unflippable_branches.csv records it and its proof holds on the original's code, proved
                     again here (tools/dread/unflippable.py), and the instructions only such outcomes lead to need
                     not run (unflippable_exemption); a pass that rests on them notes "unflippable <key>" at the
                     start of its detail, and tools/unflippable.py --check reports the note when the rows change
                     (a report, not a gate, since 2026-12-15: "Accepted gaps", below).

What a tested pass still assumes (RULES 5, after the reviews of #830 and #838): a callee changes only memory
outside the stack, its own arguments' stack objects and stack objects whose address escaped before it (not the
frame's save slots, nor a local whose address never left a register), and none reaches the object returned through
x8 unless given an address inside it as an argument or through memory (class H: its lifetime starts at the return,
so no other path to it may be used); a callee's writes are the same in both runs
whatever order the two versions' own reads came in; two pointers alias only as the rounds make them: at the
offsets the first ALIAS_BASES inputs' own accesses give (an access only another input makes, a different index or
path, adds none), between pointers (or a pointer and a directly addressed global) whose objects those inputs
touched within OBJECT_REACH, one of them written; a pointer is an argument or one of the first ALIAS_WORDS pointer
words read; result_used knows every caller that may read a result: direct callers, and calls through an address
stored in data or formed by code (an adr, or adrp and add), also of a function that returns the result (an address
formed any other way is not seen); float operations give NaN payloads as the host does (an input
with two NaNs of different payloads is about one in 65536 per operation, so swapped fadd or fmul operands are
not told apart: the compiler commutes them itself, and C leaves the payload unspecified); every input is one the
inputs found, so a difference on a path the inputs reach but on values they never take is missed (the
calibration bounds that, not zero).

Verdicts recorded in data/equivalence.csv: `proved` (tier 2: a proof holds, the detail names it, and the
emulator test found no difference), `tested` (tier 3: a `registers` or `order` pair no proof proves passed the
emulator test), `behaves` (tier 3, below), `fail` (a run differed: the detail names the input and what differed)
and `inconclusive` (coverage, a name with no known address, an instruction the emulator does not know, time). Not
recorded: `not registers` and a contradiction. `pass` is the emulator's own word (judge()); since RULES 6 it is
never a verdict in the table (before, it was, and meant tier 2 whether proved or only tested), and tools/check.py
fails a row that still says it. `stale` (STALE, since 2026-12-15) is written by tools/check.py --update, never by
this tool: a `proved`, `tested` or `behaves` row whose function's code changed since it was judged (demoted();
the detail keeps what it was). No figure counts it, and --minor --unjudged judges its function again.

`--any-kind` (owner, 2026-11-19) also runs a function whose difference is not registers only, under every other
rule above, and calls a pass of one `behaves`, never `tested` or `proved`: the calibration's warning stands (outside the
registers class the test accepted an off-by-one), so `behaves` is tier 3 with a figure of its own, *functional*:
correct on every input tried, with full coverage, and owing a match. A function under src/ with such a verdict
is marked `// NON_MATCHING(functional): <reason>` (status M); tools/check.py reports one without a current
`behaves` row (a warning since 2026-12-15), and its --update makes a `behaves` row whose code changed `stale`, as
it does a `proved` one. Before a `behaves` is recorded, the test must reject small breakages
of the function's own text (mutants(): an integer constant one up or down, a comparison flipped or loosened, the
operands of a subtraction swapped; up to MUTANTS of them that compile to other code). A mutant that also
passes means the inputs cannot tell such a change apart, and the verdict is `inconclusive` instead: this
aims at the calibration's off-by-one. Since 2026-11-19 a mutant that passes is not yet a verdict: kill() runs the
mutant itself on targeted inputs (kill_candidates(): the constant the mutation changed and its neighbours on every
argument, word read and call result, the run's compares made equal, pairs set to one value), because the
systematic inputs keep a run only for new coverage of the original and so throw away the boundary input that
separates `<` from `<=`. An input that tells the mutant apart joins the function's inputs (EXTRA) and the
function is judged on it again. A mutant no input tells apart is then set aside only when the compiler shows it
to be the function itself (same_program(): the same code at another optimisation level, or the same optimised
IR; trivial compiler equivalence); otherwise it leaves the verdict `inconclusive`.
Since 2026-12-02 (RULES 10, the review's V6) the gate fails closed (survivor(), Gate): only a mutant the test
rejected (a run differed, or a targeted input told it apart) is evidence. One that does not build, builds to the
function's own digest, could not be judged (`inconclusive`) or is shown equivalent counts for nothing, and a
`behaves` needs at least MIN_REJECTED rejected and none surviving (or, for a body too small to make that many
that build to other code, every one of them rejected and at least MIN_REJECTED_SMALL: Gate.small_body(), said in
the detail; since RULES 14, owner 2026-12-09, only for a function whose file the tool can show holds no other
code, own_file_helpers(), a structural fail-closed rule, since the gate mutates the body and not such code); no body found (in the source; for a template's member, the include/ header that defines it; for an
alias of a library template's instance, the libc++ header that defines the template), no mutant made, or too
few rejected leaves it `inconclusive` and says which. The mutants are taken in mutants()' fixed order, each
judged with the function's own budget, until MUTANTS are rejected or MUTANT_TRIES built to other code have been
judged; the detail gives the counts, and the test's reasons for the mutants it could not judge.
The mutants (2026-12-03, V6 round 2; mutant_edits()): besides the three above, a store or call statement
dropped, a returned value made 0 or negated, an if's, while's or for's condition negated (an if's two arms
swapped), an else arm dropped, a call argument made 0 or swapped with the next, and && / ||, + / -, & / |,
<< / >> (and their compound assignments) swapped; the kinds take turns. A subtraction's operands are whole
member accesses (`a->x - b->x`); a case label keeps its value (two equal labels do not build). The new
instruction words of a mutant get P-code before it runs (ensure_pcode()): without them every run of a mutant
with another constant stopped at that word, and the mutant was unjudged.

Calibration, 2026-11-11 (docs/JOURNAL.md): of 300 byte-matching functions none failed (59 passed, 241 could
not be judged), and of 95 registers-only one-point mutants in 59 functions none that changes behaviour was
accepted, which bounds the miss rate near 3%, not at zero. A pass is evidence, not a proof (so `tested`, not
`proved`); a permuter is what turns it into a match. Since 2026-12-01 the calibration also holds statement-order mutants, the class the
one-point mutants never made (a load moved across a call, a store moved across a load through a pointer that may
be the same, two stores through such pointers swapped): tools/tests/test_equiv_calibration.py runs them on the
emulator with no game data, and the rounds above must reject every one before RULES may be raised.

Inputs: the oracle's (seeds, then a random walk kept for new instructions), and since 2026-11-13 a systematic
pass of this tool's own (more_inputs): each argument, each of the first memory words read and each of the
first call results, set to 0, 1, 2, the function's comparison constants and their neighbours, all bits set,
and for a memory word what the run's other words held. It reaches the null-argument path, the count that
hits zero and the `p == g_empty` branch, which is what full coverage most often lacked. Calibrated the same
day on 94 registers-only mutants: 64 rejected and none accepted without it, 66 rejected and none accepted
with it. Since 2026-11-14 it also tries every index of a jump table up to its bound (jump_table_bounds), makes each
register compare of a run equal by setting a word that held one side to the other (equal_variants: the
emulator records the compares' values), and when that still leaves an instruction or a branch outcome
unreached, sweeps once more, wider. Since 2026-12-01, then up to EXTRA_ROUNDS rounds aimed at what the runs
compared (more_inputs' targeted): float compares too, the compared bytes set wherever in the word they sit,
to the other side and one step past it either way (placed_variants); a call's x0 or f32 result set so
(result_variants; every f32 result was n + 0.5 before); a word the function loads again after a call set as a
callee might leave it (("w", ...) inputs); and a run that crashed given valid pointers. A function-local
static and its guard variable, which data/ does not name, sit at the original's addresses (pair_statics), and
no guard is preset (prepare()): the guard is an input, so a run takes the initialisation or skips it, both
versions alike. Since 2026-12-05 the runtime calls around it are modelled (RUNTIME_CALLS): __cxa_guard_acquire
returns 1 on a clear guard and 0 on a set one (or loses the race to another thread, which sets it), release sets
the guard, __cxa_atexit returns 0; each is still a call event, compared. And inputs with every guard the original
checks clear, every one set, each one clear alone, each acquire losing the race and each guard cleared again after
its release (guard_inputs, race_inputs), from the first runs, the runs each later phase keeps, and every sweep's
frontier: a guard checked late in a large function, or a second time, was before seen in one state only. Since
2026-12-11 (#1183), for a function whose inputs above all agreed and whose original they still leave short of full
coverage (coverage_incomplete(), on every run of the original), an operand phase after that comparison
(operand_rounds(); its inputs compared on their own after it, later_inputs(); a function's mutants and a second
judgement run the inputs it found, OPERAND_INPUTS, instead of searching again): every compare a run made,
those Machine.compares never recorded too (an immediate, a shifted or extended register, ccmp and ccmn, the register
a cbz or tbz tests: pcode_emu.int_compare), sets an input that holds one side's bytes, at any byte offset and in an
argument register, a memory word, a call's result or an out-parameter word, to the other side and one past it, and a
switch's bounds check to every index; and each input moved by one, where a compare deciding a one-way branch moves
with it, set to bring that side to the other (linear_variants). A function those phases covered gets no input more.

Needs the dump, the Ghidra-derived caches of the port oracle (build/port/abi_facts_v*.pickle and
pcode_cache.pickle; tools/worktree_setup.py --oracle copies them into a worktree) and, for names other than
fn_<addr>, build/port/addresses.json (tools/port_addresses.py). New instruction words go through
tools/ghidra/pcode.py, one process at a time.

Usage:
  python tools/equiv_test.py --version 2.1.0 FILE.cpp [...]   # the non-matching functions these files define
  python tools/equiv_test.py --version 2.1.0 --minor          # every file under src/ with NON_MATCHING(minor)
  python tools/equiv_test.py --version 2.1.0 --minor --unjudged  # only those with no row, or a `stale` one
  python tools/equiv_test.py --version 2.1.0 --rejudge --write  # every row of data/equivalence.csv again, under today's rules
  python tools/equiv_test.py --version 2.1.0 --prune --write  # drop the rows of functions that match now (no judging)
  python tools/equiv_test.py --version 2.1.0 --drafts         # the `registers or order` rows of drafts/index/
  python tools/equiv_test.py --version 2.1.0 --all-drafts     # every row of drafts/index/, any difference (--any-kind)
  python tools/equiv_test.py --version 2.1.0 --restamp        # dry: which rows of an older digest format match their code now
  python tools/equiv_test.py --version 2.1.0 --restamp --write  # rewrite those rows' digests in today's format (nothing judged)
  python tools/equiv_test.py --version 2.1.0 --rejudge --only 0x7100001760 0x7100004ef0  # these rows only
  python tools/equiv_test.py --version 2.1.0 --survivors OLD.json # what an earlier run left to a passing mutant
  ... --shard K/N      # with --drafts, --all-drafts, --survivors or --rejudge, the K-th of N parts (in parallel);
                       # with --minor, the functions whose address hashes to part K (in_shard())
  ... --work DIR       # objects and mutants under DIR instead of build/equiv/ (one per parallel run)
  ... --no-kill        # no targeted search for a passing mutant (the mutation check as before 2026-11-19)
  ... --no-tce         # no compiler equivalence for a mutant no input tells apart
  ... --any-kind       # judge every non-matching function: a pass of one that is not registers-only is `behaves`
  ... --write          # record the verdicts of functions under src/ in data/equivalence.csv
  ... --symbolic       # accepted, does nothing: both proofs run by default since 2026-12-01
  ... --prove-only     # the renaming walk and the symbolic proof only: a dry run, nothing written
  ... --json OUT       # every verdict with its detail; each one also goes to OUT.jsonl as it is reached
  ... --resume FILE    # take the verdicts FILE (a .jsonl or --json file) holds for code unchanged since; judge the rest
  ... --budget SECONDS # per function (default 60)
  ... --cross-check-memory GB # bound of a proved function's cross-check (default 12): stopped, it stays proved
  ... --max-seconds-per-function S --max-memory-mb MB  # judged in a worker process (supervise()): a function past
                       # either is `inconclusive` ("limit: time" or "limit: memory"), never written to the table nor
                       # taken by --resume, and the run goes on with the next one. Default: no limits
  ... --evidence-from JSON  # fill the proof and crosscheck columns of older proved rows from the run that judged them
  ... --carry          # after a rise of RULES: which rows under the previous rules stay current (--write: the allowlist)
data/equivalence.csv has one row per judged function of src/: address, the digest of the code that was judged
(sha256 of our function's bytes in the object, of what its relocations name, a function data/names.csv
names spelled as its fn_<addr> placeholder so that a rename leaves the row current, since 2026-12-03 of the
read-only data of our object it refers to, and since 2026-12-10 of the initial bytes of the function-local statics
it names: digest()), the verdict, the rules' version, the detail shortened, and for a `proved` row which proof holds
and how its emulator cross-check ended (`proof`, `crosscheck`; R2-18). A row whose digest is not the function's
code any more says nothing: `current()` is how a reader of the table tells. A run that rewrites the table (--write,
--write-from, --prune --write, --restamp --write) holds data/equivalence.csv.lock while it reads, changes and writes
it (table_lock()); a second writer waits up to 10 minutes, saying who holds it, then exits 3. Every entry written
must carry today's rules number, a `proved` one its proof and its cross-check's outcome, and the output of
--prove-only is never written (evidence_ok(): --write-from and --resume take nothing else).

Since 2026-12-10 (RULES 14, the second review's R2-16) a function-local static of ours that the emulator test places
at the original's object must start with the original's value (static_verdict(), before either proof): the test
itself reads the original's bytes there and never ours.

The committed verdicts are judged again (tools/equiv_audit.py, which also says when a fresh verdict counts as a
disagreement): a pull request's check judges every claim row it adds or changes, with no cap, when the repository
variable SELF_HOSTED_EQUIV_PR is on (.github/workflows/check-local.yml). Since 2026-12-15 (owner's decision 6) no
run judges the whole table again, nightly or by hand, and a row carries no run record (#1171's ledger,
data/verdict_runs.csv, is gone): what keeps a counted row honest is that re-judge of the rows a pull request adds
and tools/check.py --update, which makes a row whose code changed `stale` (above).

Accepted gaps (owner, 2026-12-15, decision 7: the proof and tier-3 machinery is frozen; no new prover, rule rise
or promotion round unless a counted row is shown wrong). Known, recorded here, and not fixed:
  - the result registers a proof and the emulator compare come from an estimate (abi_facts' ret_used, the
    passed-on result of result_main), not from a bound on what every caller reads (#1170). Measured against a
    bound: the return case exposes 26 `proved` rows and the call case 117, none of them shown wrong; no fix.
  - a self-recursive call is compared on our function's parameters only (pcode_emu.SELF_ARGS), not on every
    register the original passes it (#1170).
  - a bound-only difference (pcode_emu.BOUND_ONLY): since #1242 the judgment compares the inputs after it, but the
    mutation gate still counts such a mutant unjudged (gate_judging()), so a `behaves` it leaves short of
    MIN_REJECTED is `inconclusive`, never a pass (#1170).
  - #1170's independent P-code comparison of operand roles, and #1183's further coverage work, are parked.
  - tools/unflippable.py --check and tools/check.py's lines on `behaves` rows and NON_MATCHING(functional) marks
    are reports, not gates: tier 3, counted in no done figure.
"""

from __future__ import annotations

import argparse
import collections
import contextlib
import csv
import dataclasses
import hashlib
import json
import re
import subprocess
import sys
import time
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))

TABLE = ROOT / "data" / "equivalence.csv"
FIELDS = ["address", "digest", "verdict", "rules", "detail", "proof", "crosscheck"]
# `proof` and `crosscheck` (2026-12-10, the second review's R2-18): for a `proved` row, which proof holds ("walk" or
# "symbolic") and how the emulator cross-check ended: "pass", "inconclusive", or "not completed (<why>)" at its
# bound (owner, 2026-12-09: such a row stands, and is listed apart). record() writes them from the fields settled()
# returns, never from the detail, which data/equivalence.csv keeps shortened. Empty for any other verdict.
RULES = 14  # (a change of the digest's format alone raises DIGEST instead, since 2026-12-03: see there)
#            raise when a rule above, or the logic of either proof (tools/dread/renaming.py,
#            tools/dread/symbolic.py, or what this module feeds them) changes: rows of an older version are not
#            current. (A proof fix did not raise it before 2026-12-01, while the proofs granted nothing; since
#            RULES 6 a `proved` row rests on them, so every change to them raises it.)
#            (2: the digest covers what the relocations name, not the code bytes alone; 3, 2026-12-01: renamings
#            proved, callees write memory, pointers alias, coverage from compared inputs, the result from the IR,
#            whole stack objects; 4, 2026-12-01, the review of #830: no proof through a system call, a vector
#            orr/bic immediate or an escaping frame address while a save differs, the original's argument and
#            result registers checked, x30 at a tail call; alias offsets from the function's displacements, pointer
#            words aliased with each other, escaped stack objects written by later callees, alias rounds required;
#            `registers` keeps register width and branch targets; 5, 2026-12-01, the review of #838: alias offsets
#            from each base run's traced accesses, globals aliased with pointers, a function stored in data has
#            result_used None, a void result compared in x0 and s0/d0 where callers may read one; 6, owner
#            2026-12-01: only a proof grants tier 2; verdicts `proved` (walk or symbolic, cross-checked by the
#            emulator) and `tested` (the emulator alone) replace `pass`, and the symbolic proof runs by default;
#            7, 2026-12-02: a byte of a call's stack object the original stored from an undefined value is not
#            compared, as in memory: the contradiction at 0x7100d55920 was the test's, not the proof's; 8, 2026-12-02,
#            the triage of the --any-kind dry run: a call's stack object ends at the next frame address the
#            original's code forms anywhere, the indirect result buffer's bytes are no input of a callee that reads
#            x8, a recursive call is the original's address, read-only data and fn_<addr> aliases anchor at the
#            original's, imports resolve by mangled symbol; 9, 2026-12-02, rules D and H of the strict rules: a
#            byte of the function's own frame the original never set is not compared at a call, and stores to the
#            returned object may sit on either side of a call that cannot see it; 10, 2026-12-02, the review's
#            V6: the mutation gate of `behaves` fails closed: no body or no mutant is inconclusive, an unjudged
#            or equivalent mutant (same digest, or same_program()) is no evidence, at least MIN_REJECTED mutants
#            must be rejected (a small body: all, and at least MIN_REJECTED_SMALL), mutants run with the
#            function's own budget, get P-code for their own words, reach a body in a header or, for an alias of
#            a libc++ template's instance, in libc++, and are made by more operators (mutant_edits()); and the
#            cross-check of a proved function is bounded in memory and time (cross_check()): stopped, the proof's
#            verdict stands and its detail says the cross-check did not complete; 11, 2026-12-03, faults of the
#            harness the triage of #885 found: strcmp, strlen and memcmp write nothing and memcpy, memmove and
#            memset only their destination (LIBC_EFFECTS, owner 2026-12-02: these six only; each still an event);
#            an out-parameter pattern fills its object's own bytes, never past another stack argument of the same
#            call; the lift's run rewrites an escaped stack object as far as the original's run did; a literal of
#            several equal places the original points at goes to one our object does not reach by name, first one
#            that ends another literal of ours; a recursion compares only the argument registers our IR gives the
#            function (PARAMS), not every vector register its ABI facts over-approximate)
#            (Not raised, 2026-12-02: member comments, clone names, helpers run in place, writeback and statics
#            paired through their guards resolve only names that were unresolved before; for every function of
#            data/equivalence.csv and of the --any-kind dry run whose names all resolved, load() and the paired
#            statics came out identical, so no verdict a function could already reach changes.)
#            (12, 2026-12-05: the guard runtime modelled (RUNTIME_CALLS: __cxa_guard_acquire's result given by the
#            guard, release sets it, __cxa_atexit returns 0) and the guard inputs (guard_inputs, race_inputs and
#            more_inputs' flips); an unresolved name reported before the search, with the comparison's own verdict
#            and detail. These change runs only where the original calls the guard runtime or __cxa_atexit, or
#            makes a load-acquire, so the rows judged under 11 at the other addresses stay current
#            (data/equivalence_kept.csv, rules_current()); the proofs are untouched.)
#            (13, 2026-12-09, the second review's R2-1 and R2-21: operand roles from capstone joined with a table by
#            rule, a disagreement read and written (tools/dread/renaming.py); the callee facts read by union and
#            written as two sets (tools/abi_facts.py); the proofs compare a call's registers, and take the
#            function's own, by the facts' upper bound, not their estimate (arg_bound), from the complete table
#            (Context); the emulator test's input registers follow the bound, and a call where the two runs differ
#            only in a register of the bound outside the estimate makes the function inconclusive
#            (pcode_emu.BOUND_ONLY). Every function's facts may change: data/equivalence_kept.csv is emptied.)
#            (14, 2026-12-10, the second review's R2-16 and R2-17: a function-local static of ours placed at the
#            original's object must start with the original's value, before either proof or the emulator runs
#            (static_verdict(): `fail`, or `inconclusive` when it cannot be compared); and the small-body exception
#            of the mutation gate needs a function whose file the tool can show holds no other code it may run
#            (Gate.small_body(), own_file_helpers(), owner 2026-12-09). Only the rows of functions with such a static that differs, and the `behaves` rows
#            on the small-body exception, can change: the others are carried (carried(), written by --carry).)
#            (Not raised, 2026-12-11, #1183: the operand phase (operand_rounds()) and a cut trace traced again up to
#            WHOLE_TRACE (longer_trace()) run only after every earlier input was compared, as before, and only when
#            they all agreed and coverage_verdict says `inconclusive` (later_inputs()); the inputs they add are
#            compared on their own after that (compare_added()), so they can add a `fail` and never take one away
#            (review of #1210: compared together, an added agreement that ended without a fault stopped Oracle.check
#            taking a cut-off input again at 8x the limits). A `fail`, a bound-only, a void-result or an emulator
#            verdict is reached exactly as before; only a coverage `inconclusive` can change, and only by more inputs
#            compared, never by a rule relaxed. The proved rows whose cross-check was inconclusive are worth judging
#            again once: a cross-check may now pass, or find a contradiction.)
#            (Not raised, 2026-12-13, the owner's rule of 2026-12-12: a branch outcome no input can take counts as
#            covered when data/unflippable_branches.csv records it with a proof that holds on the original
#            (unflippable_exemption(), coverage_verdict). It changes only coverage_verdict, and only for a function
#            with a proved row: no other function's runs, inputs, comparisons or verdict change. No row of
#            data/equivalence.csv had one when the table began, so every row stays current; a verdict judged later
#            that rests on rows notes their key, and tools/unflippable.py --check reports it when they change. A
#            `fail` is never turned into a pass by it: it only drops a coverage requirement no input could meet.)
#            (Not raised, 2026-12-14, the coordinator's decision on #1247: for a function with a proved row whose
#            argument names `callee`, the made-up result of a call to a callee whose own code bounds it is drawn
#            from inside that bound (callee_bounds), in both versions' runs. It changes only such functions' runs;
#            no row of data/unflippable_branches.csv named `callee` then, so no verdict changes.)
#            (Not raised, 2026-12-13, #1170: port_lift.Oracle.check no longer stops at the first input with a bound-only
#            difference (pcode_emu.BOUND_ONLY) when it judges a function or a proof's cross-check: the inputs after it
#            are compared too, and a `fail` on one is the verdict; with none, the function is `inconclusive` with the
#            first such input's detail, as before, and its cut-off inputs are not taken again at RETRY_SCALE, as they
#            were not before. So a bound-only `inconclusive` can become a `fail`, and a proved row's bound-only
#            cross-check a contradiction; a pass is never reached by it. The mutation gate is unchanged: its mutants
#            are judged as before (gate_judging), a bound-only input leaving one unjudged. And abi_facts.split_params
#            finds the parameter list as the last balanced group, not at the first `(`, which only a name with a `(`
#            before its parameters reads differently; every import of the dump reads the same both ways (the
#            coordinator's check of #1242: 1,017 import stubs, identical facts).)
#            (Not raised, 2026-12-14, #1171, R2-17 steps 1-2: the mutation gate gains a helper phase after the body's
#            mutants (survivor(), helper_spans()): mutants of the other functions of the body's file that it names or
#            runs in place. It runs only when the body's mutants let `behaves` stand, and can only refuse: a
#            surviving helper mutant, or one whose compile a limit stops; none counts toward MIN_REJECTED. And the
#            small-body exception also needs no function body or macro in a project header the file includes
#            (header_helpers()). Both only take a `behaves` away; the body's mutants, their order and every count
#            the detail of a standing verdict gives are unchanged (the helper phase's counts are in --json only, and
#            in the detail of the verdict it refuses). Every `behaves` row whose file has a helper the body names or
#            runs was judged again under this change before it merged; the rows that fell were recorded.)
# A raise that changes only some functions' runs keeps the rows of the others current through an allowlist,
# data/equivalence_kept.csv (rules,address): a row judged under an older rules number is current only at an address
# listed with that number. It fails closed: a row the list does not name (one judged later by an older copy of this
# tool, say) is stale. 11 -> 12: every row under 11 in data/equivalence.csv on 2026-12-05 whose original calls none
# of __cxa_guard_acquire, __cxa_guard_release, __cxa_guard_abort and __cxa_atexit and makes no load-acquire (852 of
# 948). Addresses only, the binary's metadata; a raise that changes every function's runs empties the file. Since
# 13 -> 14 the file is written by `--carry --write` (carried()), never by hand, and holds only addresses with a row.
KEPT_TABLE = ROOT / "data" / "equivalence_kept.csv"
_kept: dict[str, frozenset[int]] | None = None


def read_kept(path: Path) -> dict[str, frozenset[int]]:
    """{older rules: the addresses whose rows judged under it are still current}, from an allowlist like
    data/equivalence_kept.csv (none when the file is missing)."""
    kept: dict[str, set[int]] = {}
    if path.exists():
        with path.open(encoding="utf-8", newline="") as fh:
            for r in csv.DictReader(fh):
                kept.setdefault(r["rules"], set()).add(int(r["address"], 16))
    return {k: frozenset(v) for k, v in kept.items()}


def rules_kept() -> dict[str, frozenset[int]]:
    """read_kept(KEPT_TABLE), read once."""
    global _kept
    if _kept is None:
        _kept = read_kept(KEPT_TABLE)
    return _kept


def rules_current(row: dict, kept: dict[str, frozenset[int]] | None = None) -> bool:
    """Whether a row of data/equivalence.csv was judged under rules that still hold for its function: today's
    RULES, or an older one whose allowlist (rules_kept()) names the row's address."""
    if row["rules"] == str(RULES):
        return True
    ok = (rules_kept() if kept is None else kept).get(row["rules"])
    return ok is not None and bool(row.get("address")) and int(row["address"], 16) in ok


PROVED, TESTED, BEHAVES = "proved", "tested", "behaves"  # the verdicts of tier 2, of the tested and functional figures
STALE = "stale"   # a claim whose code changed since it was judged (tools/check.py --update: demoted()); counts nowhere
PROOFS = {"walk": "the same instructions under a consistent register renaming (tools/dread/renaming.py)",
          "symbolic": "every effect in an equivalent order and every value the same (tools/dread/symbolic.py)"}
WORK = ROOT / "build" / "equiv"
MIN_COMPARED = 4         # inputs whose comparison reached a verdict, at least, for a pass


# --- the parts that need no game data (tools/tests/test_equiv_test.py) -------------------------------

DIGEST = "a3"  # the digest's format, its prefix: "a1" records the address a relocation's symbol stands for;
#                "a2" (2026-12-03) adds the read-only data the function refers to (digest()); "a3" (2026-12-10, the
#                second review's R2-16) adds the initial bytes of the function-local statics it names. A row of an
#                older format ("a2", "a1", or a legacy one with no prefix) is not current; `--restamp` rewrites it
#                as "a3" when its old digest still matches the code, and leaves it (stale) otherwise. A change of
#                format alone raises DIGEST, not RULES: no verdict changes with it.
OWN_ADDRESS = re.compile(r"(?:fn|g_unk|unk)_([0-9a-f]{10})")


def symbol_address(symbol: str) -> int | None:
    """The original address a (normalised) relocation symbol stands for, or None: a plain fn_/g_unk_/unk_<addr>,
    or a mangled function or global whose own name is one (the last source-name of its nested name _ZN...E, or
    its only source-name, _Z<n><name>...). The enclosing class and the parameter types are left out, so a type
    rename, which changes those spellings and no code, does not change the address."""
    from dread.names import source_names
    m = OWN_ADDRESS.fullmatch(symbol)
    if m:
        return int(m.group(1), 16)
    if not symbol.startswith("_Z"):
        return None
    rest = symbol[2:]
    if rest.startswith("N"):
        i = 1
        while i < len(rest) and rest[i] in "rVKRO":  # cv- and ref-qualifiers of a member function
            i += 1
        rest = rest[i:]
        own, end = None, 0
        for s, e, ident in source_names(rest):
            if s != end:
                break
            own, end = ident, e
        if own is None or not rest[end:].startswith("E"):
            return None
    else:
        names = source_names(rest)
        if not names or names[0][0] != 0:
            return None
        own = names[0][2]
    m = OWN_ADDRESS.fullmatch(own)
    return int(m.group(1), 16) if m else None


def _update(h, prefix: str, relocs, by_address: bool) -> None:
    from dread.names import normalise_symbol
    for off, r in sorted((relocs or {}).items()):
        if r.section:
            what = (r.data or b"").hex()
        else:
            symbol = normalise_symbol(r.symbol)
            a = symbol_address(symbol) if by_address else None
            what = f"{f'@{a:x}' if a is not None else symbol}+{r.addend}"
        h.update(f"|{prefix}{off}:{r.type}:{what}".encode())


def _hash(code: bytes, relocs, by_address: bool, rodata=None, statics=None) -> str:
    h = hashlib.sha256(code)
    _update(h, "", relocs, by_address)
    for i, d in enumerate(rodata or ()):
        h.update(f"|ro{i}<{','.join(map(str, d.via))}>:{d.data.hex()}".encode())
        _update(h, f"ro{i}.", d.relocs, by_address)
    # (by position, not by symbol: a static's mangled name holds its function's, which a rename changes; "a3")
    for i, (_, s) in enumerate(statics or ()):
        h.update(f"|st{i}:{s.kind}:{len(s.data)}:{s.data.hex()}".encode())
        _update(h, f"st{i}.", s.relocs, by_address)
    return h.hexdigest()[:32]


def digest(code: bytes, relocs=None, rodata=None, statics=None) -> str:
    """The identity of a judged function: its bytes in the object, what its relocations name and the read-only
    data it refers to. The bytes alone are not enough: the relocated fields are still zero there, so the same
    bytes can call another function or read another global. `relocs` maps an offset to an object with type,
    symbol, addend, section and data (asmdiff.ObjReloc); a string or constant counts by its content, not its
    place. A symbol is first normalised (dread.names.normalise_symbol: a function of data/names.csv, or a global
    of data/global_names.csv, is spelled as its placeholder); one that then stands for an original address
    (symbol_address) counts as that address, so neither a rename of the callee nor of a type in its parameters or
    class changes the digest; another callee or global does. Any other symbol (a library's, a vtable's) counts as
    spelled. `rodata` (asmdiff.ObjData, since "a2", 2026-12-03, the review's V3) is every other read-only range
    of our object the function's relocations point into, and those their relocations point into: a jump table,
    a lookup table, a constant object or a table of pointers, by its bytes and its relocations (named as above)
    and by how the function reaches it; how far a range reaches is asmdiff.read_object's extent(). `statics`
    (asmdiff.ObjFunction.statics, since "a3", 2026-12-10, the review's R2-16) is every function-local static and
    guard of our object the function's relocations name, in the order they are first named: its kind of memory,
    its size, its initial bytes and its relocations, so that a changed initial value makes a row stale (the
    emulator test places such a static at the original's address and never loads our bytes). Other writable data
    and data outside our object (the original's, at its address) are not in it."""
    return f"{DIGEST}:{_hash(code, relocs, True, rodata, statics)}"


def digest_of(f) -> str:
    """digest() of a function of an object (asmdiff.ObjFunction)."""
    return digest(f.code, f.relocs, getattr(f, "rodata", ()), getattr(f, "statics", ()))


def digest_a2(f) -> str:
    """The "a2" digest of a function of an object (no statics). Read only by --restamp."""
    return f"a2:{_hash(f.code, f.relocs, True, getattr(f, 'rodata', ()))}"


def code_identity(code: bytes, relocs=None) -> str:
    """The function's bytes and what its relocations name, without its read-only data: the "a1" digest, which
    the rows carried before "a2". --restamp reads it, and the mutation gate tells a mutant that builds to the same
    code by it (survivor(): as before "a2", so that the gate's verdicts did not change with the digest)."""
    return f"a1:{_hash(code, relocs, True)}"


def legacy_digest(code: bytes, relocs=None) -> str:
    """The digest before "a1": normalised spellings, no prefix. Read only by --restamp."""
    return _hash(code, relocs, False)


def digests(code: bytes, relocs=None, rodata=None, statics=None) -> tuple[str, ...]:
    """The digests current() accepts for this code: today's format only. A row of an older format ("a2", "a1", or
    the legacy one) is not current: --restamp rewrites it when its old digest still matches the code."""
    return (digest(code, relocs, rodata, statics),)


def digests_of(f) -> tuple[str, ...]:
    """digests() of a function of an object (asmdiff.ObjFunction)."""
    return digests(f.code, f.relocs, getattr(f, "rodata", ()), getattr(f, "statics", ()))


def with_headers(text: str) -> str:
    """`text` followed by the include/ headers it includes, directly or not: where a class template's
    member (defined in its header) is written."""
    seen: set[Path] = set()
    out = [text]
    todo = re.findall(r'^#include "([^"]+)"', text, re.M)
    while todo:
        h = ROOT / "include" / todo.pop()
        if h in seen or not h.is_file():
            continue
        seen.add(h)
        body = h.read_text(encoding="utf-8", errors="replace")
        out.append(body)
        todo += re.findall(r'^#include "([^"]+)"', body, re.M)
    return "\n".join(out)


def member_name(name: str) -> str:
    """The unqualified name of a data/functions/ name: `base::global::CRntVector<T>::Reserve` -> `Reserve`."""
    while True:
        bare = re.sub(r"<[^<>]*>", "", name)
        if bare == name:
            return name.split("::")[-1]
        name = bare


# --- the result's shape and the arguments, from the compiler (2026-12-01) -------------------------------
# The result used to be compared as the definition's return type spelled it, through a table of 19 type names: an
# enum, a typedef or a class returned in registers was not compared at all (review V2). The IR of our own function
# says what the compiler returns and in which registers, whatever the source calls the type.

UNKNOWN = "unknown"
_IR_INT = {"i1": "x8", "i8": "x8", "i16": "x16", "i32": "x32", "i64": "x64"}
_IR_SKIP = re.compile(r"\b(?:dso_local|dso_preemptable|internal|private|linkonce_odr|linkonce|weak_odr|weak|external|"
                      r"available_externally|hidden|protected|default|zeroext|signext|noalias|nonnull|inreg|noundef|"
                      r"returned|nocapture|readonly|readnone|writeonly|immarg|nest|swiftself|swifterror|"
                      r"dereferenceable(?:_or_null)?\(\d+\)|align \d+|byval(?:\([^)]*\))?|"
                      r"local_unnamed_addr|unnamed_addr|fastcc|ccc|coldcc)\b")
# The same with the attributes that end in `)` or a number skipped too (`\b` after `dereferenceable(4)` needs a word
# character next, so _IR_SKIP leaves it, and a parameter that has it, a reference, makes the arguments unknown).
# Only for SELF_ARGS (strict(), RULES 11): _IR_SKIP stays what the proofs' abi_registers were judged with.
_IR_SKIP_PARAMS = re.compile(_IR_SKIP.pattern[:-2] + r"(?!\w)")


def _ir_split(text: str) -> list[str]:
    """Top-level comma-separated parts of an IR list (types nest in {}, [], <> and ())."""
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch in "{[<(":
            depth += 1
        elif ch in "}]>)":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def _ir_type(t: str, types: dict | None = None) -> tuple[str, int, int] | None:
    """(class "x" or "v", registers, bytes of each) an IR type takes in registers under AAPCS64, or None when
    not known here. A pointer, an integer up to 64 bits: one x register; i128: two; float, double: one v
    register; a 64-bit vector: one v register of 8 bytes; an array or struct of one such type (the form clang
    coerces a small class to, or a named struct of floats: a homogeneous aggregate), flattened: one register
    each, up to 4 (x registers up to 2). `types`: the module's named types (%name -> its body)."""
    t = " ".join(t.split())
    if t.startswith("%") and not t.endswith("*"):
        body = (types or {}).get(t)
        if body is None:
            return None
        flat = _ir_flatten(body, types)
        return _ir_type("{ " + ", ".join(flat) + " }") if flat else None
    if t.endswith("*"):
        return ("x", 1, 8)
    if t in _IR_INT:
        return ("x", 1, int(_IR_INT[t][1:]) // 8)
    if t == "i128":
        return ("x", 2, 8)
    if t in ("float", "double"):
        return ("v", 1, 4 if t == "float" else 8)
    m = re.fullmatch(r"<(\d+) x (i8|i16|i32|i64|float|double)>", t)
    if m:
        size = int(m.group(1)) * {"i8": 1, "i16": 2, "i32": 4, "i64": 8, "float": 4, "double": 8}[m.group(2)]
        return ("v", 1, 8) if size == 8 else None
    m = re.fullmatch(r"\[(\d+) x (.+)\]", t)
    parts = [m.group(2)] * int(m.group(1)) if m else None
    if parts is None:
        m = re.fullmatch(r"\{ ?(.*?) ?\}", t)
        parts = _ir_split(m.group(1)) if m else None
    if not parts or len(set(parts)) != 1:
        return None
    one = _ir_type(parts[0])
    if one is None or one[1] != 1 or (one[0] == "x" and one[2] != 8):
        return None
    n = len(parts)
    return (one[0], n, one[2]) if n <= (2 if one[0] == "x" else 4) else None


def _ir_flatten(t: str, types: dict | None, depth: int = 0) -> list[str] | None:
    """The scalar members of a (named, nested) struct or array type, in order; None for anything else."""
    t = " ".join(t.split())
    if depth > 8:
        return None
    if t.startswith("%") and not t.endswith("*"):
        body = (types or {}).get(t)
        return _ir_flatten(body, types, depth + 1) if body is not None else None
    m = re.fullmatch(r"\[(\d+) x (.+)\]", t)
    if m:
        one = _ir_flatten(m.group(2), types, depth + 1)
        return one * int(m.group(1)) if one is not None else None
    m = re.fullmatch(r"<?\{ ?(.*?) ?\}>?", t)
    if m:
        out: list[str] = []
        for part in _ir_split(m.group(1)):
            one = _ir_flatten(part, types, depth + 1)
            if one is None:
                return None
            out += one
        return out
    return [t] if (t in _IR_INT or t in ("float", "double") or t.endswith("*")) else None


def ir_signature(ll: str, symbol: str, skip=_IR_SKIP) -> tuple[str | None, frozenset | None] | None:
    """(result kind, argument registers) of the definition of `symbol` in an LLVM IR listing, or None when it has
    no such definition. The result kind is what pcode_emu.compare compares: None (void, or a result returned in
    memory through x8, whose bytes are compared as writes), "x8"/"x16"/"x32"/"x64", "f32"/"f64", or "x64*2",
    "f32*n", "f64*n" for a small aggregate in registers; UNKNOWN for a shape not known here (the caller is then
    inconclusive). The argument registers are ("x", n) and ("v", n), or None when a parameter's place is not known
    here (every argument register may then hold an argument)."""
    m = re.search(rf'^define ([^\n]*?)@"?{re.escape(symbol)}"?\(', ll, re.M)
    if not m:
        # An alias: a constructor's complete-object symbol is one of its base-object one (-mconstructor-aliases);
        # an fn_<addr> name given to a template instance by __attribute__((alias)), `@fn_X = alias void (), bitcast
        # (... @mangled to void ()*)`, whose target is the first symbol after `alias`; or by module asm, `.set fn_X,
        # mangled`. The signature is the target's: the alias's own type is whatever the source declared it as.
        alias = re.search(rf'^@"?{re.escape(symbol)}"? = [^\n]*?\balias [^\n]*?@"?([\w.$]+)"?', ll, re.M) \
            or re.search(rf'^module asm "\s*\.set\s+"?{re.escape(symbol)}"?\s*,\s*"?([\w.$]+)"?\s*"', ll, re.M)
        return ir_signature(ll, alias.group(1), skip) if alias and alias.group(1) != symbol else None
    depth, i = 1, m.end()
    while depth and i < len(ll):
        depth += {"(": 1, ")": -1}.get(ll[i], 0)
        i += 1
    params = _ir_split(ll[m.end():i - 1])
    rtype = skip.sub(" ", m.group(1)).strip()
    rtype = " ".join(rtype.split())
    types = {k: v for k, v in re.findall(r'^(%[\w.$]+|%"[^"\n]+") = type (.+?)\s*$', ll, re.M)}
    if rtype == "void":
        kind = None
    else:
        shape = _ir_type(rtype, types)
        if shape is None:
            kind = UNKNOWN
        elif shape[0] == "x":
            kind = ("x64*2" if shape[1] == 2 else f"x{8 * shape[2]}")
        else:
            base = "f32" if shape[2] == 4 else "f64"
            kind = base if shape[1] == 1 else f"{base}*{shape[1]}"
    args: set | None = set()
    nx = nv = 0
    for p in params:
        if p == "...":
            args = None
            break
        if " sret" in f" {p}":
            args.add(("x", 8))
            continue
        ptype = skip.sub(" ", re.sub(r"\s%[\w.$]+$", "", p)).strip()
        shape = _ir_type(ptype, types)
        if shape is None:
            args = None
            break
        cls, n, _ = shape
        if cls == "x":
            if ptype == "i128" and nx % 2:
                nx += 1  # (an i128 starts at an even register)
            args.update(("x", k) for k in range(nx, min(nx + n, 8)))
            nx += n
        else:
            args.update(("v", k) for k in range(nv, min(nv + n, 8)))
            nv += n
    return kind, (frozenset(args) if args is not None else None)


_IR_SCALAR = {"i1": 1, "i8": 1, "i16": 2, "i32": 4, "i64": 8, "i128": 16, "half": 2, "float": 4, "double": 8}


def _ir_layout(t: str, types: dict, depth: int = 0) -> tuple[int, int] | None:
    """(size, alignment) of an IR type in memory under AArch64's data layout (natural alignment; a packed
    struct `<{ }>` aligned to 1), or None when not known here (an opaque or unknown type)."""
    t = " ".join(t.split())
    if depth > 32:
        return None
    if t.endswith("*"):
        return 8, 8
    if t in _IR_SCALAR:
        return _IR_SCALAR[t], _IR_SCALAR[t]
    if t.startswith("%"):
        body = types.get(t)
        return None if body is None or body == "opaque" else _ir_layout(body, types, depth + 1)
    m = re.fullmatch(r"\[(\d+) x (.+)\]", t)
    if m:
        one = _ir_layout(m.group(2), types, depth + 1)
        return (int(m.group(1)) * one[0], one[1]) if one else None
    m = re.fullmatch(r"<(\d+) x (.+)>", t)
    if m:
        one = _ir_layout(m.group(2), types, depth + 1)
        if not one:
            return None
        size = int(m.group(1)) * one[0]
        return size, min(max(size, 1), 16)
    m = re.fullmatch(r"(<?)\{ ?(.*?) ?\}(>?)", t)
    if m:
        packed = bool(m.group(1))
        off, align = 0, 1
        for part in (_ir_split(m.group(2)) if m.group(2) else []):
            one = _ir_layout(part, types, depth + 1)
            if one is None:
                return None
            a = 1 if packed else one[1]
            off = -(-off // a) * a + one[0]
            align = max(align, a)
        return -(-off // align) * align, align
    return None


def result_size(ll: str, symbol: str) -> int | None:
    """The size in bytes of the object the definition of `symbol` returns through x8 (its `sret` parameter's
    pointee, _ir_layout), or None when it has none or its size is not known here (rule H then relaxes nothing).
    An alias takes its target's, as in ir_signature."""
    m = re.search(rf'^define ([^\n]*?)@"?{re.escape(symbol)}"?\(', ll, re.M)
    if not m:
        alias = re.search(rf'^@"?{re.escape(symbol)}"? = [^\n]*?\balias [^\n]*?@"?([\w.$]+)"?', ll, re.M) \
            or re.search(rf'^module asm "\s*\.set\s+"?{re.escape(symbol)}"?\s*,\s*"?([\w.$]+)"?\s*"', ll, re.M)
        return result_size(ll, alias.group(1)) if alias and alias.group(1) != symbol else None
    depth, i = 1, m.end()
    while depth and i < len(ll):
        depth += {"(": 1, ")": -1}.get(ll[i], 0)
        i += 1
    sret = next((p for p in _ir_split(ll[m.end():i - 1]) if " sret" in f" {p}"), None)
    if sret is None:
        return None
    sret = re.sub(r"\bsret\([^)]*\)", "sret", sret)
    ptype = " ".join(w for w in _IR_SKIP.sub(" ", re.sub(r"\s%[\w.$]+$", "", sret)).split() if w != "sret")
    if not ptype.endswith("*"):
        return None
    types = {k: v for k, v in re.findall(r'^(%[\w.$]+|%"[^"\n]+") = type (.+?)\s*$', ll, re.M)}
    shape = _ir_layout(ptype[:-1], types)
    return shape[0] if shape and shape[0] > 0 else None


def result_registers(kind: str | None) -> list:
    """The registers a result kind of ir_signature occupies, for tools/dread/renaming.py."""
    if kind is None:
        return []
    base, _, n = kind.partition("*")
    count = int(n) if n else 1
    return [("x" if base[0] == "x" else "v", k) for k in range(count)]


def abi_registers(sig: tuple, orig_args, ret_used, main=frozenset(), shape=None) -> tuple[list, frozenset | None]:
    """(result registers, argument registers) for tools/dread/renaming.py: our IR's (ir_signature `sig`) widened
    by the original's own facts (tools/abi_facts.py), so that a parameter our declaration dropped, or a result it
    declares void, is still checked (review of 2026-12-01: the proof took both from our IR alone, and passed a
    difference in an argument register the callee reads, or in x0 the callers read). `orig_args`: the original's
    argument register keys (0-8, 100-107), None when not known (every register is then an argument). `ret_used`:
    whether callers read the result (None: not known, so they may); `main`: which of x0 (0) and s0/d0 (100) they
    read (empty: either); `shape`: abi_facts' result_shape (a result in x0:x1 or s0-s<n>)."""
    results = list(result_registers(sig[0]))
    if ret_used is not False:
        extra = [("x", 0)] if 0 in main else []
        extra += [("v", 0)] if 100 in main else []
        if not main:
            extra = [("x", 0), ("v", 0)]
        if shape:
            extra += [("x", 1)] if shape[0] == "x" else [("v", k) for k in range(1, shape[1])]
        results += [r for r in extra if r not in results]
    if sig[1] is None or orig_args is None:
        args = None
    else:
        args = frozenset(sig[1]) | frozenset(("x", k) if k < 100 else ("v", k - 100) for k in orig_args
                                             if k < 9 or 100 <= k < 108)
    return results, args


MUTANTS = 8             # mutants rejected (or one passed) when the gate stops (survivor())
MUTANT_TRIES = 16       # mutants built to other code and judged, at most: the gate's cost, each at the function's budget
# Mutants rejected, at least, for a `behaves` (Gate.refusal()). The data (2026-12-03, V6 round 2; the 146 rows
# that said `behaves` under RULES 9, judged with mutant_edits() and P-code for the mutants' words): the bodies
# make 1 to 64 mutants (median 17). Of the 106 with no survivor and 4 or more mutants that build to other code,
# every one reached 4 rejected and 96 the gate's 8; survivors (13 rows) came after 0 to 7 rejections, 7 of them
# within the first 2 mutants tried, so no count proves the inputs sharp: 4 is a floor every body with that many
# mutants met, and the gate goes on to MUTANTS whenever the body has them. 27 bodies make fewer than 4 mutants
# that build to other code (a constructor's few stores, a one-call wrapper): 6 of them had every one rejected,
# with 2 or 3 of them; 21 had 0 or 1. Gate.small_body() lets the 6 stand (every mutant the body has, judged and
# rejected, at least MIN_REJECTED_SMALL), and the detail says so; with 0 or 1 a `behaves` stays `inconclusive`.
MIN_REJECTED = 4
MIN_REJECTED_SMALL = 2
_COMPARE_SWAP = {"<": "<=", "<=": "<", ">": ">=", ">=": ">", "==": "!=", "!=": "=="}
_SKIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)


def body_span(text: str, address: int, name: str | None = None) -> tuple[int, int] | None:
    """(start, end) of the body of the definition of fn_<address> (or of `name`'s unqualified name) in
    `text`: the offsets just inside its braces; None when there is no such definition."""
    found = rf"fn_{address:x}"
    if name and not name.startswith("fn_"):
        found = rf"(?:fn_{address:x}|{re.escape(member_name(name))})"
    for m in re.finditer(rf"^[^;{{}}()=#\n]*?\b(?:\w+::)*{found}\s*\(", text, re.M):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        j = text.find("{", i)
        if j < 0 or ";" in text[i:j]:
            continue
        depth, k = 1, j + 1
        while depth and k < len(text):
            depth += {"{": 1, "}": -1}.get(text[k], 0)
            k += 1
        return j + 1, k - 1
    return None


# Binary operators swapped by mutants() (2026-12-03, V6 round 2); spaced, so `T&`, `->`, `<T>` and unary
# operators are not taken for them.
_OPERATOR_SWAP = {"&&": "||", "||": "&&", "+": "-", "-": "+", "&": "|", "|": "&", "<<": ">>", ">>": "<<",
                  "+=": "-=", "-=": "+=", "&=": "|=", "|=": "&="}
# A postfix expression with no call in it (a name, its members and subscripts): an operand mutants() may move.
_OPERAND = r"(?:[A-Za-z_]\w*(?:(?:->|\.)[A-Za-z_]\w*|\[[^\[\]\n]*\])*|\d+)"
_NOT_CALLS = {"if", "for", "while", "switch", "return", "sizeof", "alignof", "decltype", "alignas", "offsetof",
              "__attribute__", "asm", "defined", "static_assert", "catch", "noexcept"}
_NOT_STATEMENTS = re.compile(r"(?:return|break|continue|goto|case|default|if|for|while|do|else|switch|typedef|"
                             r"using|static_assert|delete|throw|template)\b")
MUTATIONS = ("constant", "comparison", "operands", "operator", "statement", "return", "condition", "else",
             "argument")   # mutants()' kinds, in the order they take turns


def _close(text: str, i: int) -> int:
    """The offset just past the bracket that closes the one at text[i] ((, [ or {); -1 when none does."""
    pair = {"(": ")", "[": "]", "{": "}"}[text[i]]
    depth = 0
    for k in range(i, len(text)):
        if text[k] == text[i]:
            depth += 1
        elif text[k] == pair:
            depth -= 1
            if not depth:
                return k + 1
    return -1


def _top_level(text: str, sep: str) -> list[int]:
    """The offsets of `sep` (one character) in `text` outside any bracket."""
    depth, out = 0, []
    for k, c in enumerate(text):
        depth += (c in "([{") - (c in ")]}")
        if c == sep and not depth:
            out.append(k)
    return out


def _assignment(stmt: str) -> int | None:
    """The offset of the top-level assignment operator in `stmt` (=, or the = of a compound one), or None."""
    depth = 0
    for k, c in enumerate(stmt):
        depth += (c in "([{") - (c in ")]}")
        if c == "=" and not depth and stmt[k + 1:k + 2] != "=" and stmt[k - 1:k] not in ("=", "!", "<", ">") \
                or c == "=" and not depth and stmt[k - 2:k] in ("<<", ">>"):
            return k
    return None


def _spread(n: int) -> list[int]:
    """0 .. n-1 in an order that spreads over the range (bit-reversed): 0, n/2, n/4, 3n/4, ..."""
    bits = max(1, (n - 1).bit_length())
    return sorted(range(n), key=lambda i: int(format(i, f"0{bits}b")[::-1], 2))


def mutant_edits(body: str) -> list[tuple[str, int, int, str]]:
    """The one-point changes mutants() makes of a function's body: (kind, start, end, replacement), by kind
    (MUTATIONS). Textual and cheap, with no types known: a change that does not build counts for nothing in the
    gate. Comments and string or character literals are left alone.
    - constant: an integer one up or down (not a case label: two equal labels do not build);
    - comparison: flipped (== and !=) or loosened (< and <=);
    - operands: the two operands of a subtraction swapped (each a name with its members and subscripts);
    - operator: && and ||, + and -, & and |, << and >>, += and -=, &= and |= swapped;
    - statement: an expression statement on a line of its own that stores (an assignment, ++ or --) or calls,
      replaced by an empty one;
    - return: the returned expression replaced by 0, or negated (!);
    - condition: the condition of an if, a while or a for negated as a whole (the same as swapping an if's arms);
    - else: an else arm (a braced block, or an `else if` with its block) dropped;
    - argument: one argument of a call replaced by 0, or swapped with the next one."""
    skip = [(m.start(), m.end()) for m in _SKIP.finditer(body)]

    def free(a: int, b: int) -> bool:
        return not any(x < b and a < y for x, y in skip)
    edits: list[tuple[str, int, int, str]] = []

    def add(kind: str, a: int, b: int, new: str) -> None:
        if free(a, b) and body[a:b] != new:
            edits.append((kind, a, b, new))
    for m in re.finditer(r"(?<![\w.])(\d+)(?![\w.])", body):
        if re.search(r"\bcase\s+$", body[max(0, m.start() - 12):m.start()]):
            continue
        v = int(m.group(1))
        add("constant", m.start(), m.end(), str(v + 1))
        if v:
            add("constant", m.start(), m.end(), str(v - 1))
    for m in re.finditer(r" (<=|>=|==|!=|<|>) ", body):  # spaced: a binary comparison, not <T> or ->
        add("comparison", m.start() + 1, m.end() - 1, _COMPARE_SWAP[m.group(1)])
    for m in re.finditer(rf"(?<![\w.>:\])])({_OPERAND}) - ({_OPERAND})(?![\w(\[.]|->|::)", body):
        if m.group(1) != m.group(2):
            add("operands", m.start(), m.end(), f"{m.group(2)} - {m.group(1)}")
    for m in re.finditer(r"(?<=[\w)\]]) (&&|\|\||<<|>>|\+=|-=|&=|\|=|\+|-|&|\|) (?=[\w(!*&-])", body):
        add("operator", m.start(1), m.end(1), _OPERATOR_SWAP[m.group(1)])
    for m in re.finditer(r"^[ \t]*(\S[^\n]*?);[ \t]*(?://[^\n]*)?$", body, re.M):
        stmt = m.group(1)
        if _NOT_STATEMENTS.match(stmt) or ";" in stmt:
            continue
        bare = re.sub(r"\[[^\[\]]*\]", "[]", stmt)
        if bare.count("(") != bare.count(")") or bare.count("{") != bare.count("}"):
            continue
        k = _assignment(bare)
        if k is not None:
            lhs = bare[:k].rstrip("+-*/%&|^<> ")
            store = bool(lhs) and not re.search(r"\s", lhs.strip()) and not lhs.strip().endswith(">")
        else:
            store = bool(re.fullmatch(r"(?:\+\+|--)\S+|\S+(?:\+\+|--)", bare))
        call = k is None and bare.endswith(")") and "(" in bare and \
            not re.search(r"\s", bare[:bare.index("(")]) and bare[:bare.index("(")] not in _NOT_CALLS and \
            bare.index("(") > 0
        if store or call:
            add("statement", m.start(1), m.end(1) + 1, ";")
    for m in re.finditer(r"\breturn\s+([^;]+);", body):
        expr = m.group(1).strip()
        if expr not in ("0", "nullptr", "false", "NULL"):
            add("return", m.start(1), m.end(1), "0")
        add("return", m.start(1), m.end(1), expr[1:].lstrip() if expr.startswith("!") else f"!({expr})")
    for m in re.finditer(r"\b(if|while|for)\s*(\()", body):
        if body[m.end(1):m.start(2)].strip():   # (if constexpr)
            continue
        end = _close(body, m.start(2))
        if end < 0:
            continue
        inner = body[m.start(2) + 1:end - 1]
        if m.group(1) == "for":
            semis = _top_level(inner, ";")
            if len(semis) != 2 or not inner[semis[0] + 1:semis[1]].strip():
                continue
            a, b = m.start(2) + 1 + semis[0] + 1, m.start(2) + 1 + semis[1]
            add("condition", a, b, f" !({body[a:b].strip()})")
        elif inner.strip():
            add("condition", m.start(2) + 1, end - 1, f"!({inner})")
    for m in re.finditer(r"\belse\s*(?:if\s*(\()|(\{))", body):
        if m.group(2):
            end = _close(body, m.start(2))
        else:
            close = _close(body, m.start(1))
            brace = re.match(r"\s*\{", body[close:]) if close > 0 else None
            end = _close(body, close + brace.end() - 1) if brace else -1
        if end > 0:
            add("else", m.start(), end, "")
    for m in re.finditer(r"\b([A-Za-z_]\w*)(\()", body):
        if m.group(1) in _NOT_CALLS or body[max(0, m.start() - 1)] in "#" or \
                re.search(r"(?:\b(?:void|struct|class|enum)|[\w*&>])[ \t]+$", body[max(0, m.start() - 24):m.start()]) \
                and not re.search(r"\b(?:return|else|case)\s+$", body[max(0, m.start() - 24):m.start()]):
            continue   # (a declaration or a definition, not a call)
        end = _close(body, m.start(2))
        if end < 0:
            continue
        inner = body[m.start(2) + 1:end - 1]
        if not inner.strip():
            continue
        cuts = [-1, *_top_level(inner, ","), len(inner)]
        args = [(m.start(2) + 1 + cuts[i] + 1, m.start(2) + 1 + cuts[i + 1]) for i in range(len(cuts) - 1)]
        for i, (a, b) in enumerate(args):
            arg = body[a:b].strip()
            lead = len(body[a:b]) - len(body[a:b].lstrip())
            if arg not in ("0", "nullptr", "false"):
                add("argument", a + lead, b, "0")
            if i + 1 < len(args):
                nxt = body[args[i + 1][0]:args[i + 1][1]].strip()
                if nxt != arg:
                    add("argument", a, args[i + 1][1], f"{' ' * lead}{nxt}, {arg}")
    return edits


def mutants(text: str, span: tuple[int, int], limit: int = 64) -> list[str]:
    """Texts that differ from `text` by one small change inside `span` (a function's body): mutant_edits(), the
    kinds taking turns (MUTATIONS' order) and each kind's changes spread over the body, so that the gate's first
    mutants are of every kind and from all of the body; no two alike; at most `limit`."""
    lo, hi = span
    body = text[lo:hi]
    by_kind: dict[str, list[tuple[int, int, str]]] = {k: [] for k in MUTATIONS}
    for kind, a, b, new in sorted(mutant_edits(body), key=lambda e: (e[1], e[2], e[3])):
        by_kind[kind].append((a, b, new))
    queues = [[edits[i] for i in _spread(len(edits))] for edits in by_kind.values() if edits]
    out: list[str] = []
    seen = {text}
    while queues and len(out) < limit:
        for q in list(queues):
            if not q:
                queues.remove(q)
                continue
            a, b, new = q.pop(0)
            t = text[:lo] + body[:a] + new + body[b:] + text[hi:]
            if t not in seen and len(out) < limit:
                seen.add(t)
                out.append(t)
    return out


_NOT_FUNCTIONS = _NOT_CALLS | {"else", "do", "try", "new", "delete", "throw", "operator"}


def file_bodies(text: str) -> list[tuple[str, tuple[int, int]]]:
    """(unqualified name, body span) of every function definition in `text` with a body of its own, outermost
    only (a lambda or a local class's member inside a body is part of that body), in the file's order: a free
    function, an out-of-line member, a member defined in its class, a constructor or destructor. Comments and
    literals are blanked first. Textual, as body_span() is: a definition it does not see is not mutated (the
    helper phase can only refuse, so a miss loses evidence and never grants a verdict)."""
    clean = _SKIP.sub(lambda m: " " * len(m.group()), text)
    out: list[tuple[str, tuple[int, int]]] = []
    end = -1
    for m in re.finditer(r"^[^;{}()=#\n]*?\b(?:\w+::)*(~?[A-Za-z_]\w*)\s*\(", clean, re.M):
        if m.start() < end or m.group(1) in _NOT_FUNCTIONS:
            continue
        i = _close(clean, m.end() - 1)
        if i < 0:
            continue
        j = clean.find("{", i)
        if j < 0 or ";" in clean[i:j] or "}" in clean[i:j]:
            continue
        k = _close(clean, j)
        if k < 0:
            continue
        out.append((m.group(1).lstrip("~"), (j + 1, k - 1)))
        end = k
    return out


def helper_spans(text: str, span: tuple[int, int], run_in_place: set[str] = frozenset()) -> list[tuple[str, tuple[int, int]]]:
    """The other function bodies of the file `text` that the body at `span` may run (R2-17 steps 1-2): those whose
    name the body names (a word of its text), those it runs in place (`run_in_place`, unqualified names from the
    object: helper_ranges()), and, transitively, those such a helper names. A body whose span holds or lies in
    `span` is the function itself. In the file's order."""
    bodies = [(n, s) for n, s in file_bodies(text) if not (s[0] <= span[0] and span[1] <= s[1])
              and not (span[0] <= s[0] and s[1] <= span[1])]
    clean = _SKIP.sub(lambda m: " " * len(m.group()), text)

    def words(s: tuple[int, int]) -> set[str]:
        return set(re.findall(r"[A-Za-z_]\w*", clean[s[0]:s[1]]))
    want = words(span) | {member_name(n).lstrip("~") for n in run_in_place}
    chosen: set[int] = set()
    grew = True
    while grew:
        grew = False
        for i, (n, s) in enumerate(bodies):
            if i not in chosen and n in want:
                chosen.add(i)
                want |= words(s)
                grew = True
    return [bodies[i] for i in sorted(chosen)]


def helper_mutants(text: str, spans: list[tuple[str, tuple[int, int]]], limit: int = 32) -> list[str]:
    """Mutants of the helpers' bodies (mutants() of each), the helpers taking turns in the file's order, at most
    `limit`, none alike."""
    queues = [mutants(text, s) for _, s in spans]
    out: list[str] = []
    seen = {text}
    while any(queues) and len(out) < limit:
        for q in queues:
            if q and len(out) < limit:
                t = q.pop(0)
                if t not in seen:
                    seen.add(t)
                    out.append(t)
    return out


HELPER_MUTANTS = 32   # helper mutant texts made, at most (helper_mutants())
HELPER_TRIES = 8      # helper mutants built to other code and judged, at most (a survivor among them refuses)


@dataclasses.dataclass
class Gate:
    """What the mutation gate (survivor()) did with one function's mutants. Only `rejected` is evidence that the
    test sees such changes: a mutant that did not build, built to the function's own code, could not be judged
    or that the compiler shows to be the function itself says nothing either way (2026-12-02, the review's V6)."""
    where: str = ""        # the file whose text holds the body that was mutated ("" when none was found)
    made: int = 0          # mutant texts mutants() made of the body
    tried: int = 0         # of them, those that built to other code and were judged
    no_build: int = 0      # did not compile, or the function is not in the object
    same_code: int = 0     # built to the function's own code and relocations: equivalent, not evidence
    rejected: int = 0      # a run differed (`fail`), or a targeted input told the passing mutant apart
    told_apart: int = 0    # of `rejected`, those a targeted input (kill()) told apart
    unjudged: int = 0      # the test could not judge the mutant (`inconclusive`): no evidence either way
    equivalent: int = 0    # passed, and same_program() shows it to be the function itself
    survivor: str | None = None   # the first mutant that passed and nothing told apart
    why_unjudged: list[str] = dataclasses.field(default_factory=list)   # the test's reasons, the first 3 distinct
    exhausted: bool = False   # every mutant made was built (and each one of other code judged) before it stopped
    # a mutant's compile a limit stopped (compile_mutant(), MutantStopped): its reason. The gate stops there and
    # refuses: such a mutant is no `no_build`, as it might have built and survived (#1251's review)
    stopped: str = ""
    # why the function may run code of its own file (own_file_helpers(), fail-closed): a body whose file has any
    # gets no small-body exception (owner, 2026-12-09, R2-17)
    own_helpers: list[str] = dataclasses.field(default_factory=list)
    # why it may run code of a project header it includes (header_helpers(); 2026-12-14, #1171): no small-body
    # exception either. Apart from own_helpers so that summary(), and with it a standing verdict's row, is unchanged
    header_helpers: list[str] = dataclasses.field(default_factory=list)
    # The helper phase (2026-12-14, R2-17 steps 1-2; helper_mutants()): mutants of the other functions of the body's
    # file that it names or runs in place, judged after the body's when those let the verdict stand. They can only
    # refuse (a survivor, or a compile a limit stopped): none counts toward MIN_REJECTED, so the body's own
    # requirement is unchanged and no verdict the gate refused before can stand now.
    helpers: list[str] = dataclasses.field(default_factory=list)   # the helpers mutated, by name
    helper_made: int = 0       # mutant texts made of them
    helper_tried: int = 0      # of them, those that built to other code (the function's or a helper it runs) and judged
    helper_same_code: int = 0  # built to the same code for the function and every helper it runs in place
    helper_no_build: int = 0
    helper_rejected: int = 0
    helper_unjudged: int = 0
    helper_equivalent: int = 0

    def summary(self) -> str:
        return (f"mutants {self.made} made, {self.tried} tried, {self.rejected} rejected, {self.unjudged} unjudged, "
                f"{self.same_code} same code, {self.no_build} no build, {self.equivalent} equivalent"
                + (f" ({self.told_apart} told apart by a targeted input)" if self.told_apart else "")
                + (f" (its own file has {'; '.join(self.own_helpers[:3])})" if self.own_helpers else "")
                + (f" (unjudged: {' | '.join(short(w, 70) for w in self.why_unjudged)})" if self.why_unjudged else "")
                + (f" (stopped: {self.stopped})" if self.stopped else "")
                + (f"; helper mutants of {', '.join(self.helpers[:3])}: {self.helper_made} made, {self.helper_tried} "
                   f"tried, {self.helper_rejected} rejected" if self.helper_survivor else ""))

    @property
    def helper_survivor(self) -> bool:
        """Whether the refusal came from the helper phase (the summary then gives its counts; a verdict that stands
        keeps the summary it had before the phase existed, so its recorded row does not change)."""
        return bool(self.survivor and self.survivor.startswith("helper "))

    def refusal(self) -> str | None:
        """Why the gate does not let a `behaves` stand (the verdict is `inconclusive` then), or None. It fails
        closed: no body, no mutant, a mutant's compile stopped by a limit, a survivor, or fewer than MIN_REJECTED
        mutants rejected."""
        if not self.where:
            return "no body of the function found to mutate (its source or the headers it includes)"
        if not self.made:
            return f"no mutant can be made of its body ({self.where})"
        if self.stopped:
            return f"{self.stopped}, so whether that mutant would survive is not known"
        if self.survivor:
            return f"{self.survivor}: the inputs cannot tell such a change apart"
        if self.rejected < MIN_REJECTED and not self.small_body():
            return f"only {self.rejected} mutants rejected (at least {MIN_REJECTED}): too few to show the test " \
                   "sees such changes" + (f"; no small-body exception, as its own file has {self.own_helpers[0]}"
                                          if self.own_helpers else
                                          f"; no small-body exception, as it includes {self.header_helpers[0]}"
                                          if self.header_helpers else "")
        return None

    def small_body(self) -> bool:
        """The one exception to MIN_REJECTED: a body so small that fewer than MIN_REJECTED of its mutants build to
        other code, every one was built and judged, every one judged was rejected, and at least
        MIN_REJECTED_SMALL were (2026-12-03, V6 round 2: the data at MIN_REJECTED), and whose file the tool can show
        holds no code it may run but its own (own_file_helpers(): no other function body, macro, include of a non-header,
        class with a member function, lambda or unrecognised file-scope form; owner, 2026-12-09, the second
        review's R2-17: such code holds logic the gate does not mutate, so the full requirement stands), nor any
        project header it includes (header_helpers(), 2026-12-14, #1171: the owner's "own file" read to cover the
        code a header brings into it)."""
        return self.exhausted and self.tried < MIN_REJECTED and self.rejected == self.tried \
            and self.rejected >= MIN_REJECTED_SMALL and not self.survivor and not self.own_helpers \
            and not self.header_helpers and not self.stopped


_PP_LINE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)   # a preprocessor line, with its continuations
_PP_DEFINE = re.compile(r"#[ \t]*define[ \t]+(\w+)(\()?(.*)", re.S)
# Parts of a declaration that hold parentheses or brackets but run nothing: an attribute, alignment or decltype.
_DECL_NOISE = re.compile(r"\b(?:__attribute__|alignas|decltype|__declspec)\s*\(|\[\[")
_DECL_QUALIFIERS = frozenset({"const", "volatile", "noexcept", "override", "final", "throw", "mutable"})


def _balanced_end(text: str, i: int, open_: str, close: str) -> int:
    """The index just past the `close` that balances the `open_` at text[i] (len(text) when there is none)."""
    depth = 0
    for j in range(i, len(text)):
        if text[j] == open_:
            depth += 1
        elif text[j] == close:
            depth -= 1
            if not depth:
                return j + 1
    return len(text)


def _strip_decl_noise(s: str) -> str:
    """`s` with each attribute, alignas, decltype and `<...>` group replaced by a space (a declaration's part)."""
    while (m := _DECL_NOISE.search(s)):
        end = _balanced_end(s, m.start(), "[", "]") if m.group() == "[[" else _balanced_end(s, m.end() - 1, "(", ")")
        s = s[:m.start()] + " " + s[end:]
    while (i := s.find("<")) >= 0:
        s = s[:i] + " " + s[_balanced_end(s, i, "<", ">"):]
    return s


_DECL_TOKEN = re.compile(r"\s*(?:(?P<word>[A-Za-z_]\w*)|(?P<group>\()|(?P<arr>\[)|(?P<punct>::|->|&&|[*&,~])|(?P<other>\S))")


def _declaration_shape(s: str, function: bool) -> bool:
    """Whether `s`, the declarator part of a file-scope declaration (before any `=`, with comments and literals
    blanked), is one the tool recognises: a type and a name (`int x`, `int kT[4]`, `S Make(int* q)`,
    `int (*const H)(int)`), parentheses only where a declarator has them, and after the first parenthesised group
    only another group, an array bound, a qualifier (const, noexcept...) or a trailing return type. With `function`
    it must be a function's head (a name followed by its parameters). Anything else, an identifier followed by `(`
    and then by another name (`DEFINE_HELPER(H) int x`, `DECL(S) S Make()`), a lone name, is not recognised."""
    s = _strip_decl_noise(s)
    for kw in ("template", "extern", "static", "inline", "constexpr", "virtual", "explicit", "friend"):
        s = re.sub(rf"\b{kw}\b", " ", s)
    names, groups, after_group, trailing = 0, 0, False, False
    i = 0
    while i < len(s):
        m = _DECL_TOKEN.match(s, i)
        if not m or not m.group().strip():
            break
        i = m.end()
        if m.group("word"):
            if trailing:
                continue
            if after_group:
                if m.group("word") in _DECL_QUALIFIERS:
                    continue
                return False                        # a name after `(...)`: not a declarator
            names += 1
        elif m.group("group"):
            if not names:
                return False                        # `(` with no type before it
            if not after_group and s[m.end():].lstrip()[:1] in ("*", "&"):
                names += 1                          # a declarator in parentheses: `int (*const H)(int)`
            i = _balanced_end(s, m.start("group"), "(", ")")
            groups += 1
            after_group = True
        elif m.group("arr"):
            i = _balanced_end(s, m.start("arr"), "[", "]")
        elif m.group("punct") == "->":
            if not after_group:
                return False
            trailing = True
        elif m.group("punct") == "," and after_group:
            return False                            # `f(x), g` and the like: not recognised
        elif m.group("punct") == "~":
            return False
        elif m.group("other"):
            return False
    return names >= 2 and (groups >= 1 or not function)


def own_file_helpers(text: str, span: tuple[int, int]) -> list[str]:
    """Why the function whose body is `span` of `text` (the file that holds it, mutated_body()) may run code of its
    own file; empty only when the tool can show it cannot (owner, 2026-12-09, R2-17: a small body that runs code
    of its own file gets no small-body exception, since the gate mutates the body and not that code). A structural
    rule, not a search for names (the review of #1163, 2026-12-10): with comments and literals blanked and
    preprocessor conditionals ignored (both branches are read), the exception is granted only when the file holds
    (a) no function body but this function's own: every `{` block is a namespace or `extern "C"` block, a class,
    struct, union or enum body, or the initializer of a data definition (`... = {`), or it counts;
    (b) no `#define` of any kind (the third review of #1163: an object-like one may hold code too, `#define SCALE
    a*3+1`);
    (c) no class, struct or union with a member function or special member written in it (any parenthesis or
    `~` in its body, or an `operator`, counts);
    (d) no lambda outside this function (a `[` that is not a subscript, an array bound or an attribute);
    (e) no file-scope declaration the tool cannot recognise as one (_declaration_shape(): an identifier followed by
    `(` and then a name is a macro invocation, and so is a lone name), this function's own head included;
    (f) no `#include` but of a header: `<...>`, or `"..."` ending `.h` or `.hpp` (an `.inc` or `.cpp` may bring
    bodies; an include through a macro is not recognised).
    Data definitions (tables, constants, plain structs, aliases, declarations) withhold nothing. Anything
    unrecognised withholds; it may withhold the exception from a body that deserves it, never the reverse. Code in
    an included header is not looked at (a follow-up)."""
    clean = _SKIP.sub(lambda m: " " * len(m.group()), text)
    out: list[str] = []

    def line(i: int) -> int:
        return clean.count("\n", 0, len(clean) - len(clean[i:].lstrip())) + 1

    for m in _PP_LINE.finditer(clean):
        d = _PP_DEFINE.match(m.group().strip())
        if d:
            out.append(f"the macro {d.group(1)} (line {line(m.start())})")              # (b)
        elif re.match(r"\s*#\s*include\b", m.group()):
            inc = re.match(r'\s*#\s*include\s*(<[^>\n]*>|"[^"\n]*")\s*$', text[m.start():m.end()])
            if not inc or (inc.group(1)[0] == '"' and not re.search(r"\.(?:h|hpp)\"$", inc.group(1))):
                out.append(f"an include of a file that is not a header (line {line(m.start())})")  # (f)
        clean = clean[:m.start()] + re.sub(r"[^\n]", " ", m.group()) + clean[m.end():]
    head_start = max(clean.rfind(c, 0, span[0] - 1) for c in ";{}") + 1
    if not _declaration_shape(clean[head_start:span[0] - 1], function=True):
        out.append(f"a form before the function's own head (line {line(head_start)})")      # (e)
    rest = clean[:head_start] + re.sub(r"[^\n]", " ", clean[head_start:span[1] + 1]) + clean[span[1] + 1:]

    for m in re.finditer(r"\[", rest):                                                  # (d)
        if rest[m.start() + 1:m.start() + 2] == "[" or rest[m.start() - 1:m.start()] == "[":
            continue
        before = rest[:m.start()].rstrip()
        if before and (before[-1].isalnum() or before[-1] in "_)]"):
            continue
        out.append(f"a lambda (line {line(m.start())})")
        break

    def statement(s: str, at: int) -> None:
        """A brace-less file-scope declaration ending in `;` (or the file)."""
        if not s.strip():
            return
        if re.match(r"\s*(?:using|typedef|static_assert|namespace)\b", s):
            return
        if re.match(r"\s*(?:template\s*<[^;]*>\s*)?(?:struct|class|union|enum)\b[^(]*$", s):
            return                                                                       # a forward declaration
        decl = s
        depth = 0
        for k, c in enumerate(s):
            depth += {"(": 1, ")": -1, "[": 1, "]": -1, "<": 1, ">": -1}.get(c, 0)
            if c == "=" and depth <= 0:
                decl = s[:k]
                break
        if re.search(r"\boperator\b", decl) or not _declaration_shape(decl, function=False):
            out.append(f"an unrecognised file-scope form (line {line(at)})")             # (e)

    def scope(i: int, end: int) -> None:
        """Read the file-scope text rest[i:end]: namespace and extern "C" blocks are read as file scope."""
        start = i
        continuing = False          # after a class or initializer block, until the `;` that ends the declaration
        while i < end:
            c = rest[i]
            if c == ";":
                if not continuing:
                    statement(rest[start:i], start)
                continuing, start = False, i + 1
            elif c == "}":
                out.append(f"an unbalanced brace (line {line(i)})")
                start = i + 1
            elif c == "{":
                close = _balanced_end(rest, i, "{", "}")
                head = rest[start:i]
                h = _strip_decl_noise(head)
                if continuing:
                    out.append(f"a block after a declaration (line {line(i)})")
                elif re.fullmatch(r"\s*(?:inline\s+)?namespace(?:\s+[\w:]+)?\s*", h) or \
                        re.fullmatch(r"\s*extern\s*", h):
                    scope(i + 1, close - 1)
                elif (k := re.fullmatch(r"\s*(?:typedef\s+)?(?:template\s*)?(struct|class|union|enum)\b"
                                        r"(?:\s+(?:class|struct))?(?:\s+\w+)?(?:\s+final)?\s*(?::[^(]*)?", h)):
                    body = rest[i + 1:close - 1]
                    if k.group(1) != "enum" and re.search(r"[(~]|\boperator\b", body):
                        out.append(f"a {k.group(1)} with a member function (line {line(i)})")   # (c)
                    elif k.group(1) == "enum" and "(" in body:
                        out.append(f"an unrecognised enum (line {line(i)})")
                    continuing = True
                elif re.search(r"=\s*$", head) and not re.search(r"\boperator\b", head) and \
                        _declaration_shape(head[:head.rindex("=")], function=False):
                    continuing = True                     # the initializer of a data definition
                else:
                    out.append(f"a function body (line {line(i)})")                     # (a)
                i = start = close
                continue
            i += 1
        if not continuing:
            statement(rest[start:end], start)

    scope(0, len(rest))
    return out


def header_helpers(text: str, at: Path) -> list[str]:
    """Why the function in `text` (the file `at`) may run code of a project header it includes (2026-12-14, #1171:
    the small-body exception's second half). Every header it reaches through quoted includes, directly or not
    (include/<name>, or <name> beside the including file), is read: a function body (file_bodies()) or a `#define`
    in one withholds the exception, as either would in the file itself (own_file_helpers() (a), (b) and (c)). A
    quoted include that names no file found is reported too (fail-closed). System headers (<...>) are the library's
    and are not read. Empty only when no such code is found."""
    out: list[str] = []
    seen: set[Path] = set()
    todo = [(at, inc) for inc in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', text, re.M)]
    while todo and len(out) < 3:
        here, inc = todo.pop(0)
        h = next((p for p in (ROOT / "include" / inc, here.parent / inc) if p.is_file()), None)
        if h is None:
            out.append(f"an include of {inc}, which was not found")
            continue
        h = h.resolve()
        if h in seen:
            continue
        seen.add(h)
        body = h.read_text(encoding="utf-8", errors="replace")
        root = ROOT.resolve()
        name = h.relative_to(root).as_posix() if h.is_relative_to(root) else h.name
        clean = _SKIP.sub(lambda m: " " * len(m.group()), body)
        bodies = file_bodies(body)
        if bodies:
            out.append(f"{bodies[0][0]}, defined in {name} (line {body.count(chr(10), 0, bodies[0][1][0]) + 1})")
        elif (d := re.search(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\b(?![ \t]*$)", clean, re.M)):   # (an empty one,
            # an include guard, holds no code)
            out.append(f"the macro {d.group(1)}, defined in {name}")
        todo += [(h, i) for i in re.findall(r'^[ \t]*#[ \t]*include[ \t]*"([^"\n]+)"', body, re.M)]
    return out


def alias_target(text: str, a: int) -> str | None:
    """The unqualified name of the function fn_<a> is an alias of (`void fn_<a>() __attribute__((alias("<mangled
    name>")))`, as a source names a library template's instance it instantiates), or None. Only the mangled
    names such sources use: a plain or a nested name (`_Z3foo`, `_ZNSt3__17__sort3I...`)."""
    m = re.search(rf"\bfn_{a:x}\s*\([^)]*\)\s*__attribute__\s*\(\(\s*alias\s*\(\s*\"(_Z[^\"]+)\"", text)
    if not m:
        return None
    s, i, names = m.group(1), 2, []
    nested = s[i:i + 1] == "N"
    i += nested
    while i < len(s):
        if s.startswith("St", i):
            i += 2
            continue
        d = re.match(r"\d+", s[i:])
        if not d:
            break
        n = int(d.group())
        names.append(s[i + len(d.group()):i + len(d.group()) + n])
        i += len(d.group()) + n
        if not nested:
            break
    return names[-1] if names else None


def libcxx_dir() -> Path:
    """The libc++ headers the project compiles with (a template's body that a source instantiates may be there)."""
    import buildcfg
    return Path(buildcfg.libcxx_include())


def mutated_body(text: str, src: Path, a: int, name: str | None) -> tuple[Path | None, str, tuple[int, int] | None]:
    """(file, its text, the body's span) of the definition survivor() mutates: in the source `text` itself, else
    in the first include/ header it includes (directly or not; with_headers' order) that defines it, as a class
    template's member is, else in a libc++ header that it or those headers include by name (<algorithm>). A
    function the source defines as an alias of a template's instance (alias_target()) is looked for by the
    template's name. (None, "", None) when none does."""
    names = [name, alias_target(text, a)]
    for n in names:
        span = body_span(text, a, n)
        if span is not None:
            return src, text, span
    seen: set[Path] = set()
    system: list[str] = re.findall(r"^#include <([^>]+)>", text, re.M)
    todo = re.findall(r'^#include "([^"]+)"', text, re.M)
    while todo:
        h = ROOT / "include" / todo.pop(0)
        if h in seen or not h.is_file():
            continue
        seen.add(h)
        body = h.read_text(encoding="utf-8", errors="replace")
        for n in names:
            span = body_span(body, a, n)
            if span is not None:
                return h, body, span
        todo += re.findall(r'^#include "([^"]+)"', body, re.M)
        system += re.findall(r"^#include <([^>]+)>", body, re.M)
    if names[1] is None:   # (a library header defines no fn_<addr>: only an alias's target is looked for there)
        return None, "", None
    for inc in dict.fromkeys(system):
        h = libcxx_dir() / inc
        if not h.is_file():
            continue
        body = h.read_text(encoding="utf-8", errors="replace")
        span = body_span(body, a, names[1])
        if span is not None:
            return h, body, span
    return None, "", None


def where_label(at: Path) -> str:
    """How a gate's detail names the file mutated: repository-relative, or <libc++>/<header>."""
    if at.is_relative_to(ROOT):
        return at.relative_to(ROOT).as_posix()
    if at.is_relative_to(libcxx_dir()):
        return "<libc++>/" + at.relative_to(libcxx_dir()).as_posix()
    return at.name


def compile_run(cmd: list[str], **kw) -> tuple[subprocess.CompletedProcess | None, str | None]:
    """Every compile this tool makes (its sources, its mutants, the other optimisation levels, the IR), under
    tools/dread/limited.py's limits for a person's text (COMPILE_TIMEOUT, COMPILE_MEMORY; #1174, T6): (the result,
    None), or (None, the reason) when a limit stopped it. Under both limits the result is subprocess.run's
    (capture_output=True), so a compile that finishes in time and in memory is judged exactly as before; one that
    a limit stops is a text that does not build, which only takes evidence away: a source that does not build is
    not judged, a program same_program() cannot build is no sameness, and a mutant a limit stops closes the mutation
    gate (compile_mutant(), MutantStopped): it is not a mutant that does not build, as how loaded the machine is
    must not decide whether a mutant that might survive is skipped. The limits are the defaults, not options: they
    are part of what a verdict was made under."""
    from dread import limited
    return limited.run_or_reason(cmd, limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY, **kw)


class MutantStopped(Exception):
    """A mutant's compile a limit stopped (compile_mutant()); args[0] is the reason (tools/dread/limited.py's)."""


def compile_mutant(src: Path, at: Path, mtext: str, mobj: Path, n: int, a: int) -> tuple[Path, list[str]] | None:
    """Write mutant `n` of the file `at` (the source `src` itself, or a header it includes) and compile it into
    `mobj`: (the source compiled, the extra flags) on success, None when it does not compile. A header's mutant
    is written under include-relative path in a directory of its own put first on the quote-include path; a
    libc++ header's, on the -I path (searched before the -isystem one that holds libc++). A compile a limit stops
    raises MutantStopped: it did not show that the mutant does not build."""
    import buildcfg
    work = WORK / "mutants"
    if at == src:
        msrc, extra = work / f"{a:x}_{n}{src.suffix}", ["-iquote", str(src.parent)]
        msrc.write_text(mtext, encoding="utf-8")
    else:
        inc = work / f"{a:x}_{n}_inc"
        system = not at.is_relative_to(ROOT / "include")
        mh = inc / at.relative_to(libcxx_dir() if system else ROOT / "include")
        mh.parent.mkdir(parents=True, exist_ok=True)
        mh.write_text(mtext, encoding="utf-8")
        msrc, extra = src, ["-I" if system else "-iquote", str(inc), "-iquote", str(src.parent)]
    r, why = compile_run(buildcfg.cxx_command(msrc, mobj, extra), text=True)
    if why:
        raise MutantStopped(why)
    from dread import limited
    if r.returncode != 0 and limited.COMPILE_MEMORY and limited.posix_limit_applies() and limited.died_abnormally(r):
        # (Linux) under RLIMIT_AS a compiler that dies by a signal or reports a crash or a failed allocation need not
        # print the out-of-memory line run() looks for: it is a stopped compile all the same, never no_build
        raise MutantStopped(f"ended abnormally under the memory limit ({limited.COMPILE_MEMORY:g} MiB; "
                            f"exit {r.returncode})")
    return (msrc, extra) if r.returncode == 0 else None


MUTANT_BATCH = 8   # mutants built (to other code) before their new instruction words get P-code in one go


def ensure_pcode(ctx: Context, oracle, a: int, objects: list[Path]) -> None:
    """Give the oracle P-code for every instruction word of these mutant objects that it lacks (Ghidra, through
    port_lift.pcode_db() and its cache). The P-code is made at the start for the original and the function only
    (words_of()); a mutant has words of its own (another constant, another condition), and without this each run
    of one stops at the first ("no P-code for <word>") and the mutant is unjudged (2026-12-03, V6 round 2)."""
    if oracle is None or not objects:
        return
    import pcode_emu
    import port_lift
    words = {w for w in words_of(ctx, [(a, obj) for obj in objects]) - oracle.db["ops"].keys()
             if not pcode_emu.native(w)}
    if words:
        new = port_lift.pcode_db(words, ROOT / "build" / "port" / "pcode_cache.pickle")
        oracle.db["ops"].update(new["ops"])


@contextlib.contextmanager
def gate_judging(oracle):
    """While the block runs, port_lift.Oracle.check ends a judgment at its first bound-only input (bound_stops), as
    it did before #1170: the mutation gate counts such a mutant unjudged, whatever later inputs would show, so the
    gate is exactly as strict as before (a mutant rejected there instead could lift a refusal for too few rejected
    mutants, or stop the gate before a later survivor; easing the gate is the owner's decision). The function's own
    judgment, and a proof's cross-check, compare every input. A test's gate may have no oracle."""
    if oracle is None:
        yield
        return
    saved = getattr(oracle, "bound_stops", False)
    oracle.bound_stops = True
    try:
        yield
    finally:
        oracle.bound_stops = saved


def survivor(ctx: Context, oracle, src: Path, a: int, symbol: str, code: bytes, text: str,
             budget: float = 60.0, own: str | None = None, obj: Path | None = None) -> Gate:
    """The mutation gate for a function that behaves (the module's docstring; 2026-12-02, fail closed). Mutants
    of its body (mutants(), in their fixed order) are built one by one; one that does not build, or builds to the
    function's own code `own` (code_identity(): code and relocations; its bytes alone when `own` is None), is no evidence and
    is skipped. Each other is judged with the function's own `budget`, until MUTANTS have been judged (rejected,
    or passed) or MUTANT_TRIES tried: a `fail` rejects it; a pass that a targeted search (kill()) tells apart
    rejects it too; a pass the compiler shows to be the function itself (same_program()) is set aside; any other
    pass is the survivor and ends the gate; an `inconclusive` is unjudged and counts for nothing; a mutant whose
    compile a limit stops (MutantStopped) ends the gate, which then refuses (Gate.stopped). Gate.refusal()
    says whether a `behaves` stands. An input that tells a mutant apart joins EXTRA[a]: the function and every
    later mutant are judged on it too, so the caller judges the function again when EXTRA[a] grew.

    Then, when the body's mutants let the verdict stand (2026-12-14, R2-17 steps 1-2), the helper phase: mutants of
    the other functions of the body's file that it names or runs in place (helper_spans(), helper_mutants()), the
    same way, except that a mutant is no evidence only when it builds to the same code for the function AND for
    every helper of its object it runs in place (in_place_identity(); `obj`, the function's own object, gives the
    helpers it runs), and that the phase stops at HELPER_TRIES judged. A surviving helper mutant, or one whose
    compile a limit stops, refuses; a rejected one counts apart (helper_rejected), never toward MIN_REJECTED, so
    the phase can only take a `behaves` away."""
    import asmdiff
    gate = Gate()
    at, base, span = mutated_body(text, src, a, ctx.name_of(a))
    if at is None:
        return gate
    gate.where = where_label(at)
    gate.own_helpers = own_file_helpers(base, span)
    gate.header_helpers = header_helpers(base, at)
    (WORK / "mutants").mkdir(parents=True, exist_ok=True)

    def phase(texts: list[str], first: int, same, helper: bool) -> tuple[int, list]:
        """Judge mutants texts[...] (numbered from `first` in their file names) as the gate does; `same(mine,
        mobj)` says a built mutant is the function's own code. Returns (the next text not built, the queue left)."""
        pre = "helper_" if helper else ""

        def bump(field: str, by: int = 1) -> None:
            setattr(gate, pre + field, getattr(gate, pre + field) + by)

        def built_ones(start: int):
            """Mutants start.. built until MUTANT_BATCH of them are other code; their instruction words are then
            given P-code (ensure_pcode()) before any is judged."""
            out, n = [], start
            while n < len(texts) and len(out) < MUTANT_BATCH:
                mobj = WORK / "mutants" / f"{a:x}_{first + n}.o"
                try:
                    built = compile_mutant(src, at, texts[n], mobj, first + n, a)
                except MutantStopped as e:   # not a mutant that does not build: the gate stops and refuses
                    gate.stopped = f"{'helper ' if helper else ''}mutant {n}: {e.args[0]}"
                    return [], n
                mine = [f for f in asmdiff.read_object(mobj) if f.symbol == symbol] if built else []
                if not mine:
                    bump("no_build")
                elif same(mine, mobj):
                    bump("same_code")
                else:
                    out.append((n, texts[n], mobj, built, mine))
                n += 1
            ensure_pcode(ctx, oracle, a, [mobj for _, _, mobj, _, _ in out])
            return out, n

        def done() -> bool:
            if gate.survivor or gate.stopped:
                return True
            if helper:
                return gate.helper_tried >= HELPER_TRIES
            return gate.rejected >= MUTANTS or gate.tried >= MUTANT_TRIES
        queue, nxt = [], 0
        while not done():
            if not queue:
                if nxt >= len(texts):
                    break
                queue, nxt = built_ones(nxt)
                if not queue:
                    continue
            n, mtext, mobj, built, mine = queue.pop(0)
            bump("tried")
            msrc, extra = built
            SOURCES[mobj] = SOURCES.get(src, str(src))
            whole = with_headers(text)
            v, why = judge(ctx, oracle, mobj, a, whole.replace(base, mtext, 1) if at != src else with_headers(mtext),
                           budget)
            if v == "fail":
                bump("rejected")
                continue
            if v != "pass":
                bump("unjudged")
                why = re.sub(r"\d+", "N", re.sub(r"(?:[A-Za-z]:)?[\\/][^\s;|]*[\\/][^\s;|]*", "<path>", why or v))
                if not helper and why not in gate.why_unjudged and len(gate.why_unjudged) < 3:
                    gate.why_unjudged.append(why)
                continue
            diff = next((f"{y.strip()}" for x, y in zip(base.splitlines(), mtext.splitlines()) if x != y), "")
            runs, ret = LAST.get(a, ([], None))
            values = kill_values(ctx.orig.function(a), code, mine[0].code)
            found = kill(ctx, oracle, a, mobj, ret, runs, values, KILL_BUDGET) if KILL else None
            if found is not None:
                EXTRA.setdefault(a, []).append(found)
                bump("rejected")
                if helper:   # (counted apart, so that a standing verdict's detail counts the body's inputs only)
                    HELPER_FOUND[a] = HELPER_FOUND.get(a, 0) + 1
                else:
                    gate.told_apart += 1
                continue
            how = same_program(src, msrc, symbol, extra) if TCE else None
            if how:
                # the compiler makes one program of both texts: the mutant is the function, not a breakage of it
                if not helper:   # (a helper's is counted in the gate only: the detail names the body's)
                    EQUIVALENT.setdefault(a, []).append(f"mutant {n} ({short(diff, 40)}): {how}")
                bump("equivalent")
                continue
            gate.survivor = f"{'helper ' if helper else ''}mutant {n} passes too ({short(diff, 60)}), also after a " \
                            "targeted search"
        return nxt, queue

    texts = mutants(base, span)
    gate.made = len(texts)

    def body_same(mine, mobj) -> bool:
        return (code_identity(mine[0].code, mine[0].relocs) == own) if own else mine[0].code == code
    with gate_judging(oracle):
        nxt, queue = phase(texts, 0, body_same, helper=False)
        gate.exhausted = nxt >= len(texts) and not queue and not gate.stopped
        if gate.refusal() is None:
            places = in_place_names(ctx, obj, a) if obj is not None else set()
            spans = helper_spans(base, span, places)
            gate.helpers = [n for n, _ in spans]
            htexts = helper_mutants(base, spans, HELPER_MUTANTS)
            gate.helper_made = len(htexts)
            if htexts:
                ours = in_place_identity(ctx, obj, a) if obj is not None else ()

                def helper_same(mine, mobj) -> bool:
                    return body_same(mine, mobj) and (obj is None or in_place_identity(ctx, mobj, a) == ours)
                phase(htexts, len(texts), helper_same, helper=True)
    return gate


def in_place_names(ctx: Context, obj: Path, a: int) -> set[str]:
    """The (demangled) names of the object's own functions that the function at `a` runs in place (helper_ranges()),
    or an empty set when the object cannot be laid out."""
    try:
        lo, _ = load(ctx, obj, a)
    except Exception:   # (laid out for judging already; a failure here only leaves the phase fewer helpers to find)
        return set()
    if a not in lo.functions:
        return set()
    return set(helper_ranges(lo, *lo.functions[a]))


def in_place_identity(ctx: Context, obj: Path, a: int) -> tuple:
    """What the function at `a` runs in place, as code: ((demangled name, code_identity()), ...) of every helper of
    `obj` it runs (helper_ranges()), sorted. A helper mutant whose function code is the function's own is no
    evidence only when this is the function object's too: a helper that the function calls and runs in place may
    change while the function's own bytes do not. An object that cannot be laid out gives a value no other does
    (never the same)."""
    import asmdiff
    try:
        names = in_place_names(ctx, obj, a)
        demangled = object_names(ctx, obj, a)[0]
        funcs = asmdiff.read_object(obj)
    except Exception:
        return (("unreadable", str(obj)),)
    return tuple(sorted((demangled.get(f.symbol, f.symbol), code_identity(f.code, f.relocs)) for f in funcs
                        if demangled.get(f.symbol, f.symbol) in names))


# --- mutants the compiler shows to be the function itself (2026-11-19) --------------------------------
# A mutant that no input tells apart is either a sign of weak inputs or an equivalent mutant: a change that
# does not change what the function does (a bound the loop can never reach, a constant masked away). Only
# the first says anything about the test. Trivial compiler equivalence (Papadakis et al., ICSE 2015) is the
# sound part of telling them apart: the compiler only makes transformations that keep a program's meaning, so
# when some configuration of it turns the function's text and the mutant's into the same code, the two texts
# mean the same and the mutant is no breakage. Identical code under the project's own flags is already
# skipped; same_program() tries the other optimisation levels and the optimised LLVM IR. It never decides
# that two texts differ, only that they are the same, so a mutant it misses still counts against the draft.

TCE = True               # (a test, or a comparison with the mutation check alone, turns it off)
TCE_LEVELS = ("-O2", "-O1", "-Os", "-Oz")
EQUIVALENT: dict[int, list] = {}   # address -> descriptions of the mutants same_program() set aside


def ir_function(ll: str, symbol: str) -> str | None:
    """The body of `define ... @symbol(...)` in an LLVM IR listing with what does not bear on meaning taken
    out: metadata attachments (`!dbg !12`, `!tbaa !3`), attribute group references (`#4`) and comments.
    None when the listing has no such definition."""
    m = re.search(rf"^define [^\n]*@{re.escape(symbol)}\(.*?^\}}", ll, re.M | re.S)
    if not m:
        return None
    body = re.sub(r", ![\w.]+ !\d+|![\w.]+ !\d+|#\d+|;[^\n]*", "", m.group(0))
    return "\n".join(line.rstrip() for line in body.splitlines() if line.strip())


def ir_program(ll: str) -> str | None:
    """A whole LLVM IR module the way ir_function() takes one function: every definition and global, so a
    change in a callee left out of line (a comparator instantiated beside the function) still counts. The
    module's name, source file name, target lines, metadata nodes and attribute groups are left out. None when
    the module defines no function."""
    if not re.search(r"^define ", ll, re.M):
        return None
    keep = [line for line in ll.splitlines() if not re.match(r"\s*(;|source_filename|target |!|attributes #)", line)]
    body = re.sub(r", ![\w.]+ !\d+|![\w.]+ !\d+|#\d+|;[^\n]*", "", "\n".join(keep))
    return "\n".join(line.rstrip() for line in body.splitlines() if line.strip())


def object_program(path: Path) -> bytes:
    """Everything an object file puts in the program: each allocated section's bytes (literal pools and tables
    included) and each of their relocations by symbol name. Every function the source defines counts, not
    only the one under test, since a callee left out of line holds part of its behaviour."""
    from elftools.elf.constants import SH_FLAGS
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    h = hashlib.sha256()
    with open(path, "rb") as fh:
        elf = ELFFile(fh)
        secs = list(elf.iter_sections())
        for s in secs:
            if s["sh_flags"] & SH_FLAGS.SHF_ALLOC:
                h.update(f"{s.name}|{s['sh_type']}|{s['sh_size']}\n".encode())
                if s["sh_type"] != "SHT_NOBITS":
                    h.update(s.data())
        for s in secs:
            if not isinstance(s, RelocationSection):
                continue
            target = elf.get_section(s["sh_info"])
            if not target["sh_flags"] & SH_FLAGS.SHF_ALLOC:
                continue
            syms = elf.get_section(s["sh_link"])
            for r in s.iter_relocations():
                sym = syms.get_symbol(r["r_info_sym"])
                name = sym.name
                if not name and isinstance(sym["st_shndx"], int):   # a section symbol
                    name = elf.get_section(sym["st_shndx"]).name
                addend = r["r_addend"] if r.is_RELA() else 0
                h.update(f"{target.name}|{r['r_offset']}|{r['r_info_type']}|{name}|{addend}\n".encode())
    return h.digest()


def same_program(src: Path, msrc: Path, symbol: str, minc: list[str] | None = None) -> str | None:
    """How the compiler shows the mutant in `msrc` to be the function of `src` itself (the same object, every
    function and constant in it, under another optimisation level, or the same optimised IR module), or None.
    The whole program and not `symbol` alone: below -O2 a callee such as an std::pop_heap comparator stays out
    of line, and a mutant in it leaves `symbol`'s own code as it was. `minc`: the mutant's include flags (a
    header's mutant is `src` itself compiled with its directory first, compile_mutant())."""
    import asmdiff
    import buildcfg
    work = WORK / "mutants"
    inc = ["-iquote", str(src.parent)]
    minc = inc if minc is None else minc

    def code(path: Path, flags: list[str], extra: list[str], tag: str) -> bytes | None:
        out = work / f"{path.stem}_{tag}_tce{'_'.join(x.strip('-') for x in extra)}.o"
        r, _ = compile_run(buildcfg.cxx_command(path, out, flags + extra))
        if r is None or r.returncode != 0:
            return None
        if not any(f.symbol == symbol for f in asmdiff.read_object(out)):
            return None
        return object_program(out)
    for level in TCE_LEVELS:
        a, b = code(src, inc, [level], "f"), code(msrc, minc, [level], "m")
        if a is not None and a == b:
            return f"the same code at {level}"

    def ir(path: Path, flags: list[str], tag: str) -> str | None:
        out = work / f"{path.stem}_{tag}_tce.ll"
        cmd = [x for x in buildcfg.cxx_command(path, out, flags + ["-S", "-emit-llvm"]) if x != "-c"]
        r, _ = compile_run(cmd)
        if r is None or r.returncode != 0 or not out.is_file():
            return None
        ll = out.read_text(encoding="utf-8", errors="replace")
        return ir_program(ll) if ir_function(ll, symbol) is not None else None
    a, b = ir(src, inc, "f"), ir(msrc, minc, "m")
    if a is not None and a == b:
        return "the same optimised IR"
    return None


# --- telling a surviving mutant apart (2026-11-19) ----------------------------------------------------
# PR #589's mutation check made 141 would-be `behaves` verdicts inconclusive: a mutant passed too. The
# systematic inputs keep a run only when it reaches new code of the original, so the boundary input that
# separates `<` from `<=` (or 3 from 4) is run and thrown away: both sides of the branch were already
# reached with other values. kill() runs the mutant itself on targeted inputs and keeps the first that
# tells it apart from the original. That input is then part of the function's test (EXTRA), so a draft
# is judged on exactly the inputs that showed the test can see such a change.

KILL = True              # (a test, or a comparison with the mutation check alone, turns it off)
KILL_BUDGET = 120.0      # seconds of targeted search per mutant that passed
KILL_READ = 256          # of the words a run read, the first that the search sets (an array's last element is late)
KILL_FOCUS_RUNS = 16     # runs whose mutant run is compared word by word (parting_words)
KILL_FOCUS_WORDS = 16    # of the words where the two runs part, the first
KILL_EXTRA = (3, 4, 5, 7, 8, 15, 16, 31, 32, 63, 64, 0xFF, 0x100, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF,
              0xFFFFFFFFFFFFFFFF)
EXTRA: dict[int, list] = {}   # address -> [(seed, overrides)]: inputs that told one of its mutants apart
HELPER_FOUND: dict[int, int] = {}   # address -> how many of EXTRA's inputs told a helper mutant apart (survivor())
LAST: dict[int, tuple] = {}   # address -> (the original's runs, the result kind) of its last judge()


def immediates(code: bytes) -> list[int]:
    """Every non-negative immediate of every instruction, in order (repeats kept)."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    return [op.imm for x in cs.disasm(code, 0) for op in x.operands
            if op.type == capstone.arm64_const.ARM64_OP_IMM and 0 <= op.imm < 1 << 64]


def kill_values(orig: bytes, ours: bytes, mutant: bytes) -> list[int]:
    """The values worth trying to tell a mutant from the original, the likeliest first: the immediates the
    mutant has and ours has not, or ours has and the mutant has not (the changed constant, the bound that
    moved by one), then the compare constants of the original and of the mutant, each with its neighbours
    two either way, then small numbers, powers of two and their neighbours, and the sign and width
    boundaries (KILL_EXTRA)."""
    import port_lift
    mine, theirs = collections.Counter(immediates(mutant)), collections.Counter(immediates(ours))
    changed = list(dict.fromkeys([*(mine - theirs).elements(), *(theirs - mine).elements()]))
    compared = list(dict.fromkeys([*port_lift.compare_constants(orig), *port_lift.compare_constants(mutant)]))
    out: list[int] = []
    for v in [*changed, *compared]:
        out += [v, v + 1, v - 1, v + 2, v - 2]
    out += [*SYSTEMATIC, *KILL_EXTRA]
    mask = (1 << 64) - 1
    return list(dict.fromkeys(x & mask if x >= 0 else (1 << 32) + x for x in out))


def mutable_words(oracle):
    """Whether a word may be set by an input: as port_lift.Oracle.originals, not a guard, a relocated slot
    or read-only data."""
    import pcode_emu
    guard_words = {g & ~7 for g in oracle.preset_orig}
    img = oracle.orig.img

    def mutable(w: int) -> bool:
        off = w - pcode_emu.BASE
        return w not in guard_words and img.relocs.get(off) is None and not img.in_text(off) \
            and not img.rodata[0] <= off < img.rodata[1]
    return mutable


def kill_candidates(oracle, a: int, runs: list, values: list[int], focus: dict | None = None):
    """(seed, overrides) inputs to tell a mutant apart on, the likeliest first and none twice. First, for each
    run of the original, the words `focus` names for it (where the mutant's run and the original's read
    different words: the element past a loop's last iteration, or the last one a shortened loop no longer
    reads), each set to every value and to what the run's other words held. Then each value for each
    argument, memory word read (up to KILL_READ of them, not the first SYS_READ only: an array's last
    element is read late) and call result of every run (the value outermost: the changed constant on every
    input before anything else), then each run's register compares made equal over every word it read
    (equal_variants: the searched-for value placed in the last element), then every pair of the first
    arguments and words set to one value: a bound and a count that meet."""
    import pcode_emu
    import port_lift
    regs, extra = input_registers(oracle.af.facts(a))
    mutable = mutable_words(oracle)
    size = oracle.orig.sizes[a]
    bases = [r for r in runs if not isinstance(r[2], str)]
    floats = [pcode_emu.f_to(v, 4) for v in (*SYS_FLOATS, 2.0, 0.5, -0.5)]
    seen: set = set()

    def fresh(seed, o):
        k = (seed, tuple(sorted(o.items(), key=repr)))
        if k in seen:
            return False
        seen.add(k)
        return True

    def keys(base):
        return [("r", k) for k in regs] \
            + [("m", w) for w in base.read_words[:KILL_READ] if mutable(w)] \
            + [("c", n) for n in range(1, min(base.calls, SYS_CALLS) + 1)] \
            + [("r", k) for k in extra]

    def value(base, key, v):
        return port_lift.placed(base, key[1], v) if key[0] == "m" else v
    held = {id(b[2]): [v for v in dict.fromkeys(port_lift.held(b[2], w) for w in b[2].read_words[:KILL_READ]) if v > 2]
            for b in bases}
    for seed, ovr, base in bases:
        for w in (focus or {}).get(id(base), ()):
            if not mutable(w) or ("m", w) in ovr:
                continue
            for v in [*values, *held[id(base)]]:
                o = {**ovr, ("m", w): port_lift.placed(base, w, v)}
                if fresh(seed, o):
                    yield seed, o
    for v in values:
        for seed, ovr, base in bases:
            for key in keys(base):
                if key in ovr or (key[0] == "r" and key[1] >= 100):
                    continue
                o = {**ovr, key: value(base, key, v)}
                if fresh(seed, o):
                    yield seed, o
    for seed, ovr, base in bases:
        for key in keys(base):
            if key in ovr:
                continue
            pool = floats if key[0] == "r" and key[1] >= 100 else held[id(base)] if key[0] == "m" else []
            for v in pool:
                o = {**ovr, key: value(base, key, v)}
                if fresh(seed, o):
                    yield seed, o
    for seed, ovr, base in bases:
        words = [w for w in base.read_words[:KILL_READ] if mutable(w) and ("m", w) not in ovr]
        for w, v in equal_variants(getattr(base, "compares", ()), words, lambda w, base=base: port_lift.held(base, w),
                                   lambda pc: a <= pc < a + size, limit=1 << 16):
            o = {**ovr, ("m", w): port_lift.placed(base, w, v)}
            if fresh(seed, o):
                yield seed, o
    for v in values[:12]:
        for seed, ovr, base in bases:
            ks = [k for k in keys(base) if k not in ovr and not (k[0] == "r" and k[1] >= 100)][:8]
            for i, k1 in enumerate(ks):
                for k2 in ks[i + 1:]:
                    o = {**ovr, k1: value(base, k1, v), k2: value(base, k2, v)}
                    if fresh(seed, o):
                        yield seed, o


def parting_words(original: list[int], mutant: list[int]) -> list[int]:
    """The words one of two runs on the same input read and the other did not, in the order they were read:
    where a changed loop bound or test makes the mutant go one element further or stop one short. These are
    the words whose contents can make the change show."""
    a, b = set(original), set(mutant)
    return list(dict.fromkeys([*(w for w in mutant if w not in a), *(w for w in original if w not in b)]))


def mutant_words(oracle, a: int, lo, seed: int, ovr: dict, mo) -> list[int]:
    """The words the mutant laid out in `lo` reads on the input the original's run `mo` ran on, in order; []
    when that run is inconclusive. Run as port_lift.Oracle.check runs a lift, with the reads recorded."""
    import pcode_emu
    start, _ = lo.functions[a]
    text = lo.text
    preset = {**oracle.preset_orig, **{g: 1 for g in lo.guards}}
    ml = oracle.machine(seed, lambda x: text[0] <= x < text[1], lambda x: pcode_emu._word(lo, x), lo, preset,
                        oracle.dicts.get(a, ()), ovr, True, addr=a, guide=mo.call_log)
    ml.noret_at = mo.noret_call
    if mo.small_outs:
        ml.small_outs = mo.small_outs
    try:
        ml.run(start)
    except Exception:  # pcode_emu.Inconclusive, or a state the emulator does not model: no words to go on
        pass
    return list(getattr(ml, "read_words", []))


def kill(ctx: Context, oracle, a: int, mobj: Path, ret, runs: list, values: list[int], budget: float):
    """The first input of kill_candidates() on which the mutant in `mobj` and the original differ (a run
    that fails: other writes, calls or result, or a fault only one of them has), as (seed, overrides);
    None when none did within `budget` seconds. Each candidate runs the original and the mutant once."""
    import pcode_emu
    import port_lift
    with strict(RESULT_SIZES.get(a), a):
        lo, _ = load(ctx, mobj, a)
        if a not in lo.functions:
            return None
        end = port_lift._clock() + budget
        saved = oracle.orig_runs.pop(a, None)
        focus = {}
        for seed, ovr, mo in [r for r in runs if not isinstance(r[2], str)][:KILL_FOCUS_RUNS]:
            if port_lift._clock() > end:
                break
            focus[id(mo)] = parting_words(mo.read_words, mutant_words(oracle, a, lo, seed, ovr, mo))[:KILL_FOCUS_WORDS]
        try:
            for seed, ovr in kill_candidates(oracle, a, runs, values, focus):
                if port_lift._clock() > end:
                    return None
                oracle.deadline, oracle.over = end, None
                try:
                    mo = oracle.run_original(a, seed, ovr)
                except pcode_emu.Inconclusive:
                    continue
                if getattr(mo, "cut", None):
                    continue
                oracle.orig_runs[a] = [(seed, ovr, mo)]
                try:
                    v, _, _, _ = oracle.check(a, lo, ret)
                except Exception:  # the emulator on a state it does not model: this input decides nothing
                    continue
                if v == "fail":
                    return seed, ovr
            return None
        finally:
            oracle.orig_runs.pop(a, None)
            if saved is not None:
                oracle.orig_runs[a] = saved


def conditional_branches(code: bytes, address: int) -> list[int]:
    """The addresses of b.cond, cbz/cbnz and tbz/tbnz in a function."""
    out = []
    for i in range(0, len(code) - 3, 4):
        w = int.from_bytes(code[i:i + 4], "little")
        if (w & 0xFF000010) == 0x54000000 or (w & 0x7C000000) == 0x34000000:
            out.append(address + i)
    return out


def one_way(branches: list[int], outcomes: set) -> list[int]:
    """The conditional branches that were not seen both taken and not taken."""
    return [b for b in branches if (b, True) not in outcomes or (b, False) not in outcomes]


def read_table(path: Path = TABLE) -> dict[int, dict]:
    if not path.is_file():
        return {}
    with path.open(newline="", encoding="utf-8") as fh:
        return {int(r["address"], 16): r for r in csv.DictReader(fh)}


TABLE_WAIT = 600.0  # seconds a writer waits for another one to finish with the table


def table_lock(path: Path = TABLE, wait: float | None = -1.0, **kw):
    """`with table_lock(path):` around reading, changing and rewriting the table (--write, --write-from, --prune
    --write, --restamp --write), so that two writers in one checkout do not lose each other's rows: the second waits,
    saying who holds it, and fails with runlock.Busy after `wait` seconds. The lock is `<table>.lock` beside it
    (tools/dread/runlock.py, the lock check.py holds over its cache, under another name)."""
    from dread import runlock
    wait = TABLE_WAIT if wait is not None and wait < 0 else wait   # (-1: the default, read when called)
    return runlock.RunLock(path.parent, "equiv_test.py (writing " + path.name + ")", wait=wait, worktree=ROOT,
                           name=path.name + ".lock", export=False, **kw)


def demoted(row: dict) -> dict:
    """A claim row (`proved`, `tested` or `behaves`) whose function's code changed since it was judged, as
    tools/check.py --update rewrites it (owner, 2026-12-15, the friction audit's package 13: a plain warning would
    leave it counted, since tools/progress.py counts a row by its verdict and rules, not its digest): verdict STALE,
    which nothing counts; digest and rules as they were; the evidence columns empty; the detail saying only what it
    was, so a note that it rested on unflippable rows goes with the old detail."""
    was = row["verdict"] + (f" ({row['proof']})" if row.get("proof") else "")
    return {**row, "verdict": STALE, "proof": "", "crosscheck": "",
            "detail": short(f"was {was}; its code changed since it was judged: judge it again")}


def demote(rows: dict[int, dict], path: Path = TABLE) -> list[int]:
    """Make STALE (demoted()) each of `rows` (address -> the row as it was read when it was found stale) that the
    table still holds unchanged, under table_lock(): a row judged again in the meantime is left as it now is. Returns
    the addresses rewritten."""
    with table_lock(path):
        table = read_table(path)
        done = [a for a in sorted(rows) if table.get(a) == rows[a]]
        for a in done:
            table[a] = demoted(table[a])
        if done:
            write_table(table, path)
    return done


def write_table(rows: dict[int, dict], path: Path = TABLE) -> None:
    with path.open("w", newline="", encoding="utf-8") as fh:
        w = csv.DictWriter(fh, FIELDS, lineterminator="\n")
        w.writeheader()
        for a in sorted(rows):
            w.writerow({k: rows[a].get(k, "") for k in FIELDS})


def current(row: dict | None, code_digest: str | tuple[str, ...], verdict: str = PROVED) -> bool:
    """A table row counts when it is a proof (or, with verdict=TESTED or BEHAVES, a tested or functional pass),
    under today's rules, of exactly this code. `code_digest` is digest(), or digests() (a tuple of the digests
    accepted: today's format only, so a row of an older format is not current until --restamp rewrites it)."""
    known = {code_digest} if isinstance(code_digest, str) else set(code_digest)
    return bool(row) and row["verdict"] == verdict and row["digest"] in known and rules_current(row)


def prunable(table: dict[int, dict], statuses: dict[str, str | None]) -> list[tuple[int, str]]:
    """[(address, why)]: the rows of `table` whose function is no longer a non-matching function of src/, judged
    from `statuses` (address spelled `0x...` -> its status; a missing address or None is a function no source
    defines). Status O (a byte match: the row claims nothing) or none or U (no source defines it) takes a row out;
    every other status keeps it, whatever its verdict: whether such a row is still right is for --rejudge to say.
    L in particular keeps it: data/functions/ holds L for a library function whether or not a source defines it
    (check.py --update never changes an L), so it says nothing of src/."""
    out = []
    for a in sorted(table):
        status = statuses.get(f"{a:#x}")
        if status == "O":
            out.append((a, "the function is a byte match now (status O)"))
        elif status in (None, "U"):
            out.append((a, "no function of src/ is defined at it"))
    return out


def prune(version: str, write: bool, path: Path = TABLE) -> int:
    """--prune: take out the rows of functions that are no longer non-matching functions of src/ (see
    prunable()), reading their status from data/functions/ (tools/check.py --update keeps it); nothing is judged.
    Dry unless `write`."""
    import check
    rows, _ = check.load_csv()
    with table_lock(path) if write else contextlib.nullcontext():
        table = read_table(path)
        total = len(table)
        gone = prunable(table, {a: r["status"] for a, r in rows.items()})
        for a, why in gone:
            print(f"row {'taken out' if write else 'would go'}: {a:#x} (was {table[a]['verdict']} under rules "
                  f"{table[a]['rules']}): {why}")
        if write and gone:
            for a, _ in gone:
                del table[a]
            write_table(table, path)
    print(f"equiv_test --prune: {len(gone)} of {total} rows "
          f"{'taken out' if write else 'would be taken out (--write applies it)'}")
    return 0


def addresses_with(verdict: str, table: dict[int, dict] | None = None) -> frozenset[int]:
    """The addresses whose row has this verdict under today's rules (tools/progress.py and tools/tu_status.py
    count from these). The digest is not read here: tools/check.py --update makes a claim whose code changed STALE,
    and the self-hosted check fails a branch whose committed table differs from what --update writes."""
    table = read_table() if table is None else table
    return frozenset(a for a, r in table.items() if r["verdict"] == verdict and rules_current(r))


def crosscheck_apart(table: dict[int, dict] | None = None) -> dict[str, frozenset[int]]:
    """The `proved` rows under today's rules (addresses_with()) whose cross-check did not end in a pass or an
    inconclusive run, listed apart in reports (owner, 2026-12-09, R2-18: they count): {"not completed": stopped at
    its bound, "unrecorded": judged before the column existed and not filled by --evidence-from}."""
    table = read_table() if table is None else table
    proved = addresses_with(PROVED, table)
    return {NOT_COMPLETED: frozenset(a for a in proved if table[a].get("crosscheck", "").startswith(NOT_COMPLETED)),
            "unrecorded": frozenset(a for a in proved if not table[a].get("crosscheck"))}


def settle(kind: str, proof: str | None, v: str, d: str) -> tuple[str, str]:
    """The verdict to record for a pair whose difference is `kind`, given the proof that holds for it (None, "walk"
    or "symbolic") and the emulator test's (verdict, detail). A proof makes it `proved` unless the test found a
    difference, which is a contradiction ("contradiction", never recorded); without one a pass of the same
    instructions is only `tested`, and a pass of another kind of difference is `behaves` (the caller then runs
    the mutation check). Anything else is the test's own verdict."""
    return settled(kind, proof, v, d)[:2]


CROSSCHECKS = ("pass", "inconclusive")   # how a cross-check that finished may end with the proof standing
NOT_COMPLETED = "not completed"          # a cross-check stopped at its bound: "not completed (<why>)"


def settled(kind: str, proof: str | None, v: str, d: str) -> tuple[str, str, str]:
    """settle()'s (verdict, detail) and the cross-check's outcome for the `crosscheck` column: the emulator test's
    verdict when a proof holds and the verdict is `proved`, else ""."""
    import asmdiff
    if proof is not None:
        if v == "fail":
            return "contradiction", f"{proof} proof holds, but the emulator test says: {d}", ""
        return PROVED, f"{proof}: {PROOFS[proof]}; emulator test: {v}" + (f" ({d})" if d and v != "pass" else ""), \
            v if v in CROSSCHECKS else "inconclusive"
    if v != "pass":
        return v, d, ""
    if asmdiff.same_instructions(kind):
        return TESTED, d, ""
    return BEHAVES, d, ""


def evidence_ok(o: dict) -> str | None:
    """Why a verdict entry may not be recorded in data/equivalence.csv (record(), --write-from, --resume), or None.
    It fails closed (2026-12-10, the second review's R2-18): an entry must carry the rules number it was judged
    under, and that number must be today's; the output of --prove-only (no emulator ran) is never recorded; and a
    `proved` entry must name its proof and how its cross-check ended, and any other entry must name neither (the
    third review of #1163: the two columns mean something on a `proved` row only). Its detail is not read for any
    of this."""
    if o.get("prove_only"):
        return "the output of --prove-only (a dry run: no emulator cross-check ran)"
    if str(o.get("rules", "")) != str(RULES):
        return f"judged under rules {o.get('rules') or '(none recorded)'}, not today's {RULES}"
    if o.get("verdict") != PROVED and (o.get("proof") or o.get("crosscheck")):
        return f"a `{o.get('verdict')}` verdict with a proof or cross-check (those columns are a `proved` row's only)"
    if o.get("verdict") == PROVED:
        if o.get("proof") not in PROOFS:
            return "a `proved` verdict that names no proof"
        c = str(o.get("crosscheck", ""))
        if c not in CROSSCHECKS and not c.startswith(f"{NOT_COMPLETED} ("):
            return "a `proved` verdict without its cross-check's outcome"
    return None


# The cross-check of a proved function, bounded. Measured 2026-12-03: 0x710014d9e8's cross-check under RULES 10
# grew past 18 GB in 8 minutes (killed by a watchdog of the session's, at 2.5 GB free), where under RULES 9 it
# had finished (inconclusive: a run made more than 4096 accesses). The time budget is checked between runs only
# (Oracle.out_of_time), so a run that grows does not stop by itself: a watchdog thread measures the process and,
# past the bound, raises CrossCheckStopped in the judging thread, which leaves at its next bytecode.
CROSS_CHECK_MEMORY = 12.0   # GB of the process's private memory; --cross-check-memory
CROSS_CHECK_SLACK = 5.0     # times the function's budget, wall clock, the whole cross-check
CROSS_CHECK_POLL = 0.5      # seconds between measurements


class CrossCheckStopped(BaseException):
    """Raised in the judging thread when the cross-check passes its bound (a BaseException, so that no
    `except Exception` of the emulator swallows it)."""


def process_memory(pid: int | None = None) -> int:
    """Bytes of private memory this process holds, or the process `pid` (Windows: its commit charge or working set,
    the larger; elsewhere its resident set); 0 when it cannot be read (the process has ended)."""
    import os
    if os.name == "nt":
        import ctypes
        from ctypes import wintypes

        class Counters(ctypes.Structure):
            _fields_ = [("cb", wintypes.DWORD), ("PageFaultCount", wintypes.DWORD)] + [
                (n, ctypes.c_size_t) for n in ("PeakWorkingSetSize", "WorkingSetSize", "QuotaPeakPagedPoolUsage",
                                               "QuotaPagedPoolUsage", "QuotaPeakNonPagedPoolUsage",
                                               "QuotaNonPagedPoolUsage", "PagefileUsage", "PeakPagefileUsage")]
        c = Counters()
        c.cb = ctypes.sizeof(c)
        get = ctypes.WinDLL("psapi").GetProcessMemoryInfo
        get.argtypes = [wintypes.HANDLE, ctypes.POINTER(Counters), wintypes.DWORD]
        k32 = ctypes.WinDLL("kernel32")
        k32.OpenProcess.restype = wintypes.HANDLE
        k32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
        k32.CloseHandle.argtypes = [wintypes.HANDLE]
        # (PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, what GetProcessMemoryInfo asks of another process)
        h = k32.GetCurrentProcess() if pid is None else k32.OpenProcess(0x1000 | 0x0010, False, pid)
        if not h:
            return 0
        try:
            if not get(h, ctypes.byref(c), c.cb):
                return 0
        finally:
            if pid is not None:
                k32.CloseHandle(h)
        return max(c.PagefileUsage, c.WorkingSetSize)
    try:
        with open(f"/proc/{'self' if pid is None else pid}/statm") as f:
            return int(f.read().split()[1]) * os.sysconf("SC_PAGE_SIZE")
    except OSError:
        if pid is not None:
            return 0
        import resource
        return resource.getrusage(resource.RUSAGE_SELF).ru_maxrss * 1024


def process_tree(pid: int) -> list[int]:
    """`pid` and every process it started, theirs too, parents first. (On Windows the interpreter of a venv is a
    launcher that runs the real one as its child: a worker's memory is its child's, supervise().)"""
    import os
    parent: dict[int, int] = {}
    if os.name == "nt":
        import ctypes
        from ctypes import wintypes

        class Entry(ctypes.Structure):   # PROCESSENTRY32W
            _fields_ = [("dwSize", wintypes.DWORD), ("cntUsage", wintypes.DWORD), ("th32ProcessID", wintypes.DWORD),
                        ("th32DefaultHeapID", ctypes.c_size_t), ("th32ModuleID", wintypes.DWORD),
                        ("cntThreads", wintypes.DWORD), ("th32ParentProcessID", wintypes.DWORD),
                        ("pcPriClassBase", ctypes.c_long), ("dwFlags", wintypes.DWORD),
                        ("szExeFile", ctypes.c_wchar * 260)]
        k32 = ctypes.WinDLL("kernel32")
        k32.CreateToolhelp32Snapshot.restype = wintypes.HANDLE
        k32.CreateToolhelp32Snapshot.argtypes = [wintypes.DWORD, wintypes.DWORD]
        k32.Process32FirstW.argtypes = k32.Process32NextW.argtypes = [wintypes.HANDLE, ctypes.POINTER(Entry)]
        k32.CloseHandle.argtypes = [wintypes.HANDLE]
        snap = k32.CreateToolhelp32Snapshot(0x2, 0)   # TH32CS_SNAPPROCESS
        if snap and snap != wintypes.HANDLE(-1).value:
            try:
                e = Entry()
                e.dwSize = ctypes.sizeof(e)
                ok = k32.Process32FirstW(snap, ctypes.byref(e))
                while ok:
                    parent[e.th32ProcessID] = e.th32ParentProcessID
                    ok = k32.Process32NextW(snap, ctypes.byref(e))
            finally:
                k32.CloseHandle(snap)
    else:
        for d in os.listdir("/proc"):
            if d.isdigit():
                with contextlib.suppress(OSError, ValueError, IndexError):
                    with open(f"/proc/{d}/stat") as f:
                        parent[int(d)] = int(f.read().rsplit(")", 1)[1].split()[1])
    children: dict[int, list[int]] = collections.defaultdict(list)
    for p, pp in parent.items():
        if p != pp:
            children[pp].append(p)
    out, todo = [], [pid]
    while todo:
        p = todo.pop(0)
        if p not in out:
            out.append(p)
            todo += children.get(p, [])
    return out


def tree_memory(pid: int) -> int:
    """process_memory() of `pid` and of every process it started (process_tree())."""
    return sum(process_memory(p) for p in process_tree(pid))


def kill_tree(pid: int) -> None:
    """Stop `pid` and every process it started, the last started first."""
    import os
    for p in reversed(process_tree(pid)):
        with contextlib.suppress(OSError):
            if os.name == "nt":
                import ctypes
                from ctypes import wintypes
                k32 = ctypes.WinDLL("kernel32")
                k32.OpenProcess.restype = wintypes.HANDLE
                k32.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
                k32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]
                k32.CloseHandle.argtypes = [wintypes.HANDLE]
                h = k32.OpenProcess(0x0001, False, p)   # PROCESS_TERMINATE
                if h:
                    k32.TerminateProcess(h, 1)
                    k32.CloseHandle(h)
            else:
                import signal
                os.kill(p, signal.SIGKILL)


def bounded(call, memory: float, seconds: float, measure=process_memory, poll: float = CROSS_CHECK_POLL):
    """(call()'s result, None), or (None, why) when the process passed `memory` GB or the call ran past `seconds`
    and was stopped (why: "memory limit, N GB" or "time limit, N s")."""
    import ctypes
    import threading
    me, done, why = threading.get_ident(), threading.Event(), []
    end = time.monotonic() + seconds

    def watch():
        while not done.wait(poll):
            if not why:
                if measure() > memory * 2 ** 30:
                    why.append(f"memory limit, {memory:g} GB")
                elif time.monotonic() > end:
                    why.append(f"time limit, {seconds:g} s")
            if why:   # (again each poll, until the call has left: an `except BaseException` may have taken it)
                ctypes.pythonapi.PyThreadState_SetAsyncExc(ctypes.c_ulong(me), ctypes.py_object(CrossCheckStopped))

    result, finished = None, False
    w = threading.Thread(target=watch, daemon=True)
    try:
        w.start()
        result = call()
        finished = True
    except CrossCheckStopped:
        pass
    finally:
        while True:   # stop the watchdog, then take back an exception it raised that has not arrived yet
            try:
                done.set()
                w.join()
                ctypes.pythonapi.PyThreadState_SetAsyncExc(ctypes.c_ulong(me), None)
                break
            except CrossCheckStopped:
                continue
    if finished:
        return result, None
    import gc
    gc.collect()
    return None, why[0] if why else "stopped"


def cross_check(kind: str, proof: str, call, memory: float = CROSS_CHECK_MEMORY,
                seconds: float = 60.0 * CROSS_CHECK_SLACK, **kw) -> tuple[str, str]:
    """settle() for a proved pair whose emulator test is `call` (returning judge()'s (verdict, detail)), run
    bounded(): a test that finishes is settled as always (a difference is a contradiction); one stopped at the
    bound leaves the proof's verdict, saying so."""
    return cross_checked(kind, proof, call, memory, seconds, **kw)[:2]


def cross_checked(kind: str, proof: str, call, memory: float = CROSS_CHECK_MEMORY,
                  seconds: float = 60.0 * CROSS_CHECK_SLACK, **kw) -> tuple[str, str, str]:
    """cross_check()'s (verdict, detail) and the cross-check's outcome for the `crosscheck` column (settled())."""
    got, why = bounded(call, memory, seconds, **kw)
    if got is None:
        # (the note first: data/equivalence.csv keeps a detail's first 110 characters, short())
        return PROVED, f"{proof}: cross-check not completed ({why}); {PROOFS[proof]}", \
            f"{NOT_COMPLETED} ({short(why, 60)})"
    return settled(kind, proof, *got)


def evidence_of(detail: str) -> tuple[str, str] | None:
    """(proof, crosscheck) from the full detail of a `proved` verdict as settled() and cross_checked() write it, or
    None when it is not one. Read only by --evidence-from, for rows judged before the two columns existed (never
    from the table's shortened detail)."""
    m = re.match(r"(walk|symbolic): ", detail)
    if not m:
        return None
    proof = m.group(1)
    stopped = re.search(r"cross-check not completed \((.*)\); " + re.escape(PROOFS[proof]), detail)
    if stopped:
        return proof, f"{NOT_COMPLETED} ({short(stopped.group(1), 60)})"
    ended = re.search(re.escape(PROOFS[proof]) + r"; emulator test: (\w+)", detail)
    if ended and ended.group(1) in CROSSCHECKS:
        return proof, ended.group(1)
    return None


def evidence_plan(table: dict[int, dict], entries: list[dict]) -> dict[int, tuple[str, str]]:
    """--evidence-from's decision: {address: (proof, crosscheck)} for the `proved` rows of `table` without them,
    each from the verdict entry (equiv_test.py --json) that is exactly that row: the same address, digest and
    verdict, its detail shortened is the row's detail, and it names the row's rules number (an entry without one is
    refused). A row no entry is exactly stays as it is; nothing about a verdict changes. (The one fill made, on
    2026-12-10, read a rules-13 run's file whose entries named no rules, matched on the other four; nothing ties an
    entry to a real run: only the re-judge catches a forged one.)"""
    by: dict[int, list[dict]] = collections.defaultdict(list)
    for o in entries:
        if isinstance(o, dict) and o.get("address"):
            by[int(o["address"], 16)].append(o)
    out = {}
    for a, row in sorted(table.items()):
        if row["verdict"] != PROVED or row.get("proof") or row.get("crosscheck"):
            continue
        for o in by.get(a, ()):
            if o.get("verdict") == PROVED and o.get("digest") == row["digest"] \
                    and short(o.get("detail", "")) == row["detail"] \
                    and str(o.get("rules", "")) == row["rules"] and not o.get("prove_only"):
                got = evidence_of(o["detail"])
                if got is not None:
                    out[a] = got
                    break
    return out


def evidence_from(paths: list[Path], write: bool, path: Path = TABLE) -> int:
    """--evidence-from: fill the `proof` and `crosscheck` columns of `proved` rows judged before they existed, from
    the --json files of the run that judged them (evidence_plan()). Judges nothing; dry unless `write`."""
    entries = [o for p in paths for o in json.loads(p.read_text(encoding="utf-8"))]
    with table_lock(path) if write else contextlib.nullcontext():
        table = read_table(path)
        plan = evidence_plan(table, entries)
        open_rows = [a for a, r in table.items() if r["verdict"] == PROVED and not r.get("crosscheck")]
        counts = collections.Counter(NOT_COMPLETED if c.startswith(NOT_COMPLETED) else c for _, c in plan.values())
        print(f"equiv_test --evidence-from: {len(plan)} of the {len(open_rows)} proved rows without a recorded "
              f"cross-check {'filled' if write else 'would be filled'} ("
              + ", ".join(f"{n} {k}" for k, n in sorted(counts.items())) + ")"
              + ("" if write else "; dry run (--write applies it)"))
        for a in sorted(set(open_rows) - set(plan)):
            print(f"left: {a:#x} (no entry is exactly this row)")
        if write and plan:
            for a, (proof, crosscheck) in plan.items():
                table[a]["proof"], table[a]["crosscheck"] = proof, crosscheck
            write_table(table, path)
    return 0


def short(detail: str, limit: int = 110) -> str:
    return " ".join(detail.replace(",", ";").split())[:limit]


# --- the engine's driver (needs the dump and the oracle's caches) ------------------------------------

def by_symbol(mangled: str, bare: str, exact: dict[str, int], overloads: dict[str, set]) -> tuple[int | None, bool]:
    """(address, decided) of a symbol by the original's dynamic table (Context.dynamic): its exact mangled spelling
    when the table has it; else, when the table holds two or more symbols of the same bare name (overloads: the
    plain and the nothrow `operator new`), decided with no address, since a lookup by the bare name would pick one
    of them whatever our parameters are; else undecided (the caller looks the bare name up as before)."""
    if mangled in exact:
        return exact[mangled], True
    if len(overloads.get(bare, ())) > 1:
        return None, True
    return None, False


class Context:
    """The original, its ABI facts and the name-to-address tables one run shares."""

    def __init__(self, version: str):
        import abi_facts
        import asmdiff
        import callgraph
        import port_lift
        self.version = version
        self.orig = asmdiff.Original(version)
        self.rows = callgraph.load_rows()
        # (with the indirect targets: their floor reaches what they return; result_used)
        self.af = abi_facts.AbiFacts(self.orig, self.rows, indirect=indirect_targets(version))
        self.af.version = version
        # The complete table, computed once in address order (AbiFacts.complete): facts asked one at a time depend
        # on the order they are asked in where a call cycle or a deep chain leaves a callee without facts, and so
        # would the proofs' bound (review of 2026-12-09, R2-21). About two minutes the first time, then cached.
        self.af.complete(port_lift.FACTS)
        self.import_by_name: dict[str, int] = {}
        for a, r in self.rows.items():
            if r["name"].startswith(callgraph.IMPORT_PREFIX):
                self.import_by_name.setdefault(r["name"][len(callgraph.IMPORT_PREFIX):], a)
        img = self.orig.img
        self.data_imports = {r.sym: int.from_bytes(img.data[off:off + 8], "little")
                             for off, r in img.relocs.items() if r.sym and r.type in (257, 1025)}
        self.by_name = collections.defaultdict(list)
        self._names: dict[int, str] | None = None
        # The other names an object defines a function under (a type getter refl_GetType<T> is
        # PrimitiveType<T>::Get or PointerType<T>::Get): asmdiff.name_aliases, as check.py reads them.
        self.by_alias: dict[str, list[int]] = collections.defaultdict(list)
        for a, r in self.rows.items():
            self.by_name[r["name"]].append(a)
            for alias in asmdiff.name_aliases(r["name"]):
                self.by_alias[alias].append(a)
        self.port: dict[str, int] = {}
        addresses = ROOT / "build" / "port" / "addresses.json"
        if addresses.is_file():
            self.port = {k: int(v["address"], 16)
                         for k, v in json.loads(addresses.read_text(encoding="utf-8"))["resolved"].items()}

    def dynamic(self) -> tuple[dict[str, int], dict[str, set]]:
        """(exact, overloads) of the original's dynamic symbols (by_symbol): each import's mangled symbol -> its
        PLT stub, each symbol the module defines -> its address; and each bare name (no parameter list) -> the
        mangled symbols of that name. Read once; empty for a Context without the original (built bare, as tests do)."""
        if getattr(self, "_dynamic", None) is None:
            if getattr(self, "orig", None) is None:
                return {}, {}
            import asmdiff
            import callgraph
            import pcode_emu
            exact: dict[str, int] = {}
            for a, r in sorted(getattr(self, "rows", {}).items()):
                if r["name"].startswith(callgraph.IMPORT_PREFIX):
                    m = self.orig.plt_import(a)
                    if m:
                        exact.setdefault(m, a)
            for name, s in self.orig.dynsym.items():
                if s["shndx"] != 0 and s["value"] != 0:
                    exact.setdefault(name, pcode_emu.BASE + s["value"])
            names = sorted(set(exact) | set(self.orig.dynsym))
            try:
                full = asmdiff.demangle(names, strip=False)
            except (OSError, subprocess.CalledProcessError):
                full = {}
            overloads: dict[str, set] = collections.defaultdict(set)
            for n in names:
                overloads[asmdiff.strip_params(full.get(n, n))].add(n)
            self._dynamic = (exact, dict(overloads))
        return self._dynamic

    def address_of(self, mangled: str, demangled: str) -> int | None:
        """The original address a symbol name stands for, or None. A symbol of the original's dynamic table (an
        import's, or one the module exports) is found by its mangled spelling, its parameters included; a bare
        name the dynamic table holds with other parameters too (overloads) is found only so (by_symbol)."""
        import asmdiff
        bare = asmdiff.strip_params(demangled)
        hit = asmdiff.name_address(bare)  # fn_/g_unk_<addr>, or a global data/global_names.csv names
        if hit is not None:
            return hit
        hit, decided = by_symbol(mangled, bare, *self.dynamic())
        if decided:
            return hit if hit is not None else self.port.get(mangled)
        if len(self.by_name.get(bare, ())) == 1:
            return self.by_name[bare][0]
        if bare not in self.by_name and len(self.by_alias.get(bare, ())) == 1:
            return self.by_alias[bare][0]
        return self.port.get(mangled)

    def name_of(self, address: int) -> str | None:
        """The data/functions/ name of an address, or None."""
        if self._names is None:
            self._names = {a: n for n, addrs in self.by_name.items() for a in addrs}
        return self._names.get(address)


def original_refs(code: bytes, address: int) -> set[int]:
    """The absolute addresses a function forms with adr, adrp + add and adrp + a load or store."""
    import capstone
    from capstone import arm64_const as c
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    pages: dict[int, int] = {}
    refs: set[int] = set()
    for i in cs.disasm(code, address):
        ops = i.operands
        if i.mnemonic == "adrp":
            pages[ops[0].reg] = ops[1].imm
            continue
        if i.mnemonic == "adr":
            refs.add(ops[1].imm)
            continue
        for o in ops:
            if o.type == c.ARM64_OP_MEM and o.mem.base in pages and not o.mem.index:
                refs.add(pages[o.mem.base] + o.mem.disp)
        if i.mnemonic == "add" and len(ops) == 3 and ops[1].type == c.ARM64_OP_REG and ops[1].reg in pages \
                and ops[2].type == c.ARM64_OP_IMM:
            refs.add(pages[ops[1].reg] + ops[2].imm)
        if ops and ops[0].type == c.ARM64_OP_REG \
                and not i.mnemonic.startswith(("str", "stp", "cmp", "tst", "b", "cb", "tb")):
            pages.pop(ops[0].reg, None)
    return refs


# --- function-local statics (2026-12-01) ---------------------------------------------------------------
# An inline function's local static (`GameManagerIdTable()::s_table`) and its guard variable have no name in
# data/, so a draft that inlines one was inconclusive on "unresolved guard variable" (62 of 322 verdicts in the
# week to 2026-12-01). The original forms their addresses itself, through a GOT slot or directly: the same
# place in the same instructions, since only registers-only drafts are judged. The object's statics are paired
# with the original's addresses in the order the function first forms each, guards with the addresses the
# original tests with an acquire load (`ldarb`: the guard's check) and objects with the rest, and both sides
# then read and write the same guard and object: the guard byte is an input like any other word (prepare()),
# so a run takes the initialisation or skips it, and both versions take the same path on it.

GOT_TYPES = {311, 312}          # ADR_GOT_PAGE, LD64_GOT_LO12_NC
# What a static's initialisation calls and passes under the C++ runtime's names, in main: __cxa_atexit is
# fn_7100000250 (include/base/UnkAtExit.h), __dso_handle the address gen_lift.DSO_HANDLE names.
RUNTIME = {"__cxa_atexit": 0x7100000250, "__dso_handle": 0x7101a19000}
ACQUIRE_LOADS = ("ldarb", "ldarh", "ldar", "ldaxrb", "ldaxrh", "ldaxr", "ldaprb", "ldapr")


def _xreg(name: str) -> str:
    """A register's 64-bit name (w8 -> x8), for tracking what it holds."""
    return "x" + name[1:] if name[:1] == "w" and name[1:].isdigit() else name


def original_targets(code: bytes, address: int, got_target, events: list | None = None) -> list[tuple[int, bool, bool]]:
    """(target, through the GOT, acquire-loaded) for each address the function forms, in the order it first
    forms each: adr, adrp + add, adrp + a load or store, and adrp + `ldr x` from a slot that `got_target(slot)`
    knows (a GOT slot: the address it holds, through the GOT). Acquire-loaded: an acquire load (`ldarb`) reads
    the target itself, as a guard variable's check does. A straight scan: what a register holds is forgotten
    when it is written, and the caller-saved ones at a call. `events` gets ("form", (target, through the
    GOT)) for every address formed and ("call", target) for every `bl`, in order (guard_regions)."""
    import capstone
    from capstone import arm64_const as c
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    pages: dict[str, int] = {}
    held: dict[str, tuple[int, bool]] = {}   # register -> (target, through the GOT) it holds
    order: dict[tuple[int, bool], bool] = {}

    def formed(key: tuple[int, bool]) -> None:
        order.setdefault(key, False)
        if events is not None and (not events or events[-1] != ("form", key)):
            events.append(("form", key))
    for i in cs.disasm(code, address):
        ops = i.operands
        name = [_xreg(cs.reg_name(o.reg)) if o.type == c.ARM64_OP_REG else None for o in ops]
        mem = next((o for o in ops if o.type == c.ARM64_OP_MEM), None)
        base = _xreg(cs.reg_name(mem.mem.base)) if mem is not None and mem.mem.base else None
        dest = name[0] if name and i.mnemonic not in ("cmp", "cmn", "tst") \
            and not i.mnemonic.startswith(("st", "b", "cb", "tb", "ret")) else None
        new: tuple[int, bool] | None = None
        if i.mnemonic == "adrp":
            pages[dest] = ops[1].imm
            held.pop(dest, None)
            continue
        if i.mnemonic == "adr":
            new = (ops[1].imm, False)
        elif i.mnemonic in ACQUIRE_LOADS and base in held and not mem.mem.disp:
            order[held[base]] = True
        elif mem is not None and base in pages and not mem.mem.index:
            at = pages[base] + mem.mem.disp
            there = got_target(at) if i.mnemonic == "ldr" and dest and dest.startswith("x") else None
            new = (there, True) if there is not None else None
            formed(new or (at, False))
        elif i.mnemonic == "add" and len(ops) == 3 and name[1] in pages and ops[2].type == c.ARM64_OP_IMM:
            new = (pages[name[1]] + ops[2].imm, False)
        elif i.mnemonic == "mov" and len(ops) == 2 and name[1] in held:
            new = held[name[1]]
        if i.mnemonic in ("bl", "blr"):
            if events is not None and i.mnemonic == "bl":
                events.append(("call", ops[0].imm))
            for r in [r for r in (*pages, *held) if r[:1] == "x" and r[1:].isdigit() and int(r[1:]) < 19]:
                pages.pop(r, None)
                held.pop(r, None)
        if dest:
            pages.pop(dest, None)
            held.pop(dest, None)
            if new is not None:
                formed(new)
                held[dest] = new
        if base is not None and base != dest and ("]!" in i.op_str or "], " in i.op_str):
            # A pre- or post-indexed access writes its base back (`ldr x8, [x23], #8`): the base no longer holds
            # the address it was given (an acquire load through it afterwards is of another place).
            pages.pop(base, None)
            held.pop(base, None)
    return [(t, got, acq) for (t, got), acq in order.items()]


def object_targets(relocs: dict) -> list[tuple[str, int, bool]]:
    """(symbol, addend, through the GOT) for each place a function of our object forms an address to, in the
    order of its first relocation (asmdiff.ObjReloc by offset); branches and calls left out."""
    out: dict[tuple[str, int, bool], None] = {}
    for _, r in sorted(relocs.items()):
        if r.type in (279, 280, 282, 283):  # TSTBR14, CONDBR19, JUMP26, CALL26
            continue
        out.setdefault((r.symbol, r.addend, r.type in GOT_TYPES))
    return list(out)


def object_events(relocs: dict) -> list[tuple[str, object]]:
    """object_targets() as original_targets() gives its events: ("form", (symbol, addend, through the GOT)) and
    ("call", symbol), in the order of the relocations."""
    out: list[tuple[str, object]] = []
    for _, r in sorted(relocs.items()):
        if r.type in (282, 283):
            ev = ("call", r.symbol)
        elif r.type in (279, 280):
            continue
        else:
            ev = ("form", (r.symbol, r.addend, r.type in GOT_TYPES))
        if not out or out[-1] != ev or ev[0] == "call":
            out.append(ev)
    return out


def guard_regions(events, acquire, release, guard) -> dict:
    """{guard: what the function forms between a call to __cxa_guard_acquire on it and the next call to
    __cxa_guard_release}: the static the guard initialises (and what its initialisation names). `guard(key)`
    says whether a formed key is a guard; the acquire's guard is the last one formed before the call."""
    out: dict = {}
    last, cur = None, None
    for kind, what in events:
        if kind == "form":
            if cur is not None:
                out[cur].add(what)
            if guard(what):
                last = what
        elif what == acquire and last is not None:
            cur = last
            out.setdefault(cur, set())
        elif what == release:
            cur = None
    return out


def is_guard(symbol: str) -> bool:
    return symbol.startswith("_ZGV")


def is_static(symbol: str) -> bool:
    """A guard variable, a function-local static (`_ZZ...`) or a guarded variable (what a `_ZGV` names)."""
    return is_guard(symbol) or symbol.startswith("_ZZ")


def pair_statics(ours: list[tuple[str, int, bool]], theirs: list[tuple[int, bool, bool]], address,
                 writable, function=lambda t: False, regions: tuple | None = None) -> dict[str, int]:
    """{symbol: original address} for our statics. `ours` is object_targets() of our function, `theirs`
    original_targets() of the original's, `address(symbol)` the original address of a symbol of ours (None for
    a static data/ does not name), `writable(address)` whether an address is in the original's writable data,
    where every static lives, and `function(address)` whether it starts a function of the original. Of the
    original's targets, those a named symbol of ours stands for are set aside; the rest are paired in order
    with our unnamed symbols of the same class: guards with the writable targets the original acquire-loads,
    other statics with the other writable ones, and a function whose address the GOT gives (a static's
    destructor, passed to __cxa_atexit) with the original's functions so loaded; through the GOT with through
    the GOT. A symbol formed with several addends must come out at one address in every pair, and a class whose
    counts differ pairs nothing: a symbol left unpaired stays unresolved (inconclusive), never a guess.
    `regions`, (ours, theirs) of guard_regions(): a static ours initialises under a guard must be one the
    original initialises under the guard it pairs with; when the objects' order pairs them crosswise, they are
    paired through their guards instead (by_region), and when that does not hold either, nothing is paired. A
    pre- or post-indexed access moves its base off the address it held (original_targets)."""
    named = set()
    for s, a, got in ours:
        there = address(s)
        if there is not None:
            named.add((there + a, got))
    rest = [t for t in theirs if (t[0], t[1]) not in named]

    def kind_of_ours(s: str, got: bool) -> str | None:
        if address(s) is not None:
            return None
        if is_static(s):
            return "guard" if is_guard(s) else "object"
        return "function" if got else None

    def kind_of_theirs(t: int, got: bool, acquire: bool) -> str | None:
        if writable(t):
            return "guard" if acquire else "object"
        return "function" if got and function(t) else None
    want = [(s, a, got, kind_of_ours(s, got)) for s, a, got in ours]
    out: dict[str, int] = {}
    bad: set[str] = set()
    for kind in ("guard", "object", "function"):
        for got in (True, False):
            mine = [(s, a) for s, a, g, k in want if k == kind and g == got]
            cand = [t for t, g, acq in rest if kind_of_theirs(t, g, acq) == kind and g == got]
            if not mine:
                continue
            if len(mine) != len(cand):
                bad |= {s for s, _ in mine}
                continue
            for (s, a), t in zip(mine, cand):
                there = t - a
                if out.get(s, there) != there:
                    bad.add(s)
                out[s] = there
    out = {s: t for s, t in out.items() if s not in bad}
    if regions is not None:
        # Each guard's initialisation must form, at the paired addresses, what ours forms in it: two statics
        # whose order differs between the versions would otherwise be paired crosswise, and a draft that
        # mixes them up would be compared with itself.
        mine, theirs_r = regions

        def crosswise(paired: dict[str, int]) -> bool:
            for (g, _, ggot), inside in mine.items():
                at = paired.get(g, address(g))
                if at is None:
                    continue
                there = theirs_r.get((at, ggot), set())
                for s, a, got in inside:
                    if s in paired and not is_guard(s) and (paired[s] + a, got) not in there:
                        return True
            return False
        if crosswise(out):
            # (Before 2026-12-02 nothing was paired here.) The first-formed order of the objects differs between the versions (any kind of difference: a
            # draft whose blocks are laid out in another order forms them in another order), so pair each object
            # with the one the original initialises under the guard its own guard is paired with instead.
            out = by_region(out, want, rest, regions, writable, address)
            if not out or crosswise(out):
                return {}
    return out


def by_region(out: dict[str, int], want: list, rest: list, regions: tuple, writable,
              address=lambda s: None) -> dict[str, int]:
    """pair_statics()'s objects paired through the guards instead of in order: each of our unnamed objects is the
    one unnamed, unacquired writable place the original forms under the guard our object's guard is paired with
    (guard_regions), at the same addends and through the GOT alike. Every object must be initialised under a
    paired guard and come out at one address, distinct objects at distinct addresses; otherwise nothing is paired
    ({}). The guards and the other classes keep their pairing."""
    mine, theirs_r = regions
    guards = {(t, g) for t, g, acq in rest if acq}
    candidates = {(t, g) for t, g, _ in rest if writable(t)} - guards
    objects = {s for s, _, _, k in want if k == "object"}
    paired = {s: t for s, t in out.items() if s not in objects}
    for (g, _, ggot), inside in mine.items():
        at = paired.get(g, address(g))
        if at is None:
            continue
        ours = collections.defaultdict(set)
        for s, a, got in inside:
            if s in objects:
                ours[s].add((a, got))
        if not ours:
            continue
        there = {k for k in theirs_r.get((at, ggot), set()) if k in candidates}
        if len(ours) != 1:
            return {}
        (s, forms), = ours.items()
        if len({got for _, got in forms}) != 1 or {got for _, got in there} - {next(iter(forms))[1]}:
            return {}
        base = min(t for t, _ in there) - min(a for a, _ in forms) if there else None
        if base is None or {(base + a, got) for a, got in forms} != there or paired.get(s, base) != base:
            return {}
        paired[s] = base
    if not objects <= paired.keys() or len({paired[s] for s in objects}) != len(objects):
        return {}
    return paired


_recorded: dict[str, int] | None = None


def recorded_statics(relocs: dict) -> dict[str, int]:
    """{symbol: original address} of the guards and statics of inline functions that `relocs` names and
    data/inline_statics.csv records (tools/dread/inline_statics.py: the address every matching function that names
    one encodes, which check.py compares on every run). A static our object alone has (asmdiff.local_static) is
    never one, whatever its name."""
    import asmdiff
    from dread import inline_statics
    global _recorded
    if _recorded is None:
        _recorded = inline_statics.read()
    return {r.symbol: _recorded[r.symbol] for r in relocs.values()
            if asmdiff.inline_static(r) and r.symbol in _recorded}


def local_statics(ctx: Context, obj: Path, addr: int, demangled: dict[str, str], resolve) -> dict[str, int]:
    """{mangled symbol: original address} of the statics of the function at `addr` of `obj`: the recorded ones at
    their recorded addresses (recorded_statics), the rest by pair_statics(). `resolve` takes a demangled name to the
    original address of an import or a named symbol (load())."""
    import asmdiff
    import pcode_emu
    funcs = asmdiff.read_object(obj)
    mine = None
    for f in funcs:
        full = demangled.get(f.symbol, f.symbol)
        if full.split("(")[0] == f"fn_{addr:x}" or resolve(full) == addr:
            mine = f
            break
    if mine is None or not any(is_static(r.symbol) for r in mine.relocs.values()):
        return {}
    img = ctx.orig.img

    def got_target(slot: int) -> int | None:
        return ctx.orig.got_slot(slot)[0]

    recorded = recorded_statics(mine.relocs)

    def address(sym: str) -> int | None:
        hit = resolve(demangled.get(sym, sym))
        return hit if hit is not None else recorded.get(sym)
    lo, hi = pcode_emu.BASE + img.rwdata[0], pcode_emu.BASE + img.rwdata[1]
    events: list = []
    theirs = original_targets(ctx.orig.function(addr), addr, got_target, events)
    acquired = {(t, got) for t, got, acq in theirs if acq}
    regions = (guard_regions(object_events(mine.relocs), "__cxa_guard_acquire", "__cxa_guard_release",
                             lambda k: is_guard(k[0])),
               guard_regions(events, ctx.import_by_name.get("__cxa_guard_acquire"),
                             ctx.import_by_name.get("__cxa_guard_release"), lambda k: k in acquired))
    return {**pair_statics(object_targets(mine.relocs), theirs, address, lambda t: lo <= t < hi,
                           lambda t: t in ctx.orig.sizes, regions), **recorded}


STATIC_UNCOMPARED = ("a field at", "whose address nothing gives", "outside the image")   # compare_static's
# reasons that say the comparison could not be made, not that the values differ


def static_verdict(ctx: Context, obj: Path, addr: int, f) -> tuple[str, str] | None:
    """(verdict, detail) when a function-local static or guard of ours that the function at `addr` names
    (asmdiff.ObjFunction `f`'s statics) and that local_statics() places at the original's object does not start
    with the original's value (asmdiff.compare_static, the comparison check.py makes for a matching function):
    `fail` when the kind of memory, the bytes or a relocated field's target differ, `inconclusive` when the
    comparison cannot be made; None when every placed one agrees (2026-12-10, the second review's R2-16). The
    emulator test places such a static at the original's address, so both runs read the original's bytes and
    ours are never loaded: without this, `static u32 s = 7` passed for the original's `= 5`. A static not placed
    is left to judge(), which finds it unresolved. Not made for a mutant (survivor() judges with judge() alone), so
    the mutation gate counts what it counted before."""
    import asmdiff
    demangled, _, named, placed = object_names(ctx, obj, addr)

    def resolve(sym: str):
        hit = named(demangled.get(sym, sym))
        return hit if hit is not None else placed.get(sym)
    for sym, static in f.statics:
        where = placed.get(sym)
        if where is None:
            continue
        why = asmdiff.compare_static(static, ctx.orig, where, resolve)
        if why is None:
            continue
        name = asmdiff.strip_params(demangled.get(sym, sym))
        why = re.sub(r": ours [0-9a-f]*, the original's [0-9a-f]*", "", why)   # (no bytes of the original's in a row)
        if any(w in why for w in STATIC_UNCOMPARED):
            return "inconclusive", f"the initial value of static {name} cannot be compared with the original's: {why}"
        return "fail", f"static {name} does not start with the original's value: {why}"
    return None


def prepare(oracle) -> None:
    """The oracle under this tool's rules: no guard variable preset. The oracle presets the guards of the
    statics the lifter turns into helpers (gen_lift.GUARDS) as taken, so the original never runs their
    initialisation; here both versions read the same guard (pair_statics), so it is an input like any word and
    each run takes the initialisation or skips it, as the inputs say."""
    oracle.preset_orig = {}
    oracle.callee_bounds = lambda a: callee_bounds(oracle, a)


CALLEE_BOUNDS: dict[int, dict] = {}   # address -> callee_bounds(), once per function


def callee_bounds(oracle, a: int) -> dict:
    """{callee: {width: ranges}}: what the direct callees of the original function at `a` can return by their own
    code, when a row of data/unflippable_branches.csv for it whose proof holds names `callee`; {} for every other
    function (tools/dread/unflippable.py callee_results). Each run of the function, the original's and the lift's,
    draws the made-up result of a call to one of them from inside it (pcode_emu.Machine.callee_results): the proof
    rests on what the callee's code returns, which the emulator, running no callee, otherwise makes up freely, so
    a run would take the outcome the row proves impossible and coverage_verdict would refuse the verdict
    (coordinator's decision on #1247: inputs stay free, only those calls' results are bounded)."""
    got = CALLEE_BOUNDS.get(a)
    if got is None:
        from dread import unflippable
        got = CALLEE_BOUNDS[a] = unflippable.callee_results(a, oracle.orig.function(a))
    return got


SOURCES: dict[Path, str] = {}  # object -> its source (a repository path), for the special members' labels
SPECIAL_DEFS: set[tuple[Path, int]] = set()  # (object, address) of a constructor or destructor it defines


def special_address(sym: str, name: str, obj: Path) -> int | None:
    """A constructor's or destructor's address from its declaration (tools/dread/asm_labels.py): Clang 9
    ignores an asm label on one, so the object names only the mangled symbol."""
    from dread import asm_labels
    if not (asm_labels.is_special(sym) or asm_labels.is_vtable(sym)):
        return None
    import check
    return check.labels().lookup(sym, name, SOURCES.get(obj))[0]


def member_address(sym: str, name: str, obj: Path) -> int | None:
    """An ordinary member function's address from its declaration's trailing `// fn_<addr>` comment
    (asm_labels.Labels.lookup_member), for a symbol the object only refers to: an out-of-line operator= the
    source declares beside the class (`UnkHandleA_<x>& operator=(const UnkHandleA_<x>&);  // fn_<addr>`). The
    comment is a claim, not a guess: a call it names wrongly calls another address than the original does, and
    the emulator compares every call's target (a `fail`, never a pass)."""
    import check
    return check.labels().lookup_member(sym, name, SOURCES.get(obj))[0]


CLONES = ROOT / "src" / "clones"
_CLONE_TAG = re.compile(r"UnkClone_fn_([0-9a-f]{10})\b")
_clone_names: dict[str, set[int]] | None = None


def _norm_name(text: str) -> str | None:
    """A qualified function name, return type and parameter list left out, spaced and spelled one way: the
    last depth-0 word before the parameter list's `(`, with no spaces, `const` dropped and every integer
    template argument by value (`0xc0`, `192u` and `192` alike). None when the text does not parse."""
    depth, cut = 0, None
    for i, ch in enumerate(text):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "(" and depth == 0:
            cut = i
            break
    if cut is None or depth:
        return None
    head, words, cur, depth = text[:cut], [], "", 0
    for ch in head:
        depth += {"<": 1, ">": -1}.get(ch, 0)
        if ch.isspace() and depth == 0:
            words.append(cur)
            cur = ""
        else:
            cur += ch
    words.append(cur)
    name = next((w for w in reversed(words) if w), "").lstrip("*&")
    name = re.sub(r"\bconst\b", "", name)
    name = re.sub(r"(?<![\w.])(0[xX][0-9a-fA-F]+|\d+)[uUlL]*\b", lambda m: str(int(m.group(1), 0)), name)
    return re.sub(r"\s+", "", name) or None


def clone_names(root: Path = CLONES) -> dict[str, set[int]]:
    """{normalized name: addresses} of the explicit instantiations tools/gen_clones.py writes under src/clones/:
    `template <ret> <name><..., UnkClone_fn_<addr>, ...>(params);` is the original's function at <addr>, byte for
    byte (tools/check.py checks every clone). Read once."""
    global _clone_names
    if _clone_names is None or root != CLONES:
        out: dict[str, set[int]] = collections.defaultdict(set)
        for p in sorted(root.glob("*.cpp")):
            for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
                if not line.startswith("template ") or line.startswith("template <") or ";" not in line:
                    continue
                tags = set(_CLONE_TAG.findall(line))
                key = _norm_name(line[len("template "):])
                if len(tags) == 1 and key is not None and _CLONE_TAG.search(key):
                    out[key].add(int(tags.pop(), 16))
        if root != CLONES:
            return dict(out)
        _clone_names = dict(out)
    return _clone_names


def clone_address(name: str, table: dict[str, set[int]] | None = None) -> int | None:
    """The original address of a clone instance a hand-written object calls by its instantiation's name
    (`extern template ... CRntVector<UnkCloneElem<UnkClone_fn_<addr>, 8>>::GrowAt(u32);`): the one address
    src/clones/ instantiates that very name (template arguments compared by value, parameters left out) at.
    The tag alone is not enough: another member of the same instance is another function. None when no clone,
    or more than one, has the name."""
    if "UnkClone_fn_" not in name:
        return None
    key = _norm_name(name)
    hits = (table if table is not None else clone_names()).get(key or "", set())
    return next(iter(hits)) if len(hits) == 1 else None


def object_names(ctx: Context, obj: Path, addr: int):
    """(demangled, mangled, named, statics) for the function at `addr` of `obj`: its symbols demangled and back,
    named(name) the original address of an import or a named symbol, and its function-local statics paired with
    the original's (local_statics)."""
    import asmdiff
    from elftools.elf.elffile import ELFFile
    symbols = set()
    with obj.open("rb") as fh:
        for s in ELFFile(fh).get_section_by_name(".symtab").iter_symbols():
            if s.name:
                symbols.add(s.name)
    demangled = asmdiff.demangle(sorted(symbols), strip=False)
    mangled = {d: m for m, d in demangled.items()}

    def named(name: str):
        sym = mangled.get(name, name)
        # (the original's dynamic table first, by the mangled symbol: an import found by its bare name alone was
        # any overload of it, and the nothrow `operator new` became the plain one, by_symbol)
        hit, decided = by_symbol(sym, asmdiff.strip_params(name), *ctx.dynamic())
        if hit is not None:
            return hit
        if not decided and name.split("(")[0] in ctx.import_by_name:
            return ctx.import_by_name[name.split("(")[0]]
        if sym in ctx.data_imports:
            return ctx.data_imports[sym]
        if sym in RUNTIME:
            return RUNTIME[sym]
        hit = ctx.address_of(sym, name)
        if hit is None:
            hit = special_address(sym, name, obj)
        if hit is None:
            hit = member_address(sym, name, obj)
        return hit if hit is not None else clone_address(name)
    return demangled, mangled, named, local_statics(ctx, obj, addr, demangled, named)


def string_at(blob: bytes, offset: int, unit: int = 1) -> bytes:
    """The string literal at `offset` of a `.rodata.str` section's bytes, its terminator included: characters of
    `unit` bytes (1, or 2 and 4 for UTF-16 and UTF-32) up to the first all-zero one (the section's end if none)."""
    zero, end = bytes(unit), offset
    while end + unit <= len(blob) and blob[end:end + unit] != zero:
        end += unit
    return blob[offset:end + unit]


def original_place(data: bytes, refs, image: bytes, base: int, search: tuple[int, int] | None = None,
                   align: int = 1, claimed=None, literals=frozenset()) -> int | None:
    """The original's address for read-only bytes of our object: the first of the places the original function
    points at (`refs`, absolute) that holds exactly `data`, else, with `search` (an absolute range of the
    original's read-only data), the first place there aligned to `align` that does; None when there is none.
    `image` is the original's bytes from `base` on. Since RULES 11, when several of the places hold `data` (an
    empty string: 0x710013b0e0's original points at four), the first that is not `claimed()` (the addresses our
    object reaches by name, its g_empty_text) and, of those, first one where a longer C string of `literals` (our
    object's own string literals) ends too (the linker merged both into one tail: "" into "bifsv"), else the first
    not claimed, else the first."""
    if not data:
        return None
    hits = [r for r in sorted(refs) if image[r - base:r - base + len(data)] == data]
    if len(hits) > 1 and claimed is not None:
        taken = claimed()
        free = [r for r in hits if r not in taken] or hits

        def merged(r: int) -> bool:
            k = r - base
            while k > 0 and r - base - k < 256 and image[k - 1] != 0:
                k -= 1
            return any(image[r - base - m:r - base] + data in literals for m in range(1, r - base - k + 1))
        return next((r for r in free if merged(r)), free[0])
    if hits:
        return hits[0]
    if search is None:
        return None
    lo, hi = search[0] - base, search[1] - base
    at = image.find(data, lo, hi)
    while at >= 0 and (base + at) % align:
        at = image.find(data, at + 1, hi)
    return base + at if at >= 0 else None


@dataclasses.dataclass
class Layout:
    """What load()'s anchor needs of an object beyond the symbol it is asked about (object_layout)."""
    symbols: dict          # defined named symbol -> (section name, value, size)
    starts: dict           # section name -> sorted offsets where something in it starts (a symbol, a reference)
    relocated: set         # names of the sections a relocation writes into
    fn_alias: dict         # a defined function's symbol -> the address of the fn_<addr> symbol at the same place
    undefined: frozenset = frozenset()  # the names of the symbols the object refers to and does not define

    def next_start(self, section: str, offset: int, end: int) -> int:
        """Where the data at `offset` of `section` ends: the next place something starts, or `end`."""
        return next((s for s in self.starts.get(section, ()) if s > offset), end)


def object_layout(obj: Path, demangled: dict[str, str]) -> Layout:
    """The object's defined symbols, where its sections' data items start (symbols and the places relocations
    point at), which sections relocations write into, and the fn_<addr> aliases of its functions: a symbol
    whose demangled name is fn_<10 hex digits> at the same section and value as another defined symbol."""
    from elftools.elf.elffile import ELFFile
    from elftools.elf.relocation import RelocationSection
    symbols: dict = {}
    starts: dict = collections.defaultdict(set)
    relocated: set = set()
    at: dict = collections.defaultdict(list)
    undefined: set = set()
    with obj.open("rb") as fh:
        elf = ELFFile(fh)
        names = {i: s.name for i, s in enumerate(elf.iter_sections())}
        symtab = elf.get_section_by_name(".symtab")
        syms = list(symtab.iter_symbols()) if symtab is not None else []
        for s in syms:
            sh = s["st_shndx"]
            if sh == "SHN_UNDEF" and s.name:
                undefined.add(s.name)
            if not isinstance(sh, int) or sh not in names:
                continue
            if s["st_info"]["type"] != "STT_SECTION" and s.name and not s.name.startswith("$"):
                symbols[s.name] = (names[sh], s["st_value"], s["st_size"])
                starts[names[sh]].add(s["st_value"])
                at[(sh, s["st_value"])].append(s.name)
        for rs in elf.iter_sections():
            if not isinstance(rs, RelocationSection):
                continue
            relocated.add(names.get(rs["sh_info"]))
            for r in rs.iter_relocations():
                s = syms[r["r_info_sym"]]
                sh = s["st_shndx"]
                if isinstance(sh, int) and sh in names:
                    starts[names[sh]].add(s["st_value"] + r["r_addend"])
    fn_alias: dict = {}
    for group in at.values():
        own = [int(m.group(1), 16) for m in (re.fullmatch(r"fn_([0-9a-f]{10})", demangled.get(n, n).split("(")[0])
                                             for n in group) if m]
        if len(set(own)) == 1:
            fn_alias.update((n, own[0]) for n in group)
    return Layout(symbols, {k: sorted(v) for k, v in starts.items()}, relocated, fn_alias, frozenset(undefined))


def load(ctx: Context, obj: Path, addr: int):
    """The object laid out for judging the function at `addr`: (LiftObject, its strings the image lacks)."""
    import pcode_emu
    demangled, mangled, named, statics = object_names(ctx, obj, addr)
    img = ctx.orig.img
    base = pcode_emu.BASE
    refs = original_refs(ctx.orig.function(addr), addr)
    missing: list[str] = []
    blobs: dict[str, bytes] = {}

    def resolve(name: str):
        hit = named(name)
        return hit if hit is not None else statics.get(mangled.get(name, name))

    layout = object_layout(obj, demangled)
    rodata = (base + img.rodata[0], base + img.rodata[1])
    by_name: list = []

    def claimed() -> set:
        # (the addresses the object's undefined symbols resolve to, once: an empty string it names, g_empty_text)
        if not by_name:
            by_name.append({resolve(n) for n in layout.undefined} - {None})
        return by_name[0]

    def readonly(section) -> bool:
        # (read-only data whose bytes are all in the object: no relocation fills any of them)
        return not section["sh_flags"] & 5 and section.name not in layout.relocated

    def anchor(name, section, offset, kind):
        if name is None:
            blob = blobs.setdefault(section.name, section.data())
            if section.name.startswith(".rodata.str"):
                # A string literal of any character width (`.rodata.str<w>.<align>`: UTF-16 and UTF-32 too):
                # the place the original function itself points at, when it has one, else the same text
                # anywhere in the original's read-only data.
                text = string_at(blob, offset, max(section["sh_entsize"], 1))
                unit = max(section["sh_entsize"], 1)
                lits = frozenset(s + b"\0" for s in blob.split(b"\0")[:-1]) if unit == 1 else frozenset()
                at = original_place(text, refs, img.data, base, rodata, unit, claimed, lits)
                if at is None:
                    missing.append(text.decode("latin-1", errors="replace").rstrip("\0"))
                    return False
                return at
            if not readonly(section):
                return None
            # Unnamed read-only data (a `static const` local or a constant Clang placed in .rodata, a constant
            # pool, a jump table): the original's own copy when the original function points at the same bytes,
            # else the object's (a value, not an address, unless the pointer escapes).
            return original_place(blob[offset:layout.next_start(section.name, offset, len(blob))], refs,
                                  img.data, base)
        there = ctx.address_of(name, demangled.get(name, name))
        if there is None:
            there = special_address(name, demangled.get(name, name), obj)
        if there is None:
            there = statics.get(name)  # a function-local static, at the original's (pair_statics)
        if there is None and kind == "STT_FUNC":
            # A function the object defines under its own name beside an fn_<addr> alias of it (a sort
            # instance with `fn_X = alias ...` or `.set fn_X, ...`): the address the alias names.
            there = layout.fn_alias.get(name)
        if kind == "STT_FUNC":
            return there + offset if there is not None else False
        if section["sh_flags"] & 1 or name.startswith(("_ZTV", "_ZTI", "_ZTS", "_ZGV")):
            return there + offset if there is not None else False  # state or identity: must be the original's
        if name in layout.symbols and readonly(section):
            # Read-only named data (a switch's table, a constant array): the original's own copy when the original
            # function points at the same bytes, else the object's.
            _, value, size = layout.symbols[name]
            blob = blobs.setdefault(section.name, section.data())
            return original_place(blob[value + offset:value + max(size, offset + 1)], refs, img.data, base)
        return None

    def defined_special(sym: str) -> int | None:
        hit = special_address(sym, demangled.get(sym, sym), obj)
        if hit is not None:
            SPECIAL_DEFS.add((obj, hit))
            return hit
        # A function defined under its data/functions/ name (a class template's member, ValueOps<T>::...).
        return ctx.address_of(sym, demangled.get(sym, sym))

    return pcode_emu.load_object(str(obj), resolve, demangled, anchor=anchor, address_of=defined_special,
                                 helpers=True), missing


def helper_ranges(lo, start: int, size: int) -> dict[str, tuple[int, int]]:
    """{name: (start, size)} of the object's own functions the function at [start, start + size) runs in place
    (pcode_emu.load_object's helper_calls), and those they run, transitively."""
    out: dict[str, tuple[int, int]] = {}
    todo = [(start, size)]
    while todo:
        s, n = todo.pop()
        for p, (hs, hn, name) in lo.helper_calls.items():
            if s <= p < s + n and name not in out:
                out[name] = (hs, hn)
                todo.append((hs, hn))
    return out


def original_branch_targets(code: bytes, address: int) -> set[int]:
    """The targets of the original function's direct calls and branches that leave it (bl, and b to outside)."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    out = set()
    for i in cs.disasm(code, address):
        if i.mnemonic in ("bl", "b") and i.op_str.startswith("#"):
            t = int(i.op_str[1:], 16)
            if not address <= t < address + len(code):
                out.add(t)
    return out


def helper_verdict(lo, orig_code: bytes, a: int) -> str | None:
    """None when the function at `a` runs no helper of its object's own (helper_ranges), or when running them
    in place is sound; else the detail of an `inconclusive`. Sound means: nothing in a helper is unresolved (the
    caller only checks the function's own range), and every function the original calls or branches to directly
    is one our function or a helper also names, so that no helper stands where the original calls an
    out-of-line copy of its own (a call the run would never make: a `fail` that is the harness's)."""
    start, size = lo.functions[a]
    ranges = helper_ranges(lo, start, size)
    if not ranges:
        return None
    for name, (s, n) in ranges.items():
        bad = [x for p, xs in lo.unresolved.items() if s <= p < s + n for x in xs]
        if bad:
            return f"unresolved {bad[0]} (in {name}, which ours runs where the original has no call)"
    back = {s: orig for orig, (s, _) in lo.functions.items()}
    starts = {s for s, _ in ranges.values()}
    spans = [(start, size)] + list(ranges.values())
    ours = {back.get(v, v) for p, v in lo.branch.items()
            if any(s <= p < s + n for s, n in spans) and v not in starts and not start <= v < start + size}
    ours |= {a} & {back.get(v) for p, v in lo.branch.items() if v == start}
    missing = sorted(original_branch_targets(orig_code, a) - ours)
    if missing:
        names = ", ".join(sorted(ranges))
        return f"{names} (defined here, no address in the original) runs in place, but the original calls " \
               f"{missing[0]:#x}, which ours never names"
    return None


def words_of(ctx: Context, pairs) -> set[int]:
    """Every instruction word the original and our versions of these functions hold (for the P-code cache)."""
    import pcode_emu
    words: set[int] = set()
    for a, obj in pairs:
        lo, _ = load(ctx, obj, a)
        if a in lo.functions:
            start, size = lo.functions[a]
            for s, n in [(start, size)] + list(helper_ranges(lo, start, size).values()):
                words |= {pcode_emu._word(lo, x) for x in range(s, s + n, 4)}
        code = ctx.orig.function(a)
        words |= {int.from_bytes(code[i:i + 4], "little") for i in range(0, len(code), 4)}
    return words


def strict_same_arg(u, v, frame=None):
    """pcode_emu.same_arg without its tolerance for a stack object's padding: every byte both versions
    wrote counts, except a word that is a stack address in both (the frames are laid out alike, not at
    the same place), and a byte the original's run stored from an undefined value (pcode_emu.Machine.stackref's
    `undef`: its code read a save slot or an unwritten stack byte, an index from a made-up count run past a
    local), which compare() skips in memory too: it holds no value the original's behaviour defines. Only the
    original's (`u`): a byte our build stores from an undefined value where the original's is defined still
    differs. The object is compared to where it ends in the original's frame (stackref's extent: the next frame
    address the original's code forms, a save slot or the frame record), or at either frame's save slots: past
    it the original holds another local, which the callee is not given (before 2026-12-02 the comparison ran on
    to the save slots, so a neighbouring local whose address the function takes later was compared, written at
    other times by the two versions). The original's end, as the out-parameter fills take it in both runs (the
    guide): where our frame places another local inside the original's object, that is a difference, not a
    shorter object. Nor (rule D, 2026-12-02) a byte the original's run has not stored since the entry, by its code
    or a modelled callee given a pointer (stackref's `unset`, the original's): a leftover of the stack, which the
    two frames need not share (an object passed to its constructor). A byte the original has set and ours has not
    still differs."""
    import pcode_emu
    if isinstance(u, tuple) and isinstance(v, tuple) and len(u) > 4 and len(v) > 4:
        a, b = u[1], v[1]
        n = min(len(a), len(b), u[2], u[4], v[4])
        undef = u[5] if len(u) > 5 else frozenset()
        unset = u[6] if len(u) > 6 else frozenset()
        j = 0
        while j < n:
            if j in undef:
                j += 1
                continue
            if j in unset:
                if a[j] != b[j]:
                    pcode_emu._RELAXING.add("D")   # (the comparison needed rule D: pcode_emu.compare)
                j += 1
                continue
            if j + 8 <= n and None not in a[j:j + 8] and None not in b[j:j + 8]:
                wa = int.from_bytes(bytes(a[j:j + 8]), "little")
                wb = int.from_bytes(bytes(b[j:j + 8]), "little")
                if pcode_emu.STACK_LO <= wa < pcode_emu.ENTRY_SP and pcode_emu.STACK_LO <= wb < pcode_emu.ENTRY_SP:
                    j += 8
                    continue
            if a[j] != b[j]:
                return False
            j += 1
        return True
    return _LOOSE(u, v, pcode_emu.ENTRY_SP if frame is None else frame)


_LOOSE = None


MORE_INPUTS = True       # (a test, or a comparison with the oracle's inputs alone, turns it off)
SYSTEMATIC = (0, 1, 2)   # the values the systematic inputs set each thing to
SYS_FLOATS = (0.0, 1.0, -1.0)
SYS_WORDS = 16           # of the memory words a run read, the first
SYS_CALLS = 8            # of the calls a run made, the first
SYS_READ = 32            # of the words a run read, the first: their values, for the other words
SYS_FRONTIER = 4         # runs each round starts from
SYS_ROUNDS = 2
# When those leave an instruction or a branch outcome unreached: once more, wider (2026-11-14).
WIDE_WORDS, WIDE_ROUNDS, WIDE_FRONTIER = 48, 3, 8
JUMP_TABLE_MAX = 64      # a jump table's bound up to which every index is tried
SYS_COMPARES = 16        # of the register compares a run made (pcode_emu Machine.compares), the first


def jump_table_bounds(code: bytes) -> list[int]:
    """The bounds of the function's jump tables: `cmp wN, #K` directly followed by `b.hi` or `b.hs` (the
    unsigned bounds check), with an indirect `br` within the next 12 instructions. Every index from 0 to K is
    then worth a try (the systematic values alone miss the middle cases of a switch); bounds over
    JUMP_TABLE_MAX are left to the other values."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    insns = list(cs.disasm(code, 0))
    out: list[int] = []
    for i, x in enumerate(insns[:-1]):
        if x.mnemonic != "cmp" or insns[i + 1].mnemonic not in ("b.hi", "b.hs"):
            continue
        imm = [op.imm for op in x.operands if op.type == capstone.arm64_const.ARM64_OP_IMM]
        if not imm or not 0 <= imm[0] <= JUMP_TABLE_MAX:
            continue
        if any(y.mnemonic == "br" for y in insns[i + 2:i + 14]) and imm[0] not in out:
            out.append(imm[0])
    return out


def equal_variants(compares, words, held, inside, limit: int = SYS_COMPARES) -> list[tuple[int, int]]:
    """(word, value) overrides that make a register compare of the function see two equal values: for each of
    the first `limit` compares `(address, x, y)` at an address `inside` the function with x != y, each word
    (of `words`, the mutable ones a run read) whose value as `held(word)` is one side, set to the other side.
    A pointer-equality test (`p == q`, `p == &pool->empty`) compares two things the function loaded or
    computed; random and systematic values almost never make them equal, and the other side need not be a
    value any word held (an address plus a constant)."""
    out: list[tuple[int, int]] = []
    seen: set = set()
    for pc, x, y in [c for c in compares if inside(c[0])][:limit]:
        if x == y:
            continue
        mask = (1 << 32) - 1 if max(x, y) < 1 << 32 else (1 << 64) - 1
        for w in words:
            v = held(w) & mask
            for want, other in ((x, y), (y, x)):
                if v == want and (w, other) not in seen:
                    seen.add((w, other))
                    out.append((w, other))
    return out


# --- inputs aimed at the branches still one way (2026-12-01) -------------------------------------------
# Of the week's inconclusive verdicts to 2026-12-01, 212 of 322 were coverage, most of them a branch on a
# float (no float went into memory or came back from a call: every call's f32 result was n + 0.5, never 0 or
# below), a compare whose side sits in the other half of the word read (equal_variants sets the whole word
# from where it was first read), a crash past which the sweep never repaired, or a word the function stored
# and loads again after a call (only a callee can change it). Each kind below is a set of inputs made from
# what a run compared, read and crashed on; EXTRA_ROUNDS more rounds of them, from the runs the round before
# kept, before the verdict. The bar stays where it was: every instruction and both ways of every branch.

EXTRA_ROUNDS = 4         # rounds of targeted inputs after the sweeps, while one finds something new
TARGET_RUNS = 8          # runs each targeted round starts from (the newest kept)
TARGET_LIMIT = 96        # inputs a run's compares give, at most
REPAIR_TRIES = 24        # inputs a crashed run gets towards a valid pointer, at most
RELOAD_WORDS = 16        # of the words a run loaded again after a call, the first
TARGET_CALLS = 16        # of a run's calls, the first, whose x0 is tried as 0 and 1


def neighbours(value: int, size: int, floating: bool) -> list[int]:
    """The values a compare's side is set to, to make it equal to `value` and to step just past it either
    way: value, then (a float) the next float up and down, or (an integer) value + 1 and - 1, in `size` bytes."""
    import math
    import pcode_emu
    mask = (1 << 8 * size) - 1
    if not floating:
        return list(dict.fromkeys(v & mask for v in (value, value + 1, value - 1)))
    f = pcode_emu.f_from(value & mask, size)
    if math.isnan(f):
        return [value & mask]
    step = pcode_emu.nextafterf if size == 4 else math.nextafter
    return list(dict.fromkeys([value & mask] + [pcode_emu.f_to(step(f, d), size) & mask
                                                for d in (math.inf, -math.inf)]))


def whole_word(base, w: int) -> int:
    """The 8 bytes at w as a finished run's input held them (port_lift.held without the shift), 0 when they
    cannot be read."""
    import pcode_emu
    try:
        return base.peek(w, 8)
    except (pcode_emu.Fault, pcode_emu.Inconclusive):
        return 0


def compared(base, inside, aim=frozenset()) -> list[tuple[int, int, int, bool]]:
    """(x, y, size, floating) of each compare a run made inside the function, once each: `cmp` of two
    registers (Machine.compares, 32 or 64 bits as the run saw them) and `fcmp`/`fccmp` (Machine.fcompares).
    Those at an address of `aim` (the compares that decide a branch still one way: feeding()) come first."""
    out = []
    for pc, x, y in getattr(base, "compares", ()):
        if inside(pc):
            out.append((pc not in aim, x, y, 8 if max(x, y) >= 1 << 32 else 4, False))
    for pc, x, y, size in getattr(base, "fcompares", ()):
        if inside(pc):
            out.append((pc not in aim, x, y, size, True))
    out.sort(key=lambda c: c[0])
    return list(dict.fromkeys(c[1:] for c in out))[:SYS_COMPARES * 2]


def feeding(code: bytes, address: int) -> dict[int, list[int]]:
    """{conditional branch: the compares before it in its block} (cmp, cmn, tst, ccmp, fcmp, fccmp and the
    like, and subs, adds and ands, which set the flags as they keep their result, from the block's start or the
    last flag-setting compare chain): what decides which way it goes."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    out: dict[int, list[int]] = {}
    block: list[int] = []
    for i in cs.disasm(code, address):
        m = i.mnemonic
        if m.startswith(("cmp", "cmn", "tst", "ccmp", "ccmn", "fcmp", "fccmp")) or m in ("subs", "adds", "ands"):
            block.append(i.address)
        elif m.startswith("b.") or m in ("cbz", "cbnz", "tbz", "tbnz"):
            out[i.address] = list(block)
            block = []
        elif m in ("b", "br", "ret", "bl", "blr"):
            block = []
    return out


def placed_variants(sides, words, word, limit: int = TARGET_LIMIT) -> list[tuple[int, int]]:
    """(word, its new value) inputs that make a compare's side equal to the other side or step just past it
    (neighbours): for each (x, y, size, floating) of `sides`, each word of `words` that holds x (or y) at an
    offset of the word aligned to `size` (`word(w)`: the whole 8 bytes as the run read them), with those
    bytes set and the rest of the word left as it was. A float in the high half of a word, or a field read
    after its neighbour, is found where equal_variants (from the word's first read on) misses it."""
    out: list[tuple[int, int]] = []
    seen: set = set()
    for x, y, size, floating in sides:
        mask = (1 << 8 * size) - 1
        for w in words:
            full = word(w)
            for off in range(0, 9 - size, size):
                v = (full >> 8 * off) & mask
                for want, other in ((x & mask, y & mask), (y & mask, x & mask)):
                    if v != want:
                        continue
                    for t in neighbours(other, size, floating):
                        new = (full & ~(mask << 8 * off)) | (t << 8 * off)
                        if new != full and (w, new) not in seen:
                            seen.add((w, new))
                            out.append((w, new))
                            if len(out) >= limit:
                                return out
    return out


def result_variants(sides, results: list[int], fresults: list[int], outs=()) -> list[tuple[tuple, int]]:
    """(override key, value) inputs that set what a call gave back to the other side of a compare (or just
    past it) where the run compared it: ("c", n) for x0 (`results`, each call's x0 in order), ("f", n) for the
    f32 in s0 (`fresults`) and ("o", key) for an out-parameter word (`outs`: Machine.out_words, (key, word))."""
    out: list[tuple[tuple, int]] = []
    seen: set = set()
    ints = [(("c", n), r) for n, r in enumerate(results, 1)] + [(("o", k), r) for k, r in outs]
    fls = [(("f", n), r) for n, r in enumerate(fresults, 1)]
    for x, y, size, floating in sides:
        mask = (1 << 8 * size) - 1
        for key, r in (fls if floating else ints):
            for want, other in ((x & mask, y & mask), (y & mask, x & mask)):
                if (r & mask) != want:
                    continue
                for t in neighbours(other, size, floating):
                    if key[0] == "o":
                        t |= r & ~mask & 0xFFFFFFFFFFFFFFFF   # (the rest of the word as it was)
                    if t != r and (key, t) not in seen:
                        seen.add((key, t))
                        out.append((key, t))
    return out


# --- operands placed where an input holds them (2026-12-11, #1183) ------------------------------------------
# The survey of the drafts' `--any-kind` verdicts (#1183) found the input search blind to two kinds of compare that
# decide a branch: those Machine.compares does not record (an immediate: `cmp w9, #2` where w9 is a byte of an
# argument, `(a >> 24) == 2`, or a switch's bounds check on such a byte; a `ccmp`: `r != nullptr && r == this`, a
# call's result against a register), and a side held in an input at a byte offset that is not a multiple of the
# compare's width (placed_variants looks only there, and only in memory words, never in an argument register or a
# call's result). Here every integer compare a run made (Machine.compares and Machine.ocompares, pcode_emu.
# int_compare) gives inputs: wherever an argument register, a memory word the run read, a call's x0 or an
# out-parameter word holds one side's bytes, at any byte offset, those bytes set to the other side and one past it
# either way; for a switch's bounds check, to every index of the table. A side computed from an input by more than a
# small add (`now - due` against a window, a count less one) is found by moving each input by one: where a compare
# deciding a one-way branch moved by one with it and its other side did not, the input is set so the two meet
# (linear_variants). The phase runs only after the earlier inputs were all compared and agreed, for a function whose
# original they leave without full coverage (later_inputs(), coverage_incomplete()): no function they covered gets an
# input more, and its inputs, compared on their own after the others (compare_added()), can add a `fail` but never
# take one away. Its inputs are inputs like any other: compared on both versions, with their callee-write twins
# (hardened_rounds again), and the bar stays where it was, every instruction and both ways of every branch over the
# inputs compared. A function's mutants (and the function judged again after them) run the inputs the phase found
# for it (OPERAND_INPUTS) instead of searching again: the inputs are the original's, the same for every mutant.

OPERANDS = True          # (a test, or a comparison with the earlier phases alone, turns it off)
OPERAND_ROUNDS = 4       # rounds, while one keeps a run
OPERAND_RUNS = 8         # runs each round starts from: those that made a compare deciding a branch still one way first
OPERAND_LIMIT = 128      # inputs one run gives, at most
OPERAND_SHARE = 0.5      # of the function's budget, the phase's own time (the earlier phases spent the budget)
OPERAND_DELTAS = (1, -1, 2, -2)   # how far an input's bytes may be from a side they are taken to compute
OPERAND_WORDS = 256      # of the words a run read, the first that may hold a side
OPERAND_PROBES = 64      # inputs of one run moved a step, to find a side that moves with an input (linear_variants)


def jump_table_checks(code: bytes, address: int) -> dict[int, int]:
    """{address of a `cmp wN, #K` that bounds a switch's index: K}, as jump_table_bounds() finds them (a bounds check
    `b.hi`/`b.hs` directly after, an indirect `br` within the next 12 instructions, K at most JUMP_TABLE_MAX)."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    insns = list(cs.disasm(code, address))
    out: dict[int, int] = {}
    for i, x in enumerate(insns[:-1]):
        if x.mnemonic != "cmp" or insns[i + 1].mnemonic not in ("b.hi", "b.hs"):
            continue
        imm = [op.imm for op in x.operands if op.type == capstone.arm64_const.ARM64_OP_IMM]
        if imm and 0 <= imm[0] <= JUMP_TABLE_MAX and any(y.mnemonic == "br" for y in insns[i + 2:i + 14]):
            out[x.address] = imm[0]
    return out


def _width(*values: int) -> int:
    """The fewest bytes of 1, 2, 4 and 8 that hold every value."""
    top = max(values)
    return next(n for n in (1, 2, 4, 8) if top < 1 << 8 * n)


def operand_sides(base, inside, aim=frozenset(), tables=None, part: bool | None = None) \
        -> list[tuple[int, int, int, tuple, bool]]:
    """(x, y, size, targets, floating) of each compare a run made inside the function, once each: Machine.compares
    (two registers), Machine.ocompares (an immediate, a shifted or extended register, ccmp, ccmn, and the register
    cbz, cbnz, tbz and tbnz test) and Machine.fcompares (fcmp, fccmp). `targets`: the values the compared side is
    set to, () for the other side and one past it either way (neighbours), every index from 0 to K for a switch's
    bounds check (`tables`, jump_table_checks()). Those at an address of `aim` come first; `part` True keeps only
    those, False only the others."""
    tables = tables or {}
    out = []
    for pc, x, y in getattr(base, "compares", ()):
        if inside(pc):
            out.append((pc not in aim, x, y, 8 if max(x, y) >= 1 << 32 else 4, (), False))
    for pc, x, y, size in getattr(base, "ocompares", ()):
        if inside(pc):
            out.append((pc not in aim, x, y, size, tuple(range(tables[pc] + 1)) if pc in tables else (), False))
    for pc, x, y, size in getattr(base, "fcompares", ()):
        if inside(pc):
            out.append((pc not in aim, x, y, size, (), True))
    out.sort(key=lambda c: c[0])
    if part is not None:
        out = [c for c in out if c[0] != part]
    return list(dict.fromkeys(c[1:] for c in out))


def operand_variants(sides, sources, limit: int = OPERAND_LIMIT) -> list[tuple[tuple, int]]:
    """(override key, value) inputs that set one side of a compare to the other (or just past it, or, with
    `targets`, to each target) where an input holds it: for each (x, y, size, targets[, floating]) of `sides` and
    each (key, value) of `sources` (64-bit values: an argument register's, a memory word's 8 bytes, a call's x0 or
    f32, an out-parameter word), every byte offset at which the value's bytes, as wide as the two sides need
    (_width), hold x (or y), with those bytes set and the rest of the value left as it was. A float side is matched
    whole (its size), at offsets a multiple of its size, and set to the other side and the next float either way.
    A side of 0 matches at the lowest offset only (zero bytes are everywhere), after the others. At most `limit`, in
    the order of `sides`."""
    out: list[tuple[tuple, int]] = []
    seen: set = set()
    full = (1 << 64) - 1
    # (passes: exact bytes; then bytes OPERAND_DELTAS off, a side computed from the input by a small add or
    # subtract, `switch (a >> 24)` compiled as `(a >> 24) - 1` against the table's bound, set off by as much; then a
    # side of 0, at the lowest offset alone)
    for deltas, zero_pass in (((0,), False), (OPERAND_DELTAS, False), ((0,), True)):
        for side in sides:
            x, y, size, targets, floating = (*side, False)[:5]
            if floating and deltas != (0,):
                continue
            smask = (1 << 8 * size) - 1
            x, y = x & smask, y & smask
            if x == y and not targets:
                continue
            for want, other in ((x, y), (y, x)):
                if (want == 0) != zero_pass:
                    continue
                values = targets if targets and want == x else ()
                n = size if floating else min(_width(want, other, *values, *[abs(d) for d in deltas]), size)
                mask = (1 << 8 * n) - 1
                news = list(values) or neighbours(other, n, floating)
                for d in deltas:
                    pattern = (want + d) & mask
                    if d and not pattern:
                        continue
                    for key, s in sources:
                        for off in (range(0, 9 - n, n if floating else 1) if pattern else (0,)):
                            if (s >> 8 * off) & mask != pattern:
                                continue
                            for t in news:
                                v = (s & ~(mask << 8 * off) & full) | (((t + d) & mask) << 8 * off)
                                if v != s and (key, v) not in seen:
                                    seen.add((key, v))
                                    out.append((key, v))
                                    if len(out) >= limit:
                                        return out
    return out


# --- the word a compared side was loaded from (2026-12-15, #1183) ---------------------------------------------
# After the phases above, the commonest branch left one way in the drafts' survey was a null check or a bit test of a
# value loaded late in a run: a field read through a pointer read through another (cbz x24 after ldr x24, [x24,
# #0x2b8]), a flag byte (ldrb; tbz). operand_variants finds a side by its bytes in the inputs, so a side of zero
# (the pointer was null: both sides of `cbz` are 0, and it skips a compare of equal sides) is never flipped, and a
# side whose bytes many inputs hold spends the limit on the wrong ones. The emulator now says where such a side came
# from (pcode_emu Machine.side_loads: the input that set the bytes its register was loaded from, when it still holds
# that load's value, directly or through a spill to the stack: the input's word, what the call before the load leaves
# there, or an out-parameter word a modelled call filled), and that input is set so the side is the other side and
# one past it either way; for a side that equals the other (a null pointer, `x == y`), also a valid object's address
# and all ones. Only inputs: the bar for a verdict stays every instruction and both ways of every branch, over the
# inputs compared.

LOAD_VARIANTS = True     # (a test, or a comparison with the phase without them, turns it off)
LOAD_RUNS = 32           # runs each round takes these inputs from, at most (the newest that loaded such a side)
LOAD_ROUNDS = 8          # their rounds after each round of the operand phase's other inputs, while one keeps a run
LOAD_SHARE = 0.5         # of the phase's time left at a round's start, kept from its other inputs for these rounds


def load_variants(base, inside, aim, tables, held, pointer: int, mutable=lambda w: True,
                  limit: int = OPERAND_LIMIT) -> list[tuple[tuple, int]]:
    """(override key, value) inputs that set the word a compare's side was loaded from (Machine.side_loads) so the
    side becomes the other side, one past it either way, or (a switch's bounds check, `tables`) each index; a side
    equal to the other (a null check of a null pointer) also to `pointer` (a valid object's address, for an 8-byte
    side) and all ones. Only compares at an address of `aim` (those that decide a branch still one way, the branch
    itself for cbz, cbnz, tbz and tbnz) and inside the function. The key is the run's (Machine.input_at): ("m",
    word) for the input's word, ("w", (calls, word)) for what the call before the load leaves there, ("o", (call,
    argument, offset)) for an out-parameter word a modelled call filled; a "m" or "w" word not `mutable` is left alone.
    `held(key)`: the 8 bytes the key sets now (the input's, or the run's)."""
    lists = {"c": getattr(base, "compares", ()), "o": getattr(base, "ocompares", ()),
             "f": getattr(base, "fcompares", ())}
    out: list[tuple[tuple, int]] = []
    seen: set = set()
    for (kind, i, side), (key, off, n) in getattr(base, "side_loads", {}).items():
        entry = lists[kind][i] if i < len(lists[kind]) else None
        if entry is None or entry[0] not in aim or not inside(entry[0]):
            continue
        pc, x, y = entry[:3]
        floating = kind == "f"
        size = entry[3] if kind != "c" else 8 if max(x, y) >= 1 << 32 else 4
        if floating and n != size:
            continue
        mine, other = (x, y) if side == 0 else (y, x)
        if key[0] in ("m", "w") and not mutable(key[1] if key[0] == "m" else key[1][1]):
            continue
        mask = (1 << 8 * n) - 1
        if kind == "o" and pc in tables:
            targets = list(range(tables[pc] + 1))
        else:
            targets = neighbours(other, n, floating)
            if not floating and mine & mask == other & mask:
                targets += ([pointer] if n == 8 else []) + [mask]
        full = held(key)
        for t in targets:
            v = (full & ~(mask << 8 * off)) | ((t & mask) << 8 * off)
            if v != full and (key, v) not in seen:
                seen.add((key, v))
                out.append((key, v))
                if len(out) >= limit:
                    return out
    return out


def input_word(m, w: int) -> int:
    """The 8 bytes at w of a machine not yet run (the input, its overrides included), 0 when they cannot be read."""
    import pcode_emu
    try:
        return m.peek(w, 8)
    except (pcode_emu.Fault, pcode_emu.Inconclusive):
        return 0


def first_sides(run, pcs) -> dict[int, tuple[int, int, int]]:
    """{pc: (x, y, size)} of the first integer compare a run made at each address of `pcs` (Machine.compares and
    Machine.ocompares)."""
    out: dict[int, tuple[int, int, int]] = {}
    for pc, x, y in getattr(run, "compares", ()):
        if pc in pcs and pc not in out:
            out[pc] = (x, y, 8 if max(x, y) >= 1 << 32 else 4)
    for pc, x, y, size in getattr(run, "ocompares", ()):
        if pc in pcs and pc not in out:
            out[pc] = (x, y, size)
    return out


def solve_step(step: int, gap: int, bits: int) -> int | None:
    """The d, nearest zero, with step * d = gap modulo 2**bits; None when there is none (or step is 0)."""
    mod = 1 << bits
    step, gap = step % mod, gap % mod
    if not step:
        return None
    s = (step & -step).bit_length() - 1        # step = 2**s * an odd number
    if gap & ((1 << s) - 1):
        return None
    m = mod >> s
    d = ((gap >> s) * pow(step >> s, -1, m)) % m if m > 1 else 0
    return d - m if d > m // 2 else d


def linear_variants(before: dict, after: dict, value: int, delta: int = 1) -> list[int]:
    """Values for an input that held `value` in the run that gave `before` and `value + delta` in the run that gave
    `after` ({pc: (x, y, size)}, first_sides()): where a compare's one side moved (by any step: a count, `now -
    due`, `n - 1`, an index times its element's size) and the other did not, the side is taken to follow the input
    in steps of that size, and the input is moved by as many deltas as bring the side to the other and one past it
    either way (solve_step; none where the steps cannot land there). Only an input, never a verdict: a guess that is
    wrong is one more input compared."""
    out: list[int] = []
    full = (1 << 64) - 1
    for pc, (x, y, size) in before.items():
        if pc not in after:
            continue
        x2, y2, size2 = after[pc]
        if size2 != size:
            continue
        for (p, q, p2, q2) in ((x, y, x2, y2), (y, x, y2, x2)):
            if q2 != q:
                continue
            for t in neighbours(q, size, False):
                d = solve_step(p2 - p, t - p, 8 * size)
                if d is not None:
                    out.append((value + d * delta) & full)
    return list(dict.fromkeys(v for v in out if v != value))


# address -> ([(seed, overrides)] the later phases added, the alias stats they left) (later_inputs: carried to the
# function's mutants and to its second judgement, as EXTRA is, instead of a search for each)
OPERAND_INPUTS: dict[int, tuple] = {}


def compare_added(oracle, a: int, lo, ret, agreed: list, soft, differs: list, before: int):
    """Compare the original's runs for `a` past its first `before` (the inputs a later phase added) on their own,
    after the earlier ones agreed: (verdict, detail) on a `fail` or on a bound-only skip (R2-21: one such input
    leaves the function inconclusive), else None, with the agreed runs added to `agreed`. On their own, so that they
    can add a `fail` and never take one away: Oracle.check takes a cut-off input again at 8x the limits only when
    no agreement among the inputs it compares ended without a fault."""
    import pcode_emu
    runs = oracle.originals(a)
    if len(runs) <= before:
        return None
    more: list = []
    oracle.orig_runs[a] = runs[before:]
    try:
        with void_compared(soft, differs):
            v, d, _, _ = oracle.check(a, lo, ret, more)
    finally:
        oracle.orig_runs[a] = runs
    if v == "fail" or (v == "inconclusive" and d.startswith(pcode_emu.BOUND_ONLY)):
        return v, d
    agreed.extend(more)
    return None


def compare_inputs(code: bytes, oracle, a: int, lo, ret, agreed: list, soft, differs: list, budget: float):
    """judge()'s comparison: every input the oracle holds for `a` compared (Oracle.check), and then, only when
    they all agreed and coverage alone keeps the verdict from a pass (coverage_verdict), the later phases
    (later_inputs). (2026-12-11, #1183, review of #1210: inputs added before the comparison could take a `fail`
    away, since Oracle.check takes cut-off inputs again at 8x the limits only when no agreement ended without a
    fault; compared apart, after, they can add a `fail` and never take one away.)"""
    with void_compared(soft, differs):
        v, d, _, _ = oracle.check(a, lo, ret, agreed)
    if v == "pass" and not differs and coverage_verdict(code, a, agreed, d, ALIAS_STATS.get(a))[0] != "pass":
        v, d = later_inputs(oracle, a, lo, ret, agreed, soft, differs, budget, v, d)
    return v, d


def later_inputs(oracle, a: int, lo, ret, agreed: list, soft, differs: list, budget: float, v: str, d: str):
    """judge(), once every earlier input was compared and agreed and coverage alone keeps the verdict from a pass:
    the operand phase (operand_rounds, where an instruction is unrun or a branch one way), their callee-write and
    alias twins, and a base whose trace was cut traced again (longer_trace); each set of added inputs compared on
    its own after (compare_added). For a function judged before (its mutants, and the function judged again after
    them) the inputs those phases added then and the alias stats they left (OPERAND_INPUTS) instead of a search:
    the inputs are the original's, the same for each. Returns (verdict, detail): a `fail` or a bound-only
    `inconclusive` the added inputs gave, else `v`, `d` as they were, with `agreed` grown. A phase that stops on
    an exception changes nothing (the alias stats as they were): the verdict stays the one the earlier inputs
    reached."""
    import pcode_emu
    import port_lift
    saved = ALIAS_STATS.get(a)
    runs = oracle.originals(a)
    first = len(runs)
    try:
        if a in OPERAND_INPUTS:
            # (a mutant, or the function judged again: the inputs the phases added for it, and the alias stats
            # they left, without a search; every one of them compared as before)
            inputs, stats = OPERAND_INPUTS[a]
            for seed, ovr in inputs:
                try:
                    runs.append((seed, ovr, oracle.run_original(a, seed, ovr)))
                except pcode_emu.Inconclusive:
                    continue
            if stats is not None:
                ALIAS_STATS[a] = stats
            return compare_added(oracle, a, lo, ret, agreed, soft, differs, first) or (v, d)
        found = None
        if MORE_INPUTS and OPERANDS and coverage_incomplete(oracle, a):
            deadline = oracle.deadline
            oracle.deadline = port_lift._clock() + OPERAND_SHARE * budget
            try:
                if operand_rounds(oracle, a):
                    hardened_rounds(oracle, a)
            finally:
                oracle.deadline = deadline
            found = compare_added(oracle, a, lo, ret, agreed, soft, differs, first)
            saved = ALIAS_STATS.get(a)
        stats = ALIAS_STATS.get(a)
        if not found and WHOLE_TRACE and stats and not stats[3]:
            before = len(runs)
            if hardened_rounds(oracle, a, WHOLE_TRACE):
                found = compare_added(oracle, a, lo, ret, agreed, soft, differs, before)
        OPERAND_INPUTS[a] = ([(seed, ovr) for seed, ovr, _ in runs[first:]], ALIAS_STATS.get(a))
        return found or (v, d)
    except Exception:  # (the emulator on an instruction or a state it does not model, in a later phase)
        if saved is None:
            ALIAS_STATS.pop(a, None)
        else:
            ALIAS_STATS[a] = saved
        return v, d


def coverage_incomplete(oracle, a: int) -> bool:
    """Whether the original's runs the oracle holds for `a`, every one of them (compared or not), leave an
    instruction of the function unrun or one of its conditional branches one way: then no verdict can be a pass,
    and only then does the operand phase run (judge())."""
    size = oracle.orig.sizes[a]
    code = oracle.orig.function(a)
    seen: set = set()
    outs: set = set()
    for _, _, m in oracle.originals(a):
        if not isinstance(m, str):
            seen |= m.visited
            outs |= m.outcomes
    seen = {x for x in seen if a <= x < a + size}
    return len(seen) * 4 < size or bool(one_way(conditional_branches(code, a), outs))


def operand_rounds(oracle, a: int) -> int:
    """The operand phase (the section's comment): up to OPERAND_ROUNDS rounds of operand_variants() from
    OPERAND_RUNS runs each, a run kept for an instruction or a branch outcome of the function no run before it
    reached. Stops when every instruction ran and every branch went both ways, or out of time. Returns how many
    runs were added to the oracle's list for `a`."""
    import pcode_emu
    import port_lift
    runs = oracle.originals(a)
    size = oracle.orig.sizes[a]
    code = oracle.orig.function(a)
    own = sorted(conditional_branches(code, a))
    feed = feeding(code, a)
    tables = jump_table_checks(code, a)
    regs, extra = input_registers(oracle.af.facts(a))
    ints = [k for k in [*regs, *extra] if k < 8]
    floats = [k for k in [*regs, *extra] if 100 <= k < 108]
    mutable = mutable_words(oracle)
    state = {"seen": set(), "outs": set(), "added": 0}

    def inside(pc: int) -> bool:
        return a <= pc < a + size
    for _, _, m in runs:
        if not isinstance(m, str):
            state["seen"] |= {x for x in m.visited if inside(x)}
            state["outs"] |= {o for o in m.outcomes if o[0] in own}

    def done() -> bool:
        return len(state["seen"]) * 4 >= size and not one_way(own, state["outs"])

    def unrun(seed, ovr):
        return oracle.machine(seed, inside, oracle.image_word, None, oracle.preset_orig, oracle.dicts.get(a, ()), ovr,
                              False, a)

    def sources(seed, ovr, base, m) -> list[tuple[tuple, int]]:
        out = [(("r", k), ovr.get(("r", k), m.x(k))) for k in ints]
        out += [(("r", k), ovr.get(("r", k), m.reg(pcode_emu.Q0 + pcode_emu.QSTRIDE * (k - 100), 8))) for k in floats]
        out += [(("c", n), r) for n, r in enumerate(list(getattr(base, "results", ()))[:TARGET_CALLS], 1)]
        # (a call's f32 in s0: the emulator's n + 0.5 unless the input set it, as more_inputs' targeted rounds)
        out += [(("f", n), ovr.get(("f", n), pcode_emu.f_to(n + 0.5, 4)))
                for n in range(1, min(getattr(base, "calls", 0), TARGET_CALLS) + 1)]
        # (every word read, up to OPERAND_WORDS, not the sweeps' first few: a pointer read through two others, late
        # in a run, is matched by its value; the value the input gave it, from the machine not yet run, not what
        # the run left there: a field the function writes, a state, holds another value at its end)
        out += [(("m", w), input_word(m, w)) for w in base.read_words[:OPERAND_WORDS] if mutable(w)]
        out += [(("o", k), r) for k, r in getattr(base, "out_words", ())]
        return out

    def frontier(aim: set, fresh: list) -> list:
        # (never a hardened round's input: an alias input changed is no longer one, and would count as one
        # (coverage_verdict); its callee-write twin is made again by hardened_rounds)
        kept = [r for r in runs if not isinstance(r[2], str) and ALIAS not in r[1] and pcode_emu.CLOBBER not in r[1]]
        made = [r for r in reversed(kept) if aim & {c[0] for k in ("compares", "ocompares", "fcompares")
                                                    for c in getattr(r[2], k, ())}]
        return list({id(r[2]): r for r in [*fresh, *made, *reversed(kept)]}.values())[:OPERAND_RUNS]

    def loaded(aim: set, fresh: list) -> list:
        # (the runs a side deciding a one-way branch was loaded in, Machine.side_loads; the same plain inputs only)
        kept = [r for r in runs if not isinstance(r[2], str) and ALIAS not in r[1] and pcode_emu.CLOBBER not in r[1]]
        out = []
        for r in [*fresh, *reversed(kept)]:
            lists = {k[0]: getattr(r[2], k, ()) for k in ("compares", "ocompares", "fcompares")}
            if any(i < len(lists[kind]) and lists[kind][i][0] in aim
                   for kind, i, _ in getattr(r[2], "side_loads", {})):
                out.append(r)
        return list({id(r[2]): r for r in out}.values())[:LOAD_RUNS]
    fresh: list = []
    tried = {(seed, tuple(sorted(ovr.items(), key=repr))) for seed, ovr, _ in runs}

    def attempt(seed, o, found: list):
        """The original's run on this input (None if tried before or inconclusive), kept when it reached more."""
        tag = (seed, tuple(sorted(o.items(), key=repr)))
        if tag in tried:
            return None
        tried.add(tag)
        try:
            m = oracle.run_original(a, seed, o)
        except pcode_emu.Inconclusive:
            return None
        if {x for x in m.visited if inside(x)} - state["seen"] \
                or {o_ for o_ in m.outcomes if o_[0] in own} - state["outs"]:
            runs.append((seed, o, m))
            state["seen"] |= {x for x in m.visited if inside(x)}
            state["outs"] |= {o_ for o_ in m.outcomes if o_[0] in own}
            state["added"] += 1
            found.append((seed, o, m))
        return m

    def stop() -> bool:
        return done() or oracle.out_of_time("operand inputs")

    def aiming() -> set:
        # (a branch still one way, and the compares that decide it: cbz, cbnz, tbz and tbnz test a register themselves)
        left = one_way(own, state["outs"])
        return {c for b in left for c in feed.get(b, ())} | set(left)

    def load_rounds(fresh: list) -> list | None:
        """Up to LOAD_ROUNDS rounds, while one keeps a run: from every run that loaded a side deciding a one-way
        branch (the newest first, up to LOAD_RUNS, those `fresh` or the last round kept before them), the word it was
        loaded from, where the run says it was (load_variants). The runs kept; None out of time or done. (A null
        check of a pointer read late in a run, or of one that was null, no byte pattern finds; these inputs are few,
        so their rounds run to the end: a chain of null checks, each behind the last, is followed to its end.)"""
        kept: list = []
        for _ in range(LOAD_ROUNDS):
            aim, found = aiming(), []
            for seed, ovr, base in loaded(aim, fresh):
                m0, outs = unrun(seed, ovr), dict(getattr(base, "out_words", ()))

                def held(k, m0=m0, ovr=ovr, base=base, outs=outs) -> int:
                    if k in ovr:
                        return ovr[k]
                    return input_word(m0, k[1]) if k[0] == "m" else whole_word(base, k[1][1]) if k[0] == "w" \
                        else outs.get(k[1], 0)
                for key, v in load_variants(base, inside, aim, tables, held, port_lift.repair_object(seed, len(ovr) + 1),
                                            mutable):
                    if stop():
                        return None
                    attempt(seed, {**ovr, key: v}, found)
            if not found:
                break
            kept += found
            fresh = found
        return kept

    def frontier_pass(aim: set, fresh: list, found: list, late) -> None:
        """One round of the inputs from the frontier's runs, until `late()`."""
        for seed, ovr, base in frontier(aim, fresh):
            # (the compares deciding a one-way branch first, then the moved inputs below, then the other compares)
            srcs = sources(seed, ovr, base, unrun(seed, ovr))
            for key, v in operand_variants(operand_sides(base, inside, aim, tables, True), srcs):
                if late():
                    return
                attempt(seed, {**ovr, key: v}, found)
            # (then a side computed from an input by more than a small add: each input moved by one, and where a
            # compare deciding a one-way branch moved with it, the input set to bring it to the other side)
            # (a memory word moved in its high half too: a 32-bit field at its offset 4)
            before = first_sides(base, aim)
            probes = [(key, v, delta) for key, v in srcs for delta in ((1, 1 << 32) if key[0] == "m" else (1,))]
            for key, v, delta in (probes[:OPERAND_PROBES] if before else ()):
                if late():
                    return
                m = attempt(seed, {**ovr, key: (v + delta) & ((1 << 64) - 1)}, found)
                if m is None:
                    continue
                for t in linear_variants(before, first_sides(m, aim), v, delta):
                    if late():
                        return
                    attempt(seed, {**ovr, key: t}, found)
            for key, v in operand_variants(operand_sides(base, inside, aim, tables, False), srcs):
                if late():
                    return
                attempt(seed, {**ovr, key: v}, found)
    for _ in range(OPERAND_ROUNDS):
        if done():
            break
        found: list = []
        # (the load rounds after the other inputs, which leave them LOAD_SHARE of the time left: run first, the runs
        # they kept, whose loaded word was set to null or all ones and so often ended soon after, took the coverage
        # the other inputs would have built on (0x71000fec3c, 2026-12-15: 99% of its instructions without them, 75%
        # so); run only once the others had spent the phase's time, they never ran (0x710008badc, 84% either way,
        # 95% with them first))
        deadline = getattr(oracle, "deadline", None)
        soft = None if deadline is None or not LOAD_VARIANTS else \
            deadline - LOAD_SHARE * max(0.0, deadline - port_lift._clock())

        def late() -> bool:
            return stop() or (soft is not None and port_lift._clock() > soft)
        frontier_pass(aiming(), fresh, found, late)
        if stop():
            return state["added"]
        if LOAD_VARIANTS:
            more = load_rounds([*found, *fresh])
            if more is None:
                return state["added"]
            found += more
        if not found:
            break
        fresh = found
    return state["added"]


# --- the two states of a guarded static (2026-12-05) ------------------------------------------------------
# A guard variable's state was whatever the input's memory held there: a static's construction (the acquire, the
# constructor, the atexit registration, the release) ran or not as the seed's bytes fell, and the systematic sweep
# sets only the first SYS_WORDS (then WIDE_WORDS) words a run reads, so a guard checked late in a large function,
# or reached only behind a targeted input, was seen in one state only. Since pcode_emu.RUNTIME_CALLS models release
# (it sets the guard), a second check of the same guard in one run finds it set, as on the console, and its
# construction path is reached only by an input that clears it again. So: from the first GUARD_BASES runs and,
# after the wide sweep and each targeted round, from up to GUARD_FRONTIER of the runs they kept, inputs with every
# guard the original checks clear, every one set, and each one clear alone; from each of those runs and from the
# all-clear one, each acquire losing the race to another thread (("c", n) = 0: it finds the guard set) and each guard
# clear again after its release (race_inputs); and in every sweep, the same for the guards each frontier run checked
# (flips, inside more_inputs). They are inputs like any other: kept for new coverage, run on both versions, with
# their CLOBBER twins (hardened_rounds); a paired guard sits at the original's address in both (pair_statics).




GUARD_BASES = 2          # of the first runs, those the guard inputs start from
GUARD_FRONTIER = 8       # of the runs a later round (or a later phase: the wide sweep, a targeted round) kept, those
GUARD_ROUNDS = 3         # rounds: the next starts from the runs the last kept, while it kept any
GUARD_SINGLE = 16        # guards cleared one at a time, at most
GUARD_RACES = 64         # acquires of one run that lose the race (and releases undone), at most


def guard_addresses(oracle, a: int, runs=()) -> list[int]:
    """The guard variables of the original function at `a`: the addresses it checks with an acquire load (`ldarb`,
    original_targets: directly or through a GOT slot), then any other its runs read with one or passed to
    __cxa_guard_acquire (pcode_emu.Machine.acquire_loads, guard_log: a guard whose address the straight scan loses,
    an inline helper's), in that order, once each. (Any other place an acquire load reads, an atomic's, is one more
    word set to 0 and 1: an input like any other.)"""
    out: dict[int, None] = {}
    orig = oracle.orig
    got = getattr(orig, "got_slot", None)
    try:
        code = orig.function(a)
        targets = original_targets(code, a, (lambda s: got(s)[0]) if got is not None else (lambda s: None))
    except Exception:  # (a stand-in original without the image's tables: the runs' acquires only)
        targets = []
    for t, _, acquired in targets:
        if acquired:
            out.setdefault(t)
    import pcode_emu
    for r in runs:
        if isinstance(r[2], str):
            continue
        for g in [*getattr(r[2], "acquire_loads", ()), *(g for _, g, _ in getattr(r[2], "guard_log", ()))]:
            if pcode_emu.NULL_PAGE <= g and not pcode_emu.STACK_LO <= g < pcode_emu.STACK_TOP:
                out.setdefault(g)
    return list(out)


def guard_inputs(base, ovr: dict, guards: list[int], mutable) -> list[tuple[dict, bool]]:
    """(overrides, every guard clear) inputs on top of a run's (`base`, its overrides `ovr`): every guard's first
    byte clear, then every one set (to 1), then (with two or more) each one clear alone, up to GUARD_SINGLE. Only the
    guard's byte changes; the rest of its word stays as the run held it (or as `ovr` set it). Guards whose word is
    not `mutable` are left alone."""
    guards = [g for g in guards if mutable(g & ~7)]
    if not guards:
        return []

    def with_byte(o: dict, gs, b: int) -> dict:
        o = dict(o)
        for g in gs:
            w, shift = g & ~7, 8 * (g & 7)
            full = o.get(("m", w), whole_word(base, w))
            o[("m", w)] = (full & ~(0xFF << shift)) | (b << shift)
        return o
    out = [(with_byte(ovr, guards, 0), True), (with_byte(ovr, guards, 1), False)]
    if len(guards) > 1:
        out += [(with_byte(ovr, [g], 0), False) for g in guards[:GUARD_SINGLE]]
    return out


def race_inputs(m, ovr: dict) -> list[dict]:
    """From a run with its guards clear: for each __cxa_guard_acquire it made on a clear guard (its guard_log), the
    same input with that call losing the race (("c", n) = 0); then for each __cxa_guard_release (its release_log),
    the guard's byte clear again after it (("w", (n, word)): what a callee leaves, as the targeted rounds' reloads), so
    that a second check of the same guard later in the run takes its construction path too. Up to GUARD_RACES of
    each."""
    out = [{**ovr, ("c", n): 0} for n, _, byte in getattr(m, "guard_log", ())[:GUARD_RACES]
           if not byte and ("c", n) not in ovr]
    for n, g in getattr(m, "release_log", ())[:GUARD_RACES]:
        w, shift = g & ~7, 8 * (g & 7)
        if ("w", (n, w)) not in ovr:
            full = ovr.get(("m", w), whole_word(m, w))
            out.append({**ovr, ("w", (n, w)): full & ~(0xFF << shift)})
    return out


def more_inputs(oracle, a: int) -> int:
    """Systematic inputs on top of the oracle's; returns how many runs were added to its list for `a`.

    Past its first seeds the oracle's search is a random walk (one input and one value per try, a few dozen
    tries) that keeps a run only for a new instruction. That misses what full coverage most often lacks: the
    null argument (`cbz x0`), the count that reaches zero, the branch whose two sides are both reached by
    other paths. So from each of the first runs kept, every argument register, each of the first memory
    words the run read and each of its first calls' results is set in turn to 0, 1, 2, the constants the
    function compares with and their neighbours, every index of a jump table up to its bound
    (jump_table_bounds), and all bits set, and a run is kept when it reaches an instruction or a branch
    outcome of this function that no run before it did. A second round starts from the runs the first one
    added. Then each kept run's register compares are made equal by setting a word that held one side to the
    other (equal_variants: pointer-equality tests). When an instruction or a branch outcome is still not
    reached, the sweep runs once more, wider (WIDE_WORDS words, WIDE_ROUNDS rounds, from the WIDE_FRONTIER newest
    runs).
    More inputs can only add comparisons: a function that differs on one of them fails where it was
    inconclusive before."""
    import pcode_emu
    import port_lift
    runs = oracle.originals(a)
    size = oracle.orig.sizes[a]
    code = oracle.orig.function(a)
    own = set(conditional_branches(code, a))
    state = {"seen": set(), "outs": set(), "added": 0}

    def taken(m) -> set:
        return {o for o in m.outcomes if o[0] in own}
    for _, _, m in runs:
        if not isinstance(m, str):
            state["seen"] |= m.visited
            state["outs"] |= taken(m)

    def done() -> bool:
        return len(state["seen"]) * 4 >= size and not one_way(sorted(own), state["outs"])
    regs, extra = input_registers(oracle.af.facts(a))
    mutable = mutable_words(oracle)
    floats = [pcode_emu.f_to(v, 4) for v in SYS_FLOATS]
    # with the constants the function compares with and their neighbours, every index of a jump table, and all
    # bits set (a sentinel)
    consts = port_lift.compare_constants(code)
    tables = [i for k in jump_table_bounds(code) for i in range(k + 1)]
    ints = list(dict.fromkeys([*SYSTEMATIC, *consts, *[c + 1 for c in consts], *[c - 1 for c in consts if c],
                               *tables, 0xFFFFFFFF, 0xFFFFFFFFFFFFFFFF]))

    def keep(seed, o, m) -> bool:
        if m.visited - state["seen"] or taken(m) - state["outs"]:
            runs.append((seed, o, m))
            state["seen"] |= m.visited
            state["outs"] |= taken(m)
            state["added"] += 1
            return True
        return False

    def flips(base, ovr: dict) -> list[dict]:
        """guard_inputs() for the guards `base` itself checked (its acquire loads and acquires), then its
        race_inputs()."""
        checked = [g for g in dict.fromkeys([*getattr(base, "acquire_loads", ()),
                                             *(g for _, g, _ in getattr(base, "guard_log", ()))])
                   if pcode_emu.NULL_PAGE <= g and not pcode_emu.STACK_LO <= g < pcode_emu.STACK_TOP]
        return [o for o, _ in guard_inputs(base, ovr, checked, mutable)] + race_inputs(base, ovr)

    def sweep(words_n: int, rounds: int, frontier_n: int, frontier: list) -> bool:
        """The systematic sweep; False when out of time or done."""
        for _ in range(rounds):
            found = []
            for seed, ovr, base in frontier:
                keys = [("r", k) for k in regs] \
                    + [("m", w) for w in [w for w in base.read_words if mutable(w)][:words_n]] \
                    + [("c", n) for n in range(1, min(base.calls, SYS_CALLS) + 1)] \
                    + [("r", k) for k in extra]
                # a memory word also takes what the run's other words held: `if (p == g_empty)` compares two
                # things the function loaded, and only one of them is the input's to choose
                read = [v for v in dict.fromkeys(port_lift.held(base, w) for w in base.read_words[:SYS_READ])
                        if v > 2]
                for key in keys:
                    if key in ovr:
                        continue
                    pool = floats if key[0] == "r" and key[1] >= 100 else ints + read if key[0] == "m" else ints
                    for v in pool:
                        if done() or oracle.out_of_time("systematic inputs"):
                            return False
                        o = {**ovr, key: port_lift.placed(base, key[1], v) if key[0] == "m" else v}
                        try:
                            m = oracle.run_original(a, seed, o)
                        except pcode_emu.Inconclusive:
                            continue
                        if keep(seed, o, m):
                            found.append((seed, o, m))
            # then the guards each run checked, in their other states (flips): a guard read past the first words.
            # (After the whole round's sweep, not before each run's: a search that ends at its budget gets the same
            # sweep as before first. Run before each, they made 0x7100ee4f84's coverage at the default budget
            # fall from 95% to 65% on three runs of five; after, 94% on four of four. 2026-12-05.)
            for seed, ovr, base in frontier:
                for o in flips(base, ovr):
                    if done() or oracle.out_of_time("systematic inputs"):
                        return False
                    try:
                        m = oracle.run_original(a, seed, o)
                    except pcode_emu.Inconclusive:
                        continue
                    if keep(seed, o, m):
                        found.append((seed, o, m))
            frontier = found[:frontier_n]
            if not frontier:
                break
        return True

    def equalize() -> bool:
        """equal_variants for every kept run; False when out of time or done."""
        for seed, ovr, base in [r for r in runs if not isinstance(r[2], str)]:
            words = [w for w in base.read_words[:SYS_READ] if mutable(w) and ("m", w) not in ovr]
            for w, v in equal_variants(getattr(base, "compares", ()), words,
                                       lambda w, base=base: port_lift.held(base, w), lambda pc: a <= pc < a + size):
                if done() or oracle.out_of_time("equal inputs"):
                    return False
                o = {**ovr, ("m", w): port_lift.placed(base, w, v)}
                try:
                    m = oracle.run_original(a, seed, o)
                except pcode_emu.Inconclusive:
                    continue
                keep(seed, o, m)
        return True

    def inside(pc: int) -> bool:
        return a <= pc < a + size
    feed = feeding(code, a)

    def targeted(frontier: list) -> list | None:
        """One round of inputs aimed at what the frontier's runs compared, crashed on and loaded again after
        a call; the runs it kept, or None when out of time or done."""
        found = []

        def attempt(seed, o) -> bool:
            if done() or oracle.out_of_time("targeted inputs"):
                return False
            try:
                m = oracle.run_original(a, seed, o)
            except pcode_emu.Inconclusive:
                return True
            if keep(seed, o, m):
                found.append((seed, o, m))
            return True
        aim = {c for b in one_way(sorted(own), state["outs"]) for c in feed.get(b, ())}
        for seed, ovr, base in frontier:
            sides = compared(base, inside, aim)
            words = [w for w in base.read_words[:WIDE_WORDS] if mutable(w) and ("m", w) not in ovr]
            for w, v in placed_variants(sides, words, lambda w, base=base: whole_word(base, w)):
                if not attempt(seed, {**ovr, ("m", w): v}):
                    return None
            fres = [ovr.get(("f", n), pcode_emu.f_to(n + 0.5, 4)) for n in range(1, min(base.calls, SYS_CALLS) + 1)]
            for key, v in result_variants(sides, list(getattr(base, "results", ()))[:SYS_CALLS], fres,
                                          getattr(base, "out_words", ())):
                if not attempt(seed, {**ovr, key: v}):
                    return None
            # each call's x0 as false and true, past the first SYS_CALLS too (a guard's __cxa_guard_acquire
            # late in a run, tested with cbz)
            for n in range(1, min(base.calls, TARGET_CALLS) + 1):
                for v in (0, 1):
                    if ("c", n) not in ovr and not attempt(seed, {**ovr, ("c", n): v}):
                        return None
            # a float call result at the values the function compares floats with and the usual ones
            fconsts = [y for _, y, sz, fl in sides if fl and sz == 4] + floats
            for n in range(1, min(base.calls, SYS_CALLS) + 1):
                for v in dict.fromkeys(fconsts):
                    if ("f", n) not in ovr and not attempt(seed, {**ovr, ("f", n): v}):
                        return None
            # a word the function loads again after a call: what a callee may have left there
            for n, w, off in getattr(base, "reloads", ())[:RELOAD_WORDS]:
                if not mutable(w) or ("w", (n, w)) in ovr:
                    continue
                for v in [*ints, *[y for _, y, _, fl in sides if not fl]][:len(ints) + 8]:
                    if not attempt(seed, {**ovr, ("w", (n, w)): (v << 8 * off) & 0xFFFFFFFFFFFFFFFF}):
                        return None
            # a run that crashed: the latest call results, the arguments (one the sweep set to a number
            # too) and the words read before the crash, latest first, as a valid pointer
            if getattr(base, "fault", None) is not None:
                keys = [("c", n) for n in range(min(base.calls, SYS_CALLS), 0, -1) if ("c", n) not in ovr] \
                    + [("r", k) for k in [*regs, *extra] if k < 8] \
                    + [("m", w) for w in reversed([w for w in base.read_words if mutable(w)]) if ("m", w) not in ovr]
                for key in keys[:REPAIR_TRIES]:
                    v = port_lift.repair_object(seed, len(ovr))
                    if not attempt(seed, {**ovr, key: port_lift.placed(base, key[1], v) if key[0] == "m" else v}):
                        return None
        return found

    def guarded(bases: list) -> list | None:
        """guard_inputs() and race_inputs() on top of each of `bases`, then on top of the runs those kept
        (GUARD_ROUNDS rounds at most): each guard of the function clear and set, each acquire losing its race, each
        guard clear again after its release; the runs kept, or None when out of time or done."""
        kept: list = []
        for _ in range(GUARD_ROUNDS):
            if not bases:
                break
            guards = guard_addresses(oracle, a, runs)
            found = []
            for seed, ovr, base in bases:
                todo = guard_inputs(base, ovr, guards, mutable) + [(r, False) for r in race_inputs(base, ovr)]
                while todo:
                    o, clear = todo.pop(0)
                    if done() or oracle.out_of_time("guard inputs"):
                        return None
                    try:
                        m = oracle.run_original(a, seed, o)
                    except pcode_emu.Inconclusive:
                        continue
                    if keep(seed, o, m):
                        found.append((seed, o, m))
                    if clear:   # (with every guard clear: each acquire also loses the race once, and so on)
                        todo += [(r, False) for r in race_inputs(m, o)]
            kept += found
            bases = found[:GUARD_FRONTIER]
        return kept

    def newest(n: int) -> list:
        return [r for r in runs if not isinstance(r[2], str)][-n:]
    first = [r for r in runs if not isinstance(r[2], str)][:SYS_FRONTIER]
    if guarded(first[:GUARD_BASES]) is not None and sweep(SYS_WORDS, SYS_ROUNDS, SYS_FRONTIER, first) \
            and equalize() and not done():
        # from the newest runs: the equal inputs open paths whose own words no sweep has set yet
        wide = newest(WIDE_FRONTIER)
        if sweep(WIDE_WORDS, WIDE_ROUNDS, WIDE_FRONTIER, wide) and equalize() and not done() \
                and guarded(newest(GUARD_FRONTIER)) is not None:
            frontier = newest(TARGET_RUNS)
            for _ in range(EXTRA_ROUNDS):
                kept = targeted(frontier)
                if not kept:
                    break
                # what the new runs open: their guards in both states, then their own words swept once, then
                # aimed at again (2026-12-05: a guard reached only behind a targeted input stayed in one state)
                more = guarded(kept[-GUARD_FRONTIER:])
                if more is None or not sweep(SYS_WORDS, 1, SYS_FRONTIER, (kept + more)[-SYS_FRONTIER:]) or done():
                    break
                frontier = newest(TARGET_RUNS)
    # last, every run kept that checked a guard or called the guard runtime, newest first, in its guards' other
    # states, each of its acquires losing the race and each guard clear again after its release (flips), until
    # nothing more is kept, out of time or done (2026-12-05: a guard's second check, or the result of an acquire,
    # reached only in a run no phase above started from, went one way; of five `behaves` rows that lost their
    # verdict so, this pass gives one back and takes another from 75% to 99% coverage)
    tried: set = set()
    while not done():
        todo = [r for r in reversed(runs) if not isinstance(r[2], str) and id(r[2]) not in tried
                and (getattr(r[2], "acquire_loads", None) or getattr(r[2], "guard_log", None))]
        if not todo:
            break
        for seed, ovr, base in todo:
            tried.add(id(base))
            for o in flips(base, ovr):
                if done() or oracle.out_of_time("guard inputs"):
                    return state["added"]
                try:
                    m = oracle.run_original(a, seed, o)
                except pcode_emu.Inconclusive:
                    continue
                keep(seed, o, m)
    return state["added"]


@contextlib.contextmanager
def strict(result: int | None = None, own: int | None = None):
    """The emulator under this tool's rules while the block runs: arguments compared strictly, a stack object
    passed to a call compared whole (to the next frame address the function forms, a save slot or the frame
    record: pcode_emu.WHOLE_OBJECTS, Machine.frame_forms), no modeled library calls (each is a call, compared, and
    since RULES 11 the six of KNOWN_EFFECTS write only what the C library writes); a stack byte the original
    left unset not compared at a call (rule D), and given `result` (the size of the object returned through x8,
    result_size), that object's bytes compared at a call only when the callee can see it (rule H; pcode_emu's
    RESULT_OBJECT). Given `own`, the address of the function under test, a call to it (its recursion) compares
    only the argument registers our IR gives it (PARAMS; pcode_emu.SELF_ARGS), of those its ABI facts name."""
    import pcode_emu
    global _LOOSE
    _LOOSE = _LOOSE or pcode_emu.same_arg
    window, modeled, whole = pcode_emu.WINDOW, pcode_emu.MODELED, pcode_emu.WHOLE_OBJECTS
    pcode_emu.same_arg, pcode_emu.WINDOW, pcode_emu.MODELED = strict_same_arg, 256, frozenset()
    pcode_emu.WHOLE_OBJECTS, pcode_emu.RESULT_OBJECT = True, result
    pcode_emu.KNOWN_EFFECTS = LIBC_EFFECTS
    params = PARAMS.get(own) if own is not None else None
    pcode_emu.SELF_ARGS = {own: frozenset(n if c == "x" else 100 + n for c, n in params)} if params is not None else {}
    pcode_emu.RUNTIME_CALLS = RUNTIME_CALLS
    try:
        yield
    finally:
        pcode_emu.same_arg, pcode_emu.WINDOW, pcode_emu.MODELED = _LOOSE, window, modeled
        pcode_emu.WHOLE_OBJECTS, pcode_emu.RESULT_OBJECT = whole, None
        pcode_emu.KNOWN_EFFECTS, pcode_emu.SELF_ARGS, pcode_emu.RUNTIME_CALLS = frozenset(), {}, {}


# The C library functions whose effect on memory the strict rules take as the C library's (owner, 2026-12-02,
# exactly these): strcmp, strlen and memcmp write nothing, memcpy, memmove and memset only their destination, the
# bytes their length covers (pcode_emu.KNOWN_EFFECTS). Every other callee may write any memory it can reach.
LIBC_EFFECTS = frozenset({"strcmp", "strlen", "memcmp", "memcpy", "memmove", "memset"})
# The C++ runtime's calls around a guarded static, modelled alike in both runs (2026-12-05; pcode_emu.RUNTIME_CALLS):
# each stays a call event, compared and numbered as before, and its out-parameters and clobber are any call's; only
# its result and the guard byte are defined. __cxa_guard_acquire returns 1 when the guard is clear and 0 when it is
# set (or, ("c", n) == 0, when another thread finished first: then it sets the guard), __cxa_guard_release sets the
# guard, __cxa_guard_abort leaves it, and __cxa_atexit (fn_7100000250, RUNTIME) returns 0. Before, acquire's result
# was an input like any call's (a seed's word, so almost always non-zero) and release left the guard as it was, so
# acquire could report a guard set that the inline check had just found clear, and a second check of the same guard
# in one run found it still clear: neither happens on the console. The guard's two states now come from inputs
# (guard_inputs, race_inputs).
RUNTIME_CALLS = {("import", "__cxa_guard_acquire"): "acquire", ("import", "__cxa_guard_release"): "release",
                 ("import", "__cxa_guard_abort"): "abort", RUNTIME["__cxa_atexit"]: "atexit"}


def judge(ctx: Context, oracle, obj: Path, a: int, text: str, budget: float = 60.0) -> tuple[str, str]:
    """(verdict, detail) for the function at `a` of `obj` under the strict rules. The caller has checked
    that the difference is registers only (or asked for any kind). The inputs are the oracle's, this tool's
    systematic ones (more_inputs) and every input that told one of the function's mutants apart (EXTRA)."""
    import pcode_emu
    import port_lift
    with strict(RESULT_SIZES.get(a), a):
        lo, missing = load(ctx, obj, a)
        oracle.retry_runs.clear()
        oracle.deadline, oracle.over = port_lift._clock() + budget, None
        if a not in lo.functions:
            return "inconclusive", "function not registered in the object"
        start, size = lo.functions[a]
        if missing and any(start <= p < start + size for p in lo.unresolved):
            return "fail", f"string not in the original: {missing[0][:40]!r}"
        if not any(start <= p < start + size for p in lo.unresolved):
            why = helper_verdict(lo, ctx.orig.function(a), a)
            if why is not None:
                return "inconclusive", why
        sig = SIGNATURES.get(a)
        if sig is None:
            return "inconclusive", "no definition of the function in the compiler's IR: its result's shape is not known"
        ret = sig[0]
        if ret == UNKNOWN:
            return "inconclusive", "the result's shape in the IR is not one the test compares"
        # A name our function refers to that has no address in the original (a function-local static pair_statics
        # could not pair): port_lift.Oracle.check gives this verdict before it compares any input, so it is given
        # here before the input search too, the same verdict and detail (2026-12-05: 0x7100e68f44's draft spent its
        # whole budget searching, then 1,080 hardened runs, before it got this verdict, past the worker's time limit).
        unresolved = [n for p, ns in lo.unresolved.items() if start <= p < start + size for n in ns]
        if unresolved:
            return "inconclusive", f"unresolved {unresolved[0]}"
        # Our IR says void (and no result goes through memory, x8), but callers may read x0 or s0/d0 (result_used
        # is not False: a direct caller reads it, or the function is called through a pointer): those registers are
        # compared at the return anyway (void_registers). Equal on every input, the function is judged on the rest;
        # a difference is no `fail` (the value may be scratch no caller reads) but leaves it `inconclusive`.
        soft = void_registers(ctx.orig.function(a)) \
            if ret is None and ("x", 8) not in (sig[1] or ()) and result_used(ctx, a) is not False else ()
        differs: list = []
        agreed: list = []
        try:
            if MORE_INPUTS:
                more_inputs(oracle, a)
            if EXTRA.get(a):
                runs = oracle.originals(a)
                for seed, ovr in EXTRA[a]:
                    try:
                        runs.append((seed, ovr, oracle.run_original(a, seed, ovr)))
                    except pcode_emu.Inconclusive:
                        continue
            hardened_rounds(oracle, a)
            v, d = compare_inputs(ctx.orig.function(a), oracle, a, lo, ret, agreed, soft, differs, budget)
            LAST[a] = (list(oracle.orig_runs.get(a, ())), ret)
        except Exception as e:  # the emulator on an instruction or a state it does not model
            return "inconclusive", f"emulator: {type(e).__name__}: {e}"
        finally:
            oracle.orig_runs.pop(a, None)
        if v != "pass":
            return v, d
        if differs:
            return "inconclusive", f"the IR declares no result, and {differs[0]} differs at the return (callers may " \
                                   "read it, or it is scratch)"
        return coverage_verdict(ctx.orig.function(a), a, agreed, d, ALIAS_STATS.get(a))


def void_registers(code: bytes) -> tuple:
    """What a void function's result registers are compared as (judge): ("x0", 8) always, and s0 or d0 when the
    original writes v0 itself (4 bytes when only as s0, else 8)."""
    import capstone
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    widths = set()
    for i in cs.disasm(code, 0):
        if i.mnemonic in ("bl", "blr"):
            continue
        try:
            _, written = i.regs_access()
        except capstone.CsError:
            continue
        for r in written:
            name = cs.reg_name(r)
            if name in ("s0", "d0", "q0", "v0", "h0", "b0"):
                widths.add(4 if name == "s0" else 8)
    out = [("x0", 8)]
    if widths:
        out.append(("s0" if widths == {4} else "d0", max(widths)))
    return tuple(out)


@contextlib.contextmanager
def void_compared(regs: tuple, differs: list):
    """While the block runs, pcode_emu.compare also compares `regs` (void_registers) at a return both runs reach,
    when the original's register holds no value a call left undefined, and appends the first that differs to
    `differs` instead of failing."""
    import pcode_emu
    if not regs:
        yield
        return
    plain = pcode_emu.compare

    def compare(a, b, r):
        d = plain(a, b, r)
        if d or differs or not (a.events and a.events[-1][0] == ("end", "return")):
            return d
        for name, n in regs:
            if name == "x0":
                if pcode_emu.junk_result(a, "x64", 0) or pcode_emu.abi_garbage(a, 0):
                    continue
                if a.x(0) != b.x(0):
                    differs.append(name)
                    break
            else:
                kind = "f32" if n == 4 else "f64"
                if pcode_emu.junk_result(a, kind, 0) or pcode_emu.abi_garbage(a, 100):
                    continue
                if a.reg(pcode_emu.Q0, n) != b.reg(pcode_emu.Q0, n):
                    differs.append(name)
                    break
        return d
    pcode_emu.compare = compare
    try:
        yield
    finally:
        pcode_emu.compare = plain


def result_used(ctx, a: int) -> bool | None:
    """Whether callers read `a`'s result: abi_facts' ret_used, except that a function that may be called through a
    pointer (indirect_targets: its address stored in data, a vtable's or any other table's slot, or formed by
    code; calls through it are not in the call graph) is None (not known) unless a direct caller reads it
    (review of #838: a virtual function with direct callers that ignore x0 had ret_used False while a virtual
    caller read it). That floor applies to every function whose result flows to an indirect target's return (a
    tail branch to it, or `bl` with x0 live only to the return), not only to `a`: ctx.af is given the set
    (AbiFacts' `indirect`), so ret_used's fixed point starts each of them at None (review of #852, round 7: a
    function tail-branched to by a virtual function with direct callers that ignore x0 was answered False). The
    check here covers a ctx whose facts were built without the set."""
    used = ctx.af.ret_used(a)
    if used is not True and a in indirect_targets(ctx.version):
        return None
    return used


_INDIRECT: dict[str, frozenset] = {}


def indirect_targets(version: str) -> frozenset:
    """The functions whose address the image stores in data (tools/vtables.py's runs of one function pointer or
    more) or its code forms (code_formed_targets: a callback made at run time; review of #851, round 6): what may
    be called through a pointer."""
    if version not in _INDIRECT:
        import asmdiff
        import vtables
        orig = asmdiff.Original(version)
        _INDIRECT[version] = frozenset(int(r["function"], 16) for r in vtables.build(version, 1)) \
            | code_formed_targets({a: orig.function(a) for a in orig.sizes})
    return _INDIRECT[version]


def _pc_rel(word: int) -> int:
    """The signed 21-bit immediate of an adr or adrp."""
    imm = ((word >> 5) & 0x7FFFF) << 2 | (word >> 29) & 3
    return imm - ((imm & 0x100000) << 1)


def code_formed_targets(functions: dict[int, bytes]) -> frozenset:
    """The functions (keys of `functions`, address to code) whose entry another function's code forms: an `adr` of
    it, or an `adrp` of its page and an `add` of its low bits to that register within the next three words. Such
    an address is a function pointer made at run time (a callback, a thread's entry), so the function may be
    called where the call graph does not see it. (A function forming its own entry is a recursive call, seen.)"""
    import struct
    out = set()
    for a, code in functions.items():
        n = len(code) // 4
        words = struct.unpack(f"<{n}I", code[:4 * n])
        for k, w in enumerate(words):
            pc = a + 4 * k
            if w & 0x9F000000 == 0x10000000:      # adr
                t = pc + _pc_rel(w)
            elif w & 0x9F000000 == 0x90000000:    # adrp, then add x<d>, x<that register>, #imm12
                rd, t = w & 31, None
                for w2 in words[k + 1:k + 4]:
                    if w2 & 0xFFC00000 == 0x91000000 and (w2 >> 5) & 31 == rd:
                        t = (pc & ~0xFFF) + (_pc_rel(w) << 12) + ((w2 >> 10) & 0xFFF)
                        break
                if t is None:
                    continue
            else:
                continue
            if t != a and t in functions:
                out.add(t)
    return frozenset(out)


def coverage_verdict(code: bytes, a: int, agreed: list, detail: str = "", alias=None) -> tuple[str, str]:
    """The verdict of runs that all agreed, from the inputs whose comparison reached a verdict (`agreed`: (seed,
    overrides, the original's run)) only: at least MIN_COMPARED of them; one round where callees wrote memory
    (pcode_emu.CLOBBER) for a function that calls; for a function with a way for two pointers (or a pointer and a
    global) to alias (`alias`: (pointers, shapes, tried, every base's trace whole) of hardened_rounds; None counts
    as none), every base trace whole, every alias shape tried and at least one alias input compared; every instruction of the original run; every conditional branch both ways. An input that was
    skipped (one run cut off, the original crashing where ours did not) shows nothing and counts for nothing."""
    runs = [mo for _, _, mo in agreed if not isinstance(mo, str)]
    if len(runs) < MIN_COMPARED:
        return "inconclusive", f"only {len(runs)} inputs compared (at least {MIN_COMPARED})"
    import pcode_emu
    if any(getattr(mo, "calls", 0) for mo in runs) and not any(
            pcode_emu.CLOBBER in ovr and getattr(mo, "calls", 0) for _, ovr, mo in agreed):
        return "inconclusive", "no input on which callees wrote memory was compared"
    stats = tuple(alias) if alias else (0, 0, 0)
    pointers, shapes, tried = stats[:3]
    whole = stats[3] if len(stats) > 3 else True
    limit = stats[4] if len(stats) > 4 else pcode_emu.MAX_TRACE   # (traced again up to WHOLE_TRACE: longer_trace)
    if not whole:
        return "inconclusive", f"a run made more than {limit} accesses: not every way to alias is known"
    if shapes:
        if tried < shapes:
            return "inconclusive", f"{shapes} ways for its pointers to alias, {tried} tried (at most {ALIAS_LIMIT})"
        if not any(ALIAS in ovr for _, ovr, mo in agreed if not isinstance(mo, str)):
            return "inconclusive", f"{pointers} pointers and no input on which two of them alias was compared"
    # (one pointer and no global stored or loaded near another: nothing to alias, `shapes` is 0)
    covered: set = set()
    outcomes: set = set()
    for mo in runs:
        covered |= mo.visited
        outcomes |= mo.outcomes
    covered = {x for x in covered if a <= x < a + len(code)}
    # The outcomes data/unflippable_branches.csv proves no input can take, and the instructions only they lead to
    # (unflippable_exemption: empty for a function with no proved row, so that every other function is judged
    # exactly as before)
    ex = unflippable_exemption(code, a)
    # A compared run that takes an outcome a row proves impossible, or runs an instruction only such outcomes lead
    # to, shows the row (or its prover) wrong: no verdict rests on the table then (review of #1235)
    taken = sorted(ex.outcomes & outcomes)
    ran = sorted(ex.instructions & covered)
    if taken or ran:
        what = (f"the branch at {taken[0][0]:#x} {'taken' if taken[0][1] else 'not taken'}" if taken
                else f"the instruction at {ran[0]:#x}")
        return "inconclusive", f"a compared run reached {what}, which data/unflippable_branches.csv proves never " \
                               "happens: the row or its prover is wrong (tools/unflippable.py --check)"
    if len(covered | ex.instructions) * 4 < len(code):
        return "inconclusive", f"only {100 * len(covered) * 4 // len(code)}% of the original's instructions ran " \
                               "on inputs that were compared"
    branches = conditional_branches(code, a)
    left = one_way([b for b in branches if b not in ex.instructions], outcomes | ex.outcomes)
    if left:
        return "inconclusive", f"{len(left)} of {len(branches)} conditional branches went only one way"
    if ex and (len(covered) * 4 < len(code) or one_way(branches, outcomes)):
        UNFLIPPABLE_USED[a] = ex.key   # (the pass rests on the rows: noted in the verdict's detail, main())
    return "pass", detail


UNFLIPPABLE_USED: dict[int, str] = {}   # address -> the key of the rows a pass of coverage_verdict rested on


def unflippable_exemption(code: bytes, a: int):
    """The branch outcomes and instructions of the original function at `a` (its bytes: `code`) that coverage need
    not show: the rows of data/unflippable_branches.csv for it whose digest is this code's and whose proof holds on
    it, proved here again (tools/dread/unflippable.py; owner, 2026-12-12: one branch at a time, never by pattern),
    and the instructions only those outcomes lead to. Empty for a function with no such row."""
    from dread import unflippable
    return unflippable.exempt(a, code)


# --- the rounds that find what V2 found (2026-12-01) ---------------------------------------------------
# Callees that write memory and pointers that alias. Every input the search kept is run once more with
# pcode_emu.CLOBBER (every call changes the memory a callee could reach), and the first ALIAS_BASES inputs get
# variants in which pointer arguments are equal or overlap, or a pointer argument is a pointer the function reads
# from memory (each of those also with CLOBBER). None of them is kept for coverage alone: they are compared.

#
# Widened after the reviews of #830 and #838 (2026-12-01), which passed a store to p+16, a 32-bit store to p+4, and
# a store through an address built with `add` (x8 = p + 32), moved across a load from q; a store through this->a
# moved across a load through this->b; and a store to a global the function addresses directly moved across a
# load through an argument that points at it:
#   offsets      from each base run's TRACED accesses (pcode_emu.Machine.traced), not the instructions'
#                displacements: for pointers p and q, q is placed so that an access the run made near q lands on
#                a store it made near p, or a store near q on an access near p: q' = p + (s - p) - (t - q). However
#                the address was formed (a displacement, an add, an index register for the index the input
#                reached), the two accesses overlap exactly.
#   shapes       pointer argument against pointer argument, pointer argument against pointer word, pointer word
#                against pointer word, and either against each global the run accessed directly (a mutable image
#                word no pointer reaches), smallest offsets first, spread over the ALIAS_BASES inputs so that no
#                shape is tried twice while another waits (hardened_inputs);
#   the verdict  a tested pass of a function with two or more pointers needs at least one compared alias input,
#                every shape tried and every base's trace whole: else `inconclusive` (coverage_verdict).

ALIAS_BASES = 4          # inputs that alias variants are made from
ALIAS_LIMIT = 512        # alias shapes tried at most; a function with more is not passed (coverage_verdict)
ALIAS_WORDS = 8          # of the pointer words an input read, the first
ALIAS = ("k", "aliased")  # marks an alias input (coverage_verdict); the emulator ignores it


def pointer_like(v: int) -> bool:
    """A value that may be an object's address: a made-up one (the arena's, where pointer arguments and words
    point; a snapshot's heap lies there too) or one in the image (a global object)."""
    import pcode_emu
    return pcode_emu.ARENA <= v < pcode_emu.STACK_LO or pcode_emu.BASE <= v < pcode_emu.BASE + (1 << 32)


OBJECT_REACH = (-0x100, 0x1000)  # where an object's accesses lie, from the pointer to it (alias_variants)


def alias_variants(entry: dict[int, int], regs: list[int], words: list[tuple[int, int]], base: dict,
                   trace, is_global=None) -> list[tuple[tuple, dict]]:
    """[(shape, input)]: inputs (overrides on top of `base`, marked ALIAS) in which two pointers alias, each with
    an abstract shape that names the same variant in any input. The pointers are the arguments (`entry`: the
    register values the input starts with, of `regs`) and `words` ((address, value) of the pointer words the
    input's run read: a member pointer the function loads and may store through), a word by its place among them.
    `trace`: the run's accesses outside the stack, (address, size, a store). For two pointers p (the earlier) and
    q, q is set so that an access the run made within OBJECT_REACH of q lands on a store it made near p, or a store
    near q on an access near p; the shape is (p, q, q' - p). `is_global(address)`: whether an address the run
    accessed is a global the function may address directly (a mutable image word); those no pointer reaches are
    aliased the same way with every pointer, as ("g", q, the global, q's offset). The registers and words an input
    already sets are left alone. Smallest offsets first, the globals after."""
    m64 = 0xFFFFFFFFFFFFFFFF
    ptrs = [(("r", k), ("r", k), entry[k]) for k in regs
            if k < 8 and pointer_like(entry.get(k, 0)) and ("r", k) not in base]
    ptrs += [(("m", n), ("m", w), v) for n, (w, v) in enumerate(words) if ("m", w) not in base and pointer_like(v)]
    lo, hi = OBJECT_REACH
    stores = sorted({a for a, _, st in trace if st})
    every = sorted({a for a, _, _ in trace})

    def near(addrs, p):
        return [x - p for x in addrs if lo <= x - p < hi]
    near_s = {pid: near(stores, v) for pid, _, v in ptrs}
    near_a = {pid: near(every, v) for pid, _, v in ptrs}
    pairs: dict = {}
    for i, (pi, _, vi) in enumerate(ptrs):
        for pj, kj, vj in ptrs[i + 1:]:
            moved = {oi - oj for oi in near_s[pi] for oj in near_a[pj]} | {oi - oj for oi in near_a[pi]
                                                                            for oj in near_s[pj]}
            for d in moved:
                pairs.setdefault((pi, pj, d), {**base, ALIAS: 1, kj: (vi + d) & m64})
    out = sorted(pairs.items(), key=lambda kv: (abs(kv[0][2]), kv[0][2] < 0))
    if is_global is not None:
        reached = {a for pid, _, v in ptrs for a in every if lo <= a - v < hi}
        g_any = [a for a in every if a not in reached and is_global(a)]
        g_st = [a for a in stores if a not in reached and is_global(a)]
        glob: dict = {}
        for pj, kj, vj in ptrs:
            for x in g_st:   # (an access near q onto a store to the global)
                for oj in near_a[pj]:
                    glob.setdefault(("g", pj, x, oj), {**base, ALIAS: 1, kj: (x - oj) & m64})
            for x in g_any:  # (a store near q onto an access to the global)
                for oj in near_s[pj]:
                    glob.setdefault(("g", pj, x, oj), {**base, ALIAS: 1, kj: (x - oj) & m64})
        out += list(glob.items())
    return out


def hardened_inputs(runs: list, bases: list, calls: bool, is_global=None, limit: int = ALIAS_LIMIT):
    """The rounds' inputs, as (todo, pointers, shapes, tried): `runs` the (seed, overrides) of every input kept;
    `bases` (seed, overrides, entry registers, pointer words, trace) of the first ALIAS_BASES of them, as
    hardened_rounds reads them (alias_variants, with `is_global`); `calls` whether the function calls (then each
    input also runs with pcode_emu.CLOBBER). `todo` the (seed, overrides) to run: each input's CLOBBER twin, then
    the alias inputs (and their twins), each shape once, taken from the bases in turn; `pointers` the most pointers
    (arguments and words) one base held; `shapes` how many distinct shapes there were and `tried` how many of them
    are in `todo` (at most `limit`)."""
    import pcode_emu
    per_base = [alias_variants(entry, sorted(entry), words, ovr, trace, is_global)
                for _, ovr, entry, words, trace in bases]
    pointers = max([sum(1 for v in entry.values() if pointer_like(v)) + len(words)
                    for _, _, entry, words, _ in bases], default=0)
    shapes = {key for vs in per_base for key, _ in vs}
    chosen: list = []
    taken: set = set()
    cursors = [0] * len(per_base)
    while len(taken) < min(limit, len(shapes)):
        moved = False
        for b, vs in enumerate(per_base):
            while cursors[b] < len(vs) and vs[cursors[b]][0] in taken:
                cursors[b] += 1
            if cursors[b] < len(vs) and len(taken) < limit:
                key, o = vs[cursors[b]]
                taken.add(key)
                chosen.append((bases[b][0], o))
                cursors[b] += 1
                moved = True
        if not moved:
            break
    todo = [(seed, {**ovr, pcode_emu.CLOBBER: 1}) for seed, ovr in runs] if calls else []
    todo += chosen + ([(seed, {**o, pcode_emu.CLOBBER: 1}) for seed, o in chosen] if calls else [])
    return todo, pointers, len(shapes), len(taken)


ALIAS_STATS: dict[int, tuple] = {}  # address -> (pointers, shapes, tried, every base's trace whole, the trace's
#                                     limit) of its last rounds


WHOLE_TRACE = 1 << 16   # distinct accesses a base run is traced to again, when its first trace was cut (judge())


def longer_trace(oracle, a: int, seed: int, ovr: dict, limit: int):
    """The original's run on this input once more, its accesses traced up to `limit` distinct ones instead of
    pcode_emu.MAX_TRACE (the same run: the emulator is deterministic; only what it records changes). None when the
    run is inconclusive."""
    import pcode_emu
    before = pcode_emu.MAX_TRACE
    pcode_emu.MAX_TRACE = limit
    try:
        return oracle.run_original(a, seed, ovr)
    except pcode_emu.Inconclusive:
        return None
    finally:
        pcode_emu.MAX_TRACE = before


def hardened_rounds(oracle, a: int, trace_limit: int | None = None) -> int:
    """hardened_inputs() of `a`'s inputs the oracle holds, run and added to its runs (ALIAS_STATS[a] says how
    many pointers and shapes there were). Returns how many runs were added. With `trace_limit`, a base whose trace
    was cut at pcode_emu.MAX_TRACE is traced again up to that many accesses (longer_trace()), and its alias shapes
    come from the longer trace (judge(): only where the comparison passed and a cut trace alone stood in the way)."""
    import pcode_emu
    import port_lift
    runs = oracle.originals(a)
    regs, extra = input_registers(oracle.af.facts(a))
    regs = [*regs, *extra]   # (pointers to alias: every register the function may read, the estimate's first)
    mutable = mutable_words(oracle)
    size = oracle.orig.sizes[a]
    added = 0
    bases: list = []
    kept = [r for r in runs if not isinstance(r[2], str)]
    # (bases: the first inputs the original ended on without a fault, then the others: a run that crashed on a
    # member pointer never read what it points to, and has no pointer words to alias)
    ended = sorted(kept, key=lambda r: getattr(r[2], "fault", None) is not None)
    cut = []
    for seed, ovr, base in ended[:ALIAS_BASES]:
        if trace_limit and getattr(base, "trace_full", False):
            base = longer_trace(oracle, a, seed, ovr, trace_limit) or base
        cut.append(getattr(base, "trace_full", False))
        m = oracle.machine(seed, lambda x: a <= x < a + size, oracle.image_word, None, oracle.preset_orig,
                           oracle.dicts.get(a, ()), ovr, False, a)
        entry = {k: m.x(k) for k in regs if k < 8}
        entry.update({k[1]: v for k, v in ovr.items() if k[0] == "r" and k[1] in entry})
        words = [(w, port_lift.held(base, w)) for w in base.read_words if mutable(w)]
        words = [(w, v) for w, v in words if pointer_like(v)][:ALIAS_WORDS]
        bases.append((seed, ovr, entry, words, list(getattr(base, "traced", ()))))
    calls = any(getattr(mo, "calls", 0) for _, _, mo in kept)
    image_hi = pcode_emu.BASE + (1 << 32)

    def is_global(x: int) -> bool:
        return pcode_emu.BASE <= x < image_hi and mutable(x & ~7)
    todo, pointers, shapes, tried = hardened_inputs([(s, o) for s, o, _ in kept], bases, calls, is_global)
    whole = not any(cut)
    ALIAS_STATS[a] = (pointers, shapes, tried, whole, trace_limit or pcode_emu.MAX_TRACE)
    seen = {(seed, tuple(sorted(ovr.items(), key=repr))) for seed, ovr, _ in runs}
    for seed, ovr in todo:
        key = (seed, tuple(sorted(ovr.items(), key=repr)))
        if key in seen:
            continue
        seen.add(key)
        try:
            runs.append((seed, ovr, oracle.run_original(a, seed, ovr)))
            added += 1
        except pcode_emu.Inconclusive:
            continue
    return added


# --- the command line ---------------------------------------------------------------------------------

def sources(args) -> list[Path]:
    """The files to judge. For --drafts, ONLY[file] is the one function its row names (a draft file may hold
    its unit's other functions too, which have rows or files of their own)."""
    if getattr(args, "rejudge", False):
        # (every file that may define a function with a verdict; TARGETS says which of their functions)
        r = subprocess.run(["git", "grep", "-l", "-e", "NON_MATCHING(minor)", "-e", "NON_MATCHING(functional)",
                            "--", "src"], cwd=ROOT, capture_output=True, text=True)
        return [ROOT / p for p in r.stdout.split() if p.endswith(".cpp")]
    if args.minor:
        r = subprocess.run(["git", "grep", "-l", "NON_MATCHING(minor)", "--", "src"], cwd=ROOT, capture_output=True,
                           text=True)
        return [ROOT / p for p in r.stdout.split() if p.endswith(".cpp")]
    if args.survivors:
        # the functions an earlier run (--json) left inconclusive because a mutant passed too
        rows = [o for f in args.survivors for o in json.loads(f.read_text(encoding="utf-8"))
                if o.get("address") and o["verdict"] == "inconclusive" and "passes too" in o.get("detail", "")]
        if args.shard:
            k, n = args.shard
            rows = rows[k - 1::n]
        ONLY.update({(ROOT / o["file"]).resolve(): int(o["address"], 16) for o in rows})
        return list(dict.fromkeys(ROOT / o["file"] for o in rows))
    if args.drafts or args.all_drafts:
        from dread import drafts_index
        rows = [r for r in drafts_index.read(drafts_index.directory(ROOT))
                if r["difference"] == "registers or order" or args.all_drafts and r["difference"] != "match"]
        if args.shard:
            k, n = args.shard
            rows = rows[k - 1::n]
        ONLY.update({(ROOT / r["file"]).resolve(): int(r["address"], 16) for r in rows})
        return [ROOT / r["file"] for r in rows]
    return [p.resolve() for p in args.files]


ONLY: dict[Path, int] = {}
SHARD: tuple[int, int] | None = None   # --minor --shard K/N: judge only the functions in_shard()
DONE: dict[int, dict] = {}             # --resume: address -> the verdict an earlier run reached


def in_shard(address: int, shard: tuple[int, int]) -> bool:
    """--minor --shard K/N: whether a function is in part K. A hash of the address, not a row's place in a list, so
    that the parts stay disjoint and cover every function whichever functions a run skips (--unjudged, --resume)."""
    k, n = shard
    return zlib.crc32(address.to_bytes(8, "little")) % n == k - 1


def read_resume(paths: list[Path], limits: bool = False) -> dict[int, dict]:
    """--resume: address -> verdict, from --json files or their .jsonl companions (one verdict per line; a line a
    stopped run left half written is skipped). A later file's verdict for an address wins. A verdict a limit
    reached (limit_verdict()) is left out, so that the function is judged again, unless `limits` (a supervised
    worker, which takes its supervisor's)."""
    done = {}
    for path in paths:
        text = path.read_text(encoding="utf-8")
        if text.lstrip().startswith("["):
            objs = json.loads(text)
        else:
            objs = []
            for line in text.splitlines():
                with contextlib.suppress(json.JSONDecodeError):
                    objs.append(json.loads(line))
        for o in objs:
            if isinstance(o, dict) and o.get("address") and o.get("digest") and o.get("verdict") \
                    and (limits or not o.get("limit")):
                done[int(o["address"], 16)] = o
    return done


def resumed(address: int, digest_now: str) -> dict | None:
    """The verdict --resume holds for this function, if it was reached on the code it has now, under today's rules,
    and is one record() would take (evidence_ok(): a --prove-only line, or a `proved` one without its cross-check's
    outcome, is judged again)."""
    o = DONE.get(address)
    return o if o is not None and o["digest"] == digest_now and evidence_ok(o) is None else None


def progress_path(json_path: Path | None) -> Path | None:
    """--json OUT: the file each verdict is appended to as it is reached (OUT with the suffix .jsonl)."""
    return json_path.with_suffix(".jsonl") if json_path else None


def append_verdict(path: Path | None, o: dict) -> None:
    """One verdict, one line, on disk before the next function is judged (a stopped run loses none)."""
    if path is not None:
        with path.open("a", encoding="utf-8") as fh:
            fh.write(json.dumps({"rules": RULES, **{k: x for k, x in o.items() if not k.startswith("_")}}) + "\n")


# --- the judgment cache (--cache; tools/equiv_audit.py run, the owner's go-ahead of 2026-12-13) ------------------
# A dry --rejudge that is given --cache FILE takes, for a function whose fingerprint is the one an earlier verdict in
# FILE was reached on, that verdict instead of judging the function again, and marks it "cached". The fingerprint
# (row_fingerprint()) is everything this module's own judgment of the function reads that can differ between two
# runs of the same tree on the same machine: the code as compiled now (its digest), the source text and the
# include/ headers it reaches (with_headers(), which the mutants and own_file_helpers() read), the translation
# unit's IR (the signature, parameters and result size judge() takes from it, and every type and declaration the
# compiler used), the difference's kind, whether it is judged under --any-kind, the committed row, RULES and the
# digest's format, the budget and the cross-check's bound, and, from the original's side (cache_prepare()), the
# function's bytes, the P-code of its instruction words and the global tables of the P-code cache, its snapshot
# (port_lift.SNAPSHOTS), and the ABI facts of the function and of each function its code branches to (facts as the
# complete table holds them before anything is judged: a snapshot, so asking never changes the order facts are
# computed in), and what names an original address across the tree (RESOLVER: the declarations' labels, the clones'
# instantiations and the recorded special members' copies with their statuses). What the whole run shares (the tools, the data files, the original image, the build's recon files)
# is tools/equiv_audit.py's half (cache_context()): it hands this module only entries reached under today's.
# A verdict is taken only when it is a claim (proved, tested, behaves), has today's digest, passes evidence_ok(), and
# no limit stopped it. Without --cache nothing here runs, and no verdict, line or file of a run changes. With it,
# every verdict carries its function's "fingerprint", and a judged one the most memory the process held while the
# function was proved and judged ("peak_mb", a sampled measurement: tools/equiv_audit.py schedules by it) and the
# seconds that took ("seconds").
CACHE_FORMAT = 1                     # raise when what row_fingerprint() covers changes
CACHE: dict[int, dict] | None = None  # --cache: address -> the verdict FILE holds for it
ORIGINAL_PARTS: dict[int, dict] = {}  # address -> the original's side of its fingerprint (cache_prepare())
RESOLVER = "(absent)"                 # what names an address across the tree for every function (cache_prepare())
ABSENT = "(absent)"
PEAK_POLL = 0.5                      # seconds between two measurements of the process's memory (Meter)


def canon(x):
    """`x` as JSON that does not depend on the order a set or a dict was filled in: a fingerprint's input."""
    if dataclasses.is_dataclass(x) and not isinstance(x, type):
        return {"dataclass": type(x).__name__, "fields": [[f.name, canon(getattr(x, f.name))]
                                                          for f in dataclasses.fields(x)]}
    if isinstance(x, dict):
        return {"dict": sorted(([canon(k), canon(v)] for k, v in x.items()), key=lambda kv: json.dumps(kv[0]))}
    if isinstance(x, (set, frozenset)):
        return {"set": sorted((canon(v) for v in x), key=json.dumps)}
    if isinstance(x, (list, tuple)):
        return [canon(v) for v in x]
    if isinstance(x, bytes):
        return {"bytes": x.hex()}
    if x is None or isinstance(x, (str, int, float, bool)):
        return x
    if isinstance(x, Path):
        return {"path": x.as_posix()}
    return {"repr": repr(x)}   # (an object with no other form: an unstable repr only costs a cache miss)


def fingerprint(parts) -> str:
    """The sha256 of canon(parts)."""
    return hashlib.sha256(json.dumps(canon(parts), sort_keys=True, separators=(",", ":")).encode()).hexdigest()


def sha256_text(text: str | None) -> str:
    return ABSENT if text is None else hashlib.sha256(text.encode("utf-8", "surrogatepass")).hexdigest()


def sha256_file(path: Path) -> str:
    if not path.is_file():
        return ABSENT
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for block in iter(lambda: fh.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def branch_targets(code: bytes, address: int) -> list[int]:
    """Every address outside the function that its code branches to directly (B, BL, B.cond, CBZ/CBNZ, TBZ/TBNZ):
    its direct callees, tail calls included, whose ABI facts its judgment reads."""
    out = set()
    end = address + len(code)
    for i in range(0, len(code) - 3, 4):
        w = int.from_bytes(code[i:i + 4], "little")
        if w & 0x7C000000 == 0x14000000:                       # B, BL: imm26
            off, bits = w & 0x3FFFFFF, 26
        elif w & 0xFF000010 == 0x54000000 or w & 0x7E000000 == 0x34000000:   # B.cond, CBZ/CBNZ: imm19
            off, bits = (w >> 5) & 0x7FFFF, 19
        elif w & 0x7E000000 == 0x36000000:                     # TBZ/TBNZ: imm14
            off, bits = (w >> 5) & 0x3FFF, 14
        else:
            continue
        if off & (1 << (bits - 1)):
            off -= 1 << bits
        t = address + i + 4 * off
        if not address <= t < end:
            out.add(t)
    return sorted(out)


def read_cache(path: Path) -> dict[int, dict]:
    """--cache: address -> an earlier verdict with its fingerprint, from a --json file or a .jsonl one. Fails open to
    judging: a file that cannot be read or parsed is empty, and an entry without an address, a fingerprint, a digest
    and a claim's verdict is left out (a later entry for an address wins)."""
    try:
        text = path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError):
        return {}
    objs = []
    if text.lstrip().startswith("["):
        with contextlib.suppress(json.JSONDecodeError):
            objs = json.loads(text)
    else:
        for line in text.splitlines():
            with contextlib.suppress(json.JSONDecodeError):
                objs.append(json.loads(line))
    out = {}
    for o in objs if isinstance(objs, list) else []:
        if not isinstance(o, dict) or not all(isinstance(o.get(k), str) and o.get(k)
                                              for k in ("address", "fingerprint", "digest", "verdict")):
            continue
        with contextlib.suppress(ValueError):
            out[int(o["address"], 16)] = o
    return out


def resolver_part() -> str:
    """RESOLVER: what names an original address across src/ and include/, not from the function's own unit: the
    declarations' address labels and comments, the clones' instantiations, and the recorded special members' copies
    with their functions' statuses, which say what address a symbol of our object stands for (tools/check.py's diff
    cache reads them alike)."""
    import check
    from dread import special_copies
    return fingerprint([check.labels().digest(), clone_names(), special_copies.digest_rows()])


def cache_prepare(ctx: Context, targets, pcode: Path | None = None, snapshots: Path | None = None,
                  resolver=resolver_part) -> None:
    """The original's side of each target's fingerprint (ORIGINAL_PARTS), before anything is judged: its bytes, the
    P-code of its words (and the cache's global tables; `pcode`, default build/port/pcode_cache.pickle), its snapshot
    (`snapshots`, default port_lift.SNAPSHOTS), and the ABI facts of the function and of its branch_targets(), read
    from a copy of the facts' tables as loaded (never asked: asking computes, in an order); and RESOLVER, every
    function's. A target whose bytes or P-code cannot be read gets a part cache_hit() refuses."""
    import pickle
    global RESOLVER
    if snapshots is None:
        import port_lift
        snapshots = port_lift.SNAPSHOTS
    pcode = ROOT / "build" / "port" / "pcode_cache.pickle" if pcode is None else pcode
    RESOLVER = resolver()
    af = ctx.af
    tables = {k: dict(getattr(af, k, None) or {}) for k in ("_facts", "_ret", "_saved_ret", "_shape", "_main")}
    db = None
    if pcode.is_file():
        try:
            with pcode.open("rb") as fh:
                db = pickle.load(fh)
        except Exception:   # (an unreadable cache is no input of a fingerprint: every target misses)
            db = None
    ops = db.get("ops") if isinstance(db, dict) and isinstance(db.get("ops"), dict) else None
    shared = fingerprint([db.get(k) for k in ("userops", "registers", "opcodes")]) if ops is not None else ABSENT
    for a in sorted(targets or ()):
        try:
            code = ctx.orig.function(a)
        except Exception:
            ORIGINAL_PARTS[a] = {"original": ABSENT}
            continue
        words = sorted({int.from_bytes(code[i:i + 4], "little") for i in range(0, len(code) - 3, 4)})
        ORIGINAL_PARTS[a] = {
            "original": hashlib.sha256(code).hexdigest(),
            "pcode": ABSENT if ops is None else fingerprint([shared, [[w, ops.get(w, ABSENT)] for w in words]]),
            "snapshot": sha256_file(snapshots / f"fn_{a:x}.snap"),
            "facts": fingerprint([[x, [t.get(x, ABSENT) for t in tables.values()]]
                                  for x in [a] + branch_targets(code, a)])}
    del db, ops


def row_fingerprint(row: dict, committed: dict | None, text: str, ll: str | None, args, any_kind: bool) -> str:
    """The fingerprint of one function's judgment (the section's comment): `row` as main() builds it (address, file,
    digest, kind, similarity, size), its committed row, the source text with its headers, the unit's IR."""
    a = int(row["address"], 16)
    return fingerprint({
        "format": CACHE_FORMAT, "rules": RULES, "digest_format": DIGEST,
        "row": {k: row.get(k) for k in ("address", "file", "digest", "kind", "similarity", "size")},
        "committed": {k: (committed or {}).get(k) for k in ("digest", "verdict", "rules", "proof", "crosscheck")},
        "text": sha256_text(text), "ir": sha256_text(ll),
        "signature": SIGNATURES.get(a), "params": PARAMS.get(a), "result_size": RESULT_SIZES.get(a),
        "any_kind": any_kind, "budget": args.budget, "cross_check_memory": args.cross_check_memory,
        "kill": KILL, "tce": TCE, "resolver": RESOLVER, "original": ORIGINAL_PARTS.get(a, ABSENT)})


def cache_hit(address: int, fp: str, digest_now: str) -> dict | None:
    """The verdict --cache holds for this function, marked "cached", if it was reached on this fingerprint and is a
    claim a judgment of today's code under today's rules could record (evidence_ok()), with no limit reached."""
    o = (CACHE or {}).get(address)
    part = ORIGINAL_PARTS.get(address)
    if not isinstance(part, dict) or ABSENT in (part.get("original", ABSENT), part.get("pcode", ABSENT)) \
            or RESOLVER == ABSENT:   # (an original side that could not be read: no hit, whatever FILE says)
        return None
    if o is None or o.get("fingerprint") != fp or o.get("digest") != digest_now or o.get("limit") \
            or o.get("prove_only") or o.get("verdict") not in (PROVED, TESTED, BEHAVES) or evidence_ok(o) is not None:
        return None
    return {**{k: x for k, x in o.items() if k not in ("peak_mb", "seconds")}, "cached": True}


class Meter:
    """With --cache: the most memory the process and the processes it started held (tree_memory(), sampled every
    PEAK_POLL seconds) and the seconds spent while each function was the current one (at()). What the process held
    before a function started counts toward its peak, so a peak is if anything too high (the scheduler's bound)."""

    def __init__(self, measure=None, poll: float = PEAK_POLL, clock=time.monotonic):
        import os
        import threading
        if measure is None:
            def measure(pid=os.getpid()):
                return tree_memory(pid)
        self.measure, self.poll, self.clock = measure, poll, clock
        self.peak: dict[int, int] = {}
        self.spent: dict[int, float] = {}
        self.current, self.since = None, clock()
        self.done = threading.Event()
        self.thread = threading.Thread(target=self._watch, daemon=True)
        self.thread.start()

    def _sample(self) -> None:
        a = self.current
        if a is not None:
            self.peak[a] = max(self.peak.get(a, 0), self.measure())

    def _watch(self) -> None:
        while not self.done.wait(self.poll):
            self._sample()

    def at(self, address: int | None) -> None:
        """`address` is the function being proved or judged from now (None: none)."""
        now = self.clock()
        if self.current is not None:
            self._sample()
            self.spent[self.current] = self.spent.get(self.current, 0.0) + now - self.since
        self.current, self.since = address, now
        self._sample()

    def stop(self) -> None:
        self.at(None)
        self.done.set()
        self.thread.join()

    def of(self, address: int) -> dict:
        return {"peak_mb": round(self.peak.get(address, 0) / 2 ** 20), "seconds": round(self.spent.get(address, 0.0), 1)}


def compile_all(files: list[Path]) -> list[tuple[Path, Path, str]]:
    """[(source, object, error)] with the project compiler; objects under build/equiv/."""
    import buildcfg
    from concurrent.futures import ThreadPoolExecutor

    def one(src: Path):
        rel = src.relative_to(ROOT) if src.is_relative_to(ROOT) else Path(src.name)
        obj = WORK / rel.with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        r, why = compile_run(buildcfg.cxx_command(src, obj), text=True)
        if why:   # a limit stopped it: its reason, in place of the compiler's first error line
            return src, obj, why
        return src, obj, "" if r.returncode == 0 else (r.stderr.strip().splitlines() or ["compiler failed"])[0]
    with ThreadPoolExecutor(8) as ex:
        return list(ex.map(one, files))


def restamp_plan(table: dict[int, dict], found: dict[int, list]) -> tuple[dict[int, str], list[int], list[tuple[int, str]]]:
    """--restamp's decision, from `found` (address -> the functions of objects that define it, asmdiff.ObjFunction):
    ({address: new digest} for the rows whose digest is an older format's digest of that code (digest_a2(),
    code_identity(), "a1", or legacy_digest()), [the rows already in today's format of that code], [(address, why)]
    for the rows refused:
    a digest that is no digest of the code src/ compiles to now (the row was stale before), no function of src/ at
    the address, or two definitions that disagree). Nothing is judged; a refused row is left as it is."""
    new, same, refused = {}, [], []
    for a in sorted(table):
        d = table[a]["digest"]
        fs = found.get(a, [])
        if not fs:
            refused.append((a, "no function of src/ is defined at it"))
            continue
        if any(digest_of(f) == d for f in fs):
            same.append(a)
            continue
        hits = {digest_of(f) for f in fs
                if d in (digest_a2(f), code_identity(f.code, f.relocs), legacy_digest(f.code, f.relocs))}
        if len(hits) == 1:
            new[a] = hits.pop()
        elif hits:
            refused.append((a, f"{len(hits)} definitions of the same old code with other read-only data"))
        else:
            refused.append((a, "its digest is not one of the code src/ compiles to now, in any format (stale)"))
    return new, same, refused


def table_functions(orig, table: dict[int, dict], who: str) -> dict[int, list]:
    """{address: [(object, asmdiff.ObjFunction)]} for the rows of `table`: every file of src/ with a NON_MATCHING
    mark compiled (under --work; a row of a function marked major, an `inconclusive` row left after a mark moved
    back, is found too) and its functions placed by check.py's own comparison with the original `orig`."""
    import asmdiff
    import check
    r = subprocess.run(["git", "grep", "-l", "-F", "NON_MATCHING(", "--", "src"], cwd=ROOT, capture_output=True,
                       text=True)
    files = [ROOT / f for f in r.stdout.split() if f.endswith(".cpp")]
    rows, _ = check.load_csv()
    by_name = check.csv_by_name(rows)
    found: dict[int, list] = collections.defaultdict(list)
    for src, obj, err in compile_all(files):
        if err:
            print(f"{who}: {src.relative_to(ROOT).as_posix()} does not compile: {err}")
            continue
        funcs = asmdiff.read_object(obj)
        by_symbol = {f.symbol: f for f in funcs}
        results = check.diff_with_targets(funcs, orig, by_name, source=src.relative_to(ROOT).as_posix())[0]
        for res in results:
            if res.address in table and res.symbol in by_symbol:
                found[res.address].append((obj, by_symbol[res.symbol]))
    return found


# --- a rise of RULES that changes only some functions' runs (data/equivalence_kept.csv) ----------------------
SMALL_BODY = re.compile(r"(?:^|; )(\d+) of \d+ mutants rejected")   # (after a "rules D relaxed; " note, too)


# The one rise carried() was written and reviewed for. A later rise of RULES must write its own predicate (what
# its new rules can change, and so which rows it may carry), have it reviewed, and set these anew: --carry refuses
# to run under any other RULES, and carried() keeps no row of any other rules number.
CARRY_FROM, CARRY_TO = 13, 14
STATICS_AGREE = "agree"   # carried()'s `statics`: every function at the address found and static_verdict() said None


def carried(row: dict, statics: str | None) -> bool:
    """Whether a row judged under rules CARRY_FROM stays current under CARRY_TO (2026-12-10, the second review's
    R2-16 and R2-17): its verdict could not change under the new rules. Fail-closed: only a row of rules CARRY_FROM,
    only when `statics` is STATICS_AGREE (the caller found the function and static_verdict() refused none of the
    function-local statics it names; None, not checked, or a reason refuses), and not when it is a `behaves` verdict
    that rested on the small-body exception (fewer than MIN_REJECTED mutants rejected), which now also needs a
    function that uses nothing of its own file. No other rule changed from 13 to 14, so every other row's run is
    the same."""
    if row.get("rules") != str(CARRY_FROM) or statics != STATICS_AGREE:
        return False
    if row["verdict"] == BEHAVES:
        m = SMALL_BODY.search(row["detail"])
        if m is None or int(m.group(1)) < MIN_REJECTED or "a small body" in row["detail"]:
            return False
    return True


def carry(version: str, write: bool, path: Path = TABLE, kept_path: Path = KEPT_TABLE) -> int:
    """--carry: after a rise of RULES that changes only some functions' runs, write data/equivalence_kept.csv: the
    rows judged under CARRY_FROM that carried() keeps current, by address; refused (exit 2) unless RULES is
    CARRY_TO. Judges nothing (the statics' comparison
    is static_verdict(), on the code src/ compiles to now; a row whose code changed since is stale by its digest
    anyway). Every other row is stale until judged again (--rejudge --only, then --write-from). Dry unless `write`;
    the file it writes holds only addresses that have a row."""
    if RULES != CARRY_TO:
        print(f"equiv_test --carry: refused: carried() was written for the rise from rules {CARRY_FROM} to "
              f"{CARRY_TO}, and RULES is {RULES}. A new rise must write its own predicate (what its rules can change) "
              "and have it reviewed before any row is carried; set CARRY_FROM and CARRY_TO with it.")
        return 2
    table = read_table(path)
    prev = str(CARRY_FROM)
    under = {a: r for a, r in table.items() if r["rules"] == prev}
    ctx = Context(version)
    found = table_functions(ctx.orig, under, "carry")
    keep, touched, with_statics = [], [], 0
    for a in sorted(under):
        statics = STATICS_AGREE if found.get(a) else "no function of src/ found at it to check its statics"
        for obj, f in found.get(a, ()):
            with_statics += bool(f.statics)
            if f.statics and (got := static_verdict(ctx, obj, a, f)) is not None:
                statics = got[1]
                break
        if carried(under[a], statics):
            keep.append(a)
        else:
            touched.append(a)
            print(f"not carried: {a:#x} ({under[a]['verdict']}): "
                  + (short(statics, 100) if statics != STATICS_AGREE
                     else "a `behaves` verdict on the small-body exception"))
    print(f"equiv_test --carry: of {len(under)} rows under rules {prev} ({with_statics} of whose functions name a "
          f"function-local static of ours), {len(keep)} carried to rules {RULES}, {len(touched)} to judge again" +("" if write else "; dry run (--write writes " +
                                               kept_path.relative_to(ROOT).as_posix() + ")"))
    if write:
        with kept_path.open("w", newline="", encoding="utf-8") as fh:
            fh.write("rules,address\n" + "".join(f"{prev},{a:#x}\n" for a in keep))
    return 0


def restamp(version: str, write: bool, path: Path = TABLE) -> int:
    """--restamp: a digest-format change without judging again. Each row of data/equivalence.csv whose digest is
    an older format's digest (restamp_plan) of the code src/ compiles to now gets today's digest of that same
    code; its verdict, rules and detail stay. A row that matches no format of the current code is refused, listed
    and left alone: nothing unverified is stamped. It compiles every file of src/ with a NON_MATCHING mark (under
    --work) and needs the game files to tell which function is at which address.
    Dry unless `write`; exit 1 when a row was refused."""
    import asmdiff
    table = read_table(path)
    found = {a: [f for _, f in fs] for a, fs in table_functions(asmdiff.Original(version), table, "restamp").items()}
    new, same, refused = restamp_plan(table, found)
    for a, why in refused:
        print(f"REFUSED  {a:#x}  ({table[a]['verdict']}): {why}")
    with_statics = sum(1 for a in new if any(getattr(f, "statics", ()) for f in found[a]))
    print(f"restamp: {len(new)} rows {'rewritten' if write else 'would be rewritten'} as {DIGEST} "
          f"({with_statics} of them name a function-local static, whose initial bytes the {DIGEST} digest adds), "
          f"{len(same)} already {DIGEST}, "
          f"{len(refused)} refused (left as they are){'' if write else '; dry run (--write applies it)'}")
    if write and new:
        # (the code was compiled with the table unlocked: under the lock, read it again and stamp only the rows that
        # still carry the digest this run judged)
        with table_lock(path):
            now = read_table(path)
            for a, d in new.items():
                if a in now and now[a]["digest"] == table[a]["digest"]:
                    now[a]["digest"] = d
            write_table(now, path)
    return 1 if refused else 0


# --- the per-function limits (--max-seconds-per-function, --max-memory-mb) --------------------------------
# One function can hold several GB and run for tens of minutes (2026-12-04: three drafts past 10 GB, one at
# 5 GB for 15 minutes). With a limit, the run is supervised: this process judges nothing itself; it starts a
# worker, the same command line in a child process (WORKER in its environment), which judges the functions in
# order and says on a file which one it starts (WorkerFiles.starts) and on another each verdict it reaches
# (WorkerFiles.progress). The supervisor measures the worker's memory and the current function's wall clock every
# LIMIT_POLL seconds; past a limit it kills the worker, gives that function a limit verdict (limit_verdict:
# `inconclusive`, never a pass) and starts another worker, which takes every verdict reached so far as resumed
# and goes on with the next function. A kill leaves no shared state half updated, in memory or on disk: the
# worker's memory goes with it, the table is written by the supervisor alone, at the end, and the files a worker
# writes are either written whole before they are read (the P-code cache, by replacement) or rewritten by the
# next one (objects, mutants). The last worker's verdicts, in order, are the run's (summary, --json, --write).
LIMIT_POLL = 1.0          # seconds between measurements of the worker
WORKER = "DREAD_EQUIV_WORKER"   # the environment variable that makes a process a worker: its files, as JSON
LIMIT_RESPAWNS = 3        # workers in a row that may end with no new verdict before the run gives up


@dataclasses.dataclass
class WorkerFiles:
    progress: str   # .jsonl: every verdict reached so far, the supervisor's limit verdicts too (read as --resume)
    starts: str     # .jsonl: the function a worker starts, one line each (its row: file, address, digest, ...)
    out: str        # .json: the worker's whole list of verdicts, written when it has judged every function


def limit_verdict(row: dict, limit: str, why: str) -> dict:
    """The verdict of a function stopped at a limit (`limit`: "memory", "time" or "exit"): `inconclusive`, marked
    so (its "limit" field) that --write records nothing for it (_record) and --resume judges it again (read_resume):
    a limit says what the machine could afford, not what the function does. A proved function (row["proof"]) stopped
    in its cross-check is no exception, unlike cross_check()'s own bound, which leaves it proved: the limits grant
    nothing (a --cross-check-memory under --max-memory-mb lets that bound act first); its detail names the proof."""
    proof = row.get("proof")
    return {**{k: x for k, x in row.items() if not k.startswith("_") and k != "proof"}, "verdict": "inconclusive",
            "limit": limit, "detail": f"limit: {limit} ({why})"
            + (f"; the {proof} proof holds, its cross-check was stopped" if proof else "")}


def read_jsonl(path: Path) -> list[dict]:
    """The objects of a .jsonl file, a line left half written skipped; [] when there is no file."""
    objs = []
    with contextlib.suppress(FileNotFoundError):
        for line in path.read_text(encoding="utf-8").splitlines():
            with contextlib.suppress(json.JSONDecodeError):
                objs.append(json.loads(line))
    return objs


def worker_command() -> list[str]:
    """This process's own command line (the script that started it, a wrapper of this module's included)."""
    return [sys.executable, *sys.orig_argv[1:]]


def supervise(max_seconds: float | None, max_memory_mb: float | None, files: WorkerFiles, command=None,
              measure=tree_memory, poll: float = LIMIT_POLL, clock=time.monotonic) -> list[dict] | int:
    """Run workers (`command`, default worker_command()) until one has judged every function: its verdicts, or an
    exit code when a worker failed with no function to blame. A worker past `max_memory_mb` (measure(pid), bytes:
    the worker and the processes it started, tree_memory) or whose current function has run past `max_seconds` is
    killed, with what it started (kill_tree), and that function given limit_verdict(); a worker that ends by itself
    while judging a function (a crash) gives it a limit verdict too ("exit"). Each function's time and peak memory
    are printed as it ends."""
    import os
    progress, starts, out = Path(files.progress), Path(files.starts), Path(files.out)
    idle = 0
    while True:
        starts.write_text("", encoding="utf-8")
        out.unlink(missing_ok=True)
        before = len(read_jsonl(progress))
        proc = subprocess.Popen(command or worker_command(), env={**os.environ, WORKER: json.dumps(
            dataclasses.asdict(files))})
        cur, since, peak, seen, stop = None, 0.0, 0, 0, None
        try:
            while True:
                try:
                    rc = proc.wait(poll)
                    break
                except subprocess.TimeoutExpired:
                    pass
                lines = read_jsonl(starts)
                if len(lines) > seen:
                    if cur is not None:
                        print(f"  {cur['address']}: {clock() - since:.0f} s, peak {peak / 2 ** 30:.1f} GB", flush=True)
                    cur, since, peak, seen = lines[-1], clock(), 0, len(lines)
                mem = measure(proc.pid)
                peak = max(peak, mem)
                if cur is None:
                    continue
                spent = clock() - since
                if max_memory_mb and mem > max_memory_mb * 2 ** 20:
                    stop = ("memory", f"past {max_memory_mb:g} MB after {spent:.0f} s")
                elif max_seconds and spent > max_seconds:
                    stop = ("time", f"past {max_seconds:g} s; {mem / 2 ** 30:.1f} GB at the end")
                if stop:
                    kill_tree(proc.pid)
                    rc = proc.wait()
                    break
        except BaseException:   # (the supervisor stopped: no worker is left running on its own)
            kill_tree(proc.pid)
            proc.wait()
            raise
        if stop is None and rc == 0 and out.is_file():
            if cur is not None:
                print(f"  {cur['address']}: {clock() - since:.0f} s, peak {peak / 2 ** 30:.1f} GB", flush=True)
            return json.loads(out.read_text(encoding="utf-8"))
        lines = read_jsonl(starts)
        cur = lines[-1] if lines else None
        done = {o.get("address") for o in read_jsonl(progress)[before:]}
        if stop is None:
            if cur is None or cur["address"] in done:
                print(f"equiv_test: the worker ended (exit {rc}) with no function to blame", flush=True)
                return rc or 2
            stop = ("exit", f"the worker process ended with exit code {rc}")
        if cur is not None and cur["address"] not in done:
            print(f"  {cur['address']}: limit: {stop[0]} ({stop[1]}); peak {peak / 2 ** 30:.1f} GB", flush=True)
            append_verdict(progress, limit_verdict(cur, *stop))
            idle = 0
        else:
            idle += 1   # (killed between two functions: the next worker resumes the one just done)
            if idle >= LIMIT_RESPAWNS:
                print(f"equiv_test: {idle} workers in a row reached no verdict", flush=True)
                return 2


def worker_files() -> WorkerFiles | None:
    """This process's files when it is a supervised worker (WORKER), else None."""
    import os
    spec = os.environ.get(WORKER)
    return WorkerFiles(**json.loads(spec)) if spec else None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter,
                                 fromfile_prefix_chars="@")
    ap.add_argument("--version", required=True)
    ap.add_argument("files", nargs="*", type=Path)
    ap.add_argument("--minor", action="store_true", help="every file under src/ with NON_MATCHING(minor)")
    ap.add_argument("--drafts", action="store_true", help="the `registers or order` rows of drafts/index/")
    ap.add_argument("--all-drafts", action="store_true",
                    help="every row of drafts/index/ whatever its difference (implies --any-kind)")
    ap.add_argument("--any-kind", action="store_true",
                    help="judge functions of any difference; a pass of one whose difference is not registers or "
                         "order is `behaves`")
    ap.add_argument("--survivors", type=Path, nargs="+", metavar="JSON",
                    help="the functions these --json runs left inconclusive because a mutant passed too (--any-kind)")
    ap.add_argument("--no-kill", action="store_true",
                    help="no targeted search for a mutant that passes: the mutation check as before 2026-11-19")
    ap.add_argument("--no-tce", action="store_true",
                    help="no compiler equivalence for a mutant no input tells apart (as before the second 2026-11-19 change)")
    ap.add_argument("--shard", type=lambda t: tuple(int(x) for x in t.split("/")), metavar="K/N",
                    help="with --drafts, --all-drafts, --survivors or --rejudge: only every N-th row from the K-th; "
                         "with --minor: the functions whose address hashes to part K (parallel runs; give each its "
                         "own --work and --json, then --write-from)")
    ap.add_argument("--write", action="store_true", help="record verdicts of functions under src/ in data/equivalence.csv")
    ap.add_argument("--json", type=Path,
                    help="write every verdict with its detail; each is also appended to the same path with the "
                         "suffix .jsonl as it is reached, so a stopped run loses none (see --resume)")
    ap.add_argument("--resume", type=Path, nargs="+", metavar="FILE",
                    help="take the verdicts these .jsonl or --json files hold for functions whose code has not "
                         "changed since (same digest) and judge only the others; the taken ones count as this "
                         "run's (summary, --json, --write)")
    ap.add_argument("--restamp", action="store_true",
                    help="judge nothing: list the rows of data/equivalence.csv whose digest is an older format's "
                         "digest of the code src/ compiles to now, and the rows that match no format (refused); "
                         "with --write, rewrite the former in today's format (see restamp()). Exit 1 if any is refused")
    ap.add_argument("--budget", type=float, default=60.0, help="seconds per function (default 60)")
    ap.add_argument("--cross-check-memory", type=float, default=CROSS_CHECK_MEMORY, metavar="GB",
                    help="stop the emulator cross-check of a proved function once the process holds this much "
                         f"memory (default {CROSS_CHECK_MEMORY:g}); the verdict stays proved and says so. It also "
                         f"stops after {CROSS_CHECK_SLACK:g} times --budget")
    ap.add_argument("--max-seconds-per-function", type=float, metavar="SECONDS",
                    help="judge in a worker process (supervise()) and stop a function that runs longer than this, wall "
                         "clock: it is `inconclusive` (limit: time), not written by --write, judged again by --resume, "
                         "and the run goes on with the next function. Default: no limit")
    ap.add_argument("--max-memory-mb", type=float, metavar="MB",
                    help="the same for the worker's memory (commit charge or working set): past this, the function "
                         "being judged is `inconclusive` (limit: memory), a proved one's cross-check included (a "
                         "--cross-check-memory below it stops that first and keeps it proved). Default: no limit")
    ap.add_argument("--rejudge", action="store_true",
                    help="every function with a row in data/equivalence.csv, whatever its verdict and rules, judged "
                         "again (nothing else is judged; a `behaves` row's function under --any-kind, the others "
                         "only when their difference is registers or order). With --write, a row whose function is "
                         "no longer a non-matching function of src/, or whose difference is no longer registers or "
                         "order, is taken out")
    ap.add_argument("--only", nargs="+", metavar="ADDR",
                    help="with --rejudge: only the rows at these addresses (0x...), before --shard; not with --write "
                         "(a partial --rejudge --write would take the other rows out). @FILE reads arguments from FILE, "
                         "one per line (tools/equiv_audit.py)")
    ap.add_argument("--cache", type=Path, metavar="FILE",
                    help="with a dry --rejudge: take the verdict FILE (--json or .jsonl) holds for a function whose "
                         "fingerprint is the one it was reached on (row_fingerprint(); a claim, today's digest and "
                         "rules, no limit) instead of judging it, marked \"cached\"; every verdict carries its "
                         "fingerprint, and a judged one its peak memory and seconds. An empty FILE judges everything "
                         "and records them (tools/equiv_audit.py run --cache)")
    ap.add_argument("--prune", action="store_true",
                    help="judge nothing: list the rows of data/equivalence.csv whose function is a byte match now "
                         "(status O in data/functions/) or defined by no source; with --write, take them out. "
                         "Run tools/check.py --update first so the statuses are current")
    ap.add_argument("--unjudged", action="store_true",
                    help="with --minor: only the functions that have no row in data/equivalence.csv, or a `stale` one")
    ap.add_argument("--work", type=Path, help="objects, IR and mutants under this directory (default build/equiv/)")
    ap.add_argument("--write-from", type=Path, nargs="+", metavar="JSON",
                    help="judge nothing: record the verdicts of src/ functions these --json runs hold (parallel shards)")
    ap.add_argument("--symbolic", action="store_true",
                    help="accepted and ignored: since 2026-12-01 the renaming walk and the symbolic proof both run by "
                         "default")
    ap.add_argument("--prove-only", action="store_true",
                    help="a dry run: the renaming walk and the symbolic proof only, no emulator; verdicts `proved` or "
                         "`not proved`, never written (marked so: --write-from and --resume refuse it)")
    ap.add_argument("--evidence-from", type=Path, nargs="+", metavar="JSON",
                    help="judge nothing: fill the proof and crosscheck columns of `proved` rows judged before they "
                         "existed, from the --json files of the run that judged them (only a row an entry is exactly: "
                         "address, digest, verdict and detail); with --write, apply it")
    ap.add_argument("--carry", action="store_true",
                    help="judge nothing: after a rise of RULES that changes only some functions' runs, list the rows "
                         "under the previous rules it leaves current (carried()); with --write, write them to "
                         "data/equivalence_kept.csv. Needs the game files")
    args = ap.parse_args()
    from dread import unflippable
    unflippable.VERSION = args.version   # (the image the second prover of the table reads jump tables from)
    if args.prove_only and args.write:
        ap.error("--prove-only writes nothing and decides nothing: not with --write")
    if args.unjudged and not args.minor:
        ap.error("--unjudged goes with --minor")
    if args.shard and not (len(args.shard) == 2 and 1 <= args.shard[0] <= args.shard[1]):
        ap.error("--shard K/N: 1 <= K <= N")
    if args.json and progress_path(args.json) == args.json:
        ap.error("--json OUT: not a .jsonl path (OUT.jsonl is where each verdict goes as it is reached)")
    global SHARD
    if args.shard and args.minor and not args.rejudge:
        SHARD = args.shard
    for limit in (args.max_seconds_per_function, args.max_memory_mb):
        if limit is not None and limit <= 0:
            ap.error("--max-seconds-per-function and --max-memory-mb take a positive number")
    if args.resume:
        DONE.update(read_resume(args.resume))   # (before --json's .jsonl is started afresh: it may be one of them)
    worker = worker_files()
    if worker is not None:   # (a supervised worker: the supervisor writes the table and the --json, and keeps time)
        DONE.update(read_resume([Path(worker.progress)], limits=True))
        args.write, args.json = False, None
        args.max_seconds_per_function = args.max_memory_mb = None
    if args.evidence_from or args.carry:
        if args.evidence_from and args.carry or args.rejudge or args.restamp or args.write_from or args.json \
                or args.prune:
            ap.error("--evidence-from and --carry judge nothing: one at a time, with nothing but --write")
        if args.work:
            globals()["WORK"] = args.work.resolve()
        return evidence_from(args.evidence_from, args.write) if args.evidence_from else carry(args.version, args.write)
    if args.prune:
        if args.rejudge or args.restamp or args.write_from or args.json:
            ap.error("--prune judges and rewrites nothing else: not with --rejudge, --restamp, --write-from or --json")
        return prune(args.version, args.write)
    if args.cache is not None:
        if not args.rejudge or args.write or args.write_from or args.prove_only:
            ap.error("--cache goes with a dry --rejudge: not with --write, --write-from or --prove-only")
        global CACHE
        CACHE = read_cache(args.cache)
    if args.only is not None:
        if not args.rejudge or args.write:
            ap.error("--only goes with --rejudge, and not with --write")
        try:
            only = {int(x, 16) for x in args.only if x.strip()}
        except ValueError:
            ap.error("--only: addresses as 0x...")
    behaved: set[int] = set()   # --rejudge: the functions judged under --any-kind (their row said `behaves`)
    if args.rejudge:
        behaved = {a for a, r in read_table().items() if r["verdict"] == BEHAVES}
    args.any_kind = args.any_kind or args.all_drafts or bool(args.survivors)
    global KILL, TCE, WORK, TARGETS
    KILL = not args.no_kill
    TCE = not args.no_tce
    if args.work:
        WORK = args.work.resolve()
    if args.restamp:
        if args.rejudge or args.write_from or args.json:
            ap.error("--restamp judges nothing: not with --rejudge, --write-from or --json")
        return restamp(args.version, args.write)
    if args.write_from:
        return record([o for f in args.write_from for o in json.loads(f.read_text(encoding="utf-8"))])
    if args.rejudge:
        TARGETS = sorted(a for a in read_table() if args.only is None or a in only)
        if args.shard:
            k, n = args.shard
            TARGETS = TARGETS[k - 1::n]
        TARGETS = set(TARGETS)
    elif args.unjudged:
        TARGETS = None
        UNJUDGED.update(a for a, r in read_table().items() if r["verdict"] != STALE)   # (a stale row is judged)
    files = sources(args)
    if not files:
        ap.error("no files: name some, or --minor, or --drafts")
    if args.max_seconds_per_function or args.max_memory_mb:
        import os
        import shutil
        home = WORK / "workers" / str(os.getpid())
        shutil.rmtree(home, ignore_errors=True)
        home.mkdir(parents=True)
        wf = WorkerFiles(str(progress_path(args.json) or home / "progress.jsonl"), str(home / "starts.jsonl"),
                         str(home / "out.json"))
        Path(wf.progress).parent.mkdir(parents=True, exist_ok=True)
        # (the verdicts --resume gave first: the workers read them from there, and --resume's file may be this one)
        Path(wf.progress).write_text("", encoding="utf-8")
        for o in DONE.values():
            append_verdict(Path(wf.progress), o)
        got = supervise(args.max_seconds_per_function, args.max_memory_mb, wf)
        if isinstance(got, int):
            return got
        shutil.rmtree(home, ignore_errors=True)
        return finish(got, args)

    import asmdiff
    import check
    import port_lift
    ctx = Context(args.version)
    meter = committed = None
    if CACHE is not None:   # (the original's side of each fingerprint, before anything is judged)
        cache_prepare(ctx, TARGETS)
        committed = read_table()
        meter = Meter()
    rows, _ = check.load_csv()
    by_name = check.csv_by_name(rows)
    jobs = []  # (address, object, source text, source, code)
    out = []
    for src, obj, err in compile_all(files):
        if meter is not None:
            meter.at(None)
        rel = src.relative_to(ROOT).as_posix() if src.is_relative_to(ROOT) else str(src)
        if err:
            if SHARD is None or SHARD[0] == 1:   # (no address to shard by: the first part reports it)
                out.append({"file": rel, "address": "", "verdict": "inconclusive",
                            "detail": f"does not compile: {err}"})
            continue
        funcs = asmdiff.read_object(obj)
        codes = {f.symbol: f.code for f in funcs}
        by_symbol = {f.symbol: f for f in funcs}
        SOURCES[obj] = rel
        results, _, _, targets = check.diff_with_targets(funcs, ctx.orig, by_name, source=rel)
        mine = [res for res in results if not res.bytes_match and ONLY.get(src.resolve(), res.address) == res.address
                and (TARGETS is None or res.address in TARGETS) and (SHARD is None or in_shard(res.address, SHARD))]
        if not mine:
            continue
        text = with_headers(src.read_text(encoding="utf-8", errors="replace"))
        ll = ir_text(src)
        for res in mine:
            kind = asmdiff.classify(ctx.orig.function(res.address), codes[res.symbol]).split(" ")[0]
            row = {"file": rel, "address": f"{res.address:#x}", "size": res.orig_size,
                   "digest": digest_of(by_symbol[res.symbol])}
            row["kind"] = kind
            row["similarity"] = round(100 * res.score, 1)
            sig = ir_signature(ll, res.symbol) if ll else None
            if sig is not None:
                SIGNATURES[res.address] = sig
            params = ir_signature(ll, res.symbol, _IR_SKIP_PARAMS) if ll else None
            if params is not None and params[1] is not None:
                PARAMS[res.address] = params[1]   # (strict(): a recursion's argument registers, SELF_ARGS)
            size = result_size(ll, res.symbol) if ll else None
            if size:
                RESULT_SIZES[res.address] = size
            if CACHE is not None:
                row["fingerprint"] = row_fingerprint(row, committed.get(res.address), text, ll, args,
                                                     args.any_kind or res.address in behaved)
            if res.address in UNJUDGED:
                continue
            if (done := resumed(res.address, row["digest"])) is not None:
                if CACHE is not None and done.get("fingerprint") != row["fingerprint"]:
                    done = {k: x for k, x in done.items() if k != "fingerprint"}   # (reached on other inputs)
                out.append(done)
                continue
            if CACHE is not None:
                if (hit := cache_hit(res.address, row["fingerprint"], row["digest"])) is not None:
                    out.append(hit)
                    continue
                meter.at(res.address)
            # A function-local static of ours placed at the original's object: its initial bytes before anything
            # else (static_verdict(); neither proof nor the emulator, which reads the original's bytes there,
            # sees them)
            if by_symbol[res.symbol].statics:
                got = static_verdict(ctx, obj, res.address, by_symbol[res.symbol])
                if got is not None:
                    out.append({**row, "verdict": got[0], "detail": got[1]})
                    continue
            proof = None
            if kind == "registers":   # the walk first, then the symbolic proof (the module's docstring)
                proved, why = prove_renaming(ctx, res, codes[res.symbol], targets, sig)
                if proved:
                    proof = "walk"
                else:
                    row["_unproved"] = why
            if proof is None and asmdiff.same_instructions(kind):
                proved, why = prove_order(ctx, res, codes[res.symbol], targets, sig, obj)
                if proved:
                    proof = "symbolic"
                else:
                    row["_unproved_symbolic"] = why
            if args.prove_only:   # (marked: record() refuses it, so a dry run's output never becomes a row)
                if proof is not None:
                    out.append({**row, "verdict": PROVED, "detail": f"{proof}: {PROOFS[proof]}", "prove_only": True,
                                "proof": proof, "crosscheck": "none"})
                elif asmdiff.same_instructions(kind):
                    out.append({**row, "verdict": "not proved", "prove_only": True, "detail": "; ".join(
                        f"{k}: {row[w]}" for k, w in (("walk", "_unproved"), ("symbolic", "_unproved_symbolic"))
                        if row.get(w))})
                continue
            if not asmdiff.same_instructions(kind) and not (args.any_kind or res.address in behaved):
                out.append({**row, "verdict": "not registers", "detail": f"the difference is {kind}: not judged"})
            else:
                jobs.append((res.address, obj, text, row))
                row["_src"], row["_symbol"], row["_code"], row["_proof"] = src, res.symbol, codes[res.symbol], proof
                row["_identity"] = code_identity(codes[res.symbol], by_symbol[res.symbol].relocs)
    if meter is not None:
        meter.at(None)
    proved_n = sum(1 for _, _, _, r in jobs if r["_proof"]) + sum(1 for o in out if o["verdict"] == PROVED)
    print(f"{len(files)} files, {proved_n} proved, {len(jobs)} "
          f"{'' if args.any_kind else 'registers or order '}functions to test"
          f"{' (the proved ones as a cross-check)' if not args.prove_only else ''}, "
          f"{len(out) - (proved_n if args.prove_only else 0)} left out (another kind of difference, or no build)",
          flush=True)
    progress = progress_path(args.json)
    starts = None
    if worker is not None:   # (its progress holds the verdicts resumed already, and an earlier worker's: not again)
        progress, starts = Path(worker.progress), Path(worker.starts)
        there = {(o.get("file"), o.get("address"), o.get("verdict")) for o in read_jsonl(progress)}
        for o in out:
            if (o.get("file"), o.get("address"), o.get("verdict")) not in there:
                append_verdict(progress, o)
    elif progress is not None:
        progress.parent.mkdir(parents=True, exist_ok=True)
        progress.write_text("", encoding="utf-8")
        for o in out:
            append_verdict(progress, o)
    if jobs:
        t = time.time()
        db = port_lift.pcode_db(words_of(ctx, [(a, obj) for a, obj, _, _ in jobs]),
                                ROOT / "build" / "port" / "pcode_cache.pickle")
        oracle = port_lift.Oracle(ctx.orig, ctx.af, db, port_lift.INPUTS)
        prepare(oracle)
        import pcode_emu
        for n, (a, obj, text, row) in enumerate(jobs, 1):
            append_verdict(starts, {**row, "proof": row["_proof"]})   # (a supervised worker: what a limit stops)
            if meter is not None:
                meter.at(a)
            began = time.time()
            pcode_emu.RELAXED.clear()
            UNFLIPPABLE_USED.pop(a, None)
            if row["_proof"]:   # (the cross-check, bounded: cross_check())
                v, d, crosscheck = cross_checked(row["kind"], row["_proof"],
                                                 lambda: judge(ctx, oracle, obj, a, text, args.budget),
                                                 args.cross_check_memory, args.budget * CROSS_CHECK_SLACK)
                if crosscheck.startswith(NOT_COMPLETED):
                    oracle.orig_runs.pop(a, None)   # (what the stopped runs held)
                    print(f"  {a:#x}: {d.split(';', 1)[0]}", flush=True)
            else:
                v, d, crosscheck = settled(row["kind"], row["_proof"],
                                           *judge(ctx, oracle, obj, a, text, args.budget))
            row["proof"], row["crosscheck"] = (row["_proof"], crosscheck) if v == PROVED else ("", "")
            relaxed = set(pcode_emu.RELAXED)   # (rules D and H: what the function's own comparisons needed)
            if v == "contradiction":
                print(f"CONTRADICTION  {a:#x}  {row['file']}: {d}", flush=True)
            if v == TESTED:
                d = "tested" + (f" (renaming not proved: {row['_unproved']})" if row.get("_unproved") else "") \
                    + (f" (symbolic proof refused: {row['_unproved_symbolic']})" if row.get("_unproved_symbolic")
                       else "") + (f"; {d}" if d else "")
            if v == BEHAVES:   # tier 3: correct on every input tried, not proven (see the docstring)
                before = len(EXTRA.get(a, ()))
                gate = survivor(ctx, oracle, row["_src"], a, row["_symbol"], row["_code"],
                                row["_src"].read_text(encoding="utf-8", errors="replace"), args.budget,
                                row["_identity"], obj)
                row["mutants"] = dataclasses.asdict(gate)
                weak = gate.refusal()
                if not weak and len(EXTRA.get(a, ())) > before:
                    # judged again on the inputs that told mutants apart: the function may differ there too
                    pcode_emu.RELAXED.clear()   # (not the mutants')
                    v2, d2 = judge(ctx, oracle, obj, a, text, args.budget)
                    relaxed |= pcode_emu.RELAXED
                    if v2 != "pass":
                        v, d = v2, f"on the inputs that told its mutants apart: {d2}"
                if v == "behaves" and weak:
                    v, d = "inconclusive", f"behaves, but {weak}; {gate.summary()}"
                elif v == "behaves":  # how close it is says which functional functions a later pass should take first
                    told, same = len(EXTRA.get(a, ())) - HELPER_FOUND.get(a, 0), len(EQUIVALENT.get(a, ()))
                    d = f"{gate.rejected} of {gate.tried} mutants rejected" \
                        + (" (a small body: every mutant that builds to other code rejected)"
                           if gate.rejected < MIN_REJECTED else "") + f"; similarity {row['similarity']}%; " \
                        f"{row['kind']}; {gate.summary()}; " \
                        + (f"{told} inputs found for its mutants; " if told else "") \
                        + (f"{same} mutants the compiler shows equivalent ({EQUIVALENT[a][0]}); " if same else "") + d
            row = {k: x for k, x in row.items() if not k.startswith("_")}
            used = UNFLIPPABLE_USED.pop(a, None)
            if used and v in (PROVED, TESTED, BEHAVES):
                # (a pass whose coverage rests on rows of data/unflippable_branches.csv says so, at the start of its
                # detail where short() keeps it, with the rows' key: tools/unflippable.py --check reports it when the
                # function's proved rows are no longer those; "unflippable" in --json)
                row["unflippable"] = used
                note = f"unflippable {used}"
                d = d.replace(": ", f": {note}; ", 1) if v == PROVED else f"{note}; {d}"
            if relaxed:
                # (a verdict that rests on rule D or H says so: in the detail, at its start where short() keeps it
                # for data/equivalence.csv, after the proof's name for a proved one, and as "relaxed" in --json)
                row["relaxed"] = sorted(relaxed)
                note = f"rules {'+'.join(sorted(relaxed))} relaxed"
                d = d.replace(": ", f": {note}; ", 1) if v == PROVED else f"{note}; {d}"
            if meter is not None:
                meter.at(None)
                row.update(meter.of(a))
            out.append({**row, "verdict": v, "detail": d})
            append_verdict(progress, out[-1])
            if worker is None:   # (its wall clock, as the supervisor prints a worker's: equiv_audit.py's --times)
                print(f"  {a:#x}: judged in {time.time() - began:.0f} s", flush=True)
            if all(b != a for b, _, _, _ in jobs[n:]):   # (an address listed twice keeps its state for the next)
                release(oracle, a)
            if n % 25 == 0:
                print(f"  {n} of {len(jobs)} ({time.time() - t:.0f} s)", flush=True)
    if meter is not None:
        meter.stop()
        cached = sum(1 for o in out if o.get("cached"))
        print(f"equiv_test: {cached} verdicts taken from --cache (same fingerprint), {len(jobs)} functions judged",
              flush=True)
    for o in out:   # (the rules each verdict was judged under: record() takes only today's; a resumed one keeps its own)
        o.setdefault("rules", RULES)
        if args.prove_only:
            o["prove_only"] = True
    if worker is not None:   # (the supervisor reports and records them: finish())
        Path(worker.out).write_text(json.dumps(out), encoding="utf-8")
        return 0
    return finish(out, args)


def finish(out: list[dict], args) -> int:
    """The run's end, given its verdicts: the summary, --json and --write; exit 1 on a failure or a contradiction."""
    counts = collections.Counter(o["verdict"] for o in out)
    limited = collections.Counter(o["limit"] for o in out if o.get("limit"))
    first = (PROVED, TESTED, BEHAVES)
    for o in sorted(out, key=lambda o: (o["verdict"] not in first, o["verdict"], o["file"])):
        print(f"{o['verdict']:13} {o['address']:>12}  {o['file']}  {short(o['detail'], 90)}")
    size = {k: sum(o.get("size", 0) for o in out if o["verdict"] == k) for k in first}
    by_proof = collections.Counter(o["detail"].split(":", 1)[0] for o in out if o["verdict"] == PROVED)
    print(f"equiv_test: {counts[PROVED]} proved ({size[PROVED]:,} bytes; walk {by_proof['walk']}, symbolic "
          f"{by_proof['symbolic']}), {counts[TESTED]} tested ({size[TESTED]:,} bytes), {counts[BEHAVES]} behaves "
          f"({size[BEHAVES]:,} bytes), {counts['fail']} fail, {counts['inconclusive']} cannot be judged"
          + (f" ({sum(limited.values())} stopped at a limit: "
             f"{', '.join(f'{n} {k}' for k, n in sorted(limited.items()))}; not recorded)" if limited else "")
          + f", {counts['not registers']} not registers-only"
          + (f", {counts['contradiction']} CONTRADICTIONS (a proof holds and the emulator test finds a difference: "
             "nothing recorded for them)" if counts["contradiction"] else "")
          + (f"; dry run: {counts['not proved']} not proved" if args.prove_only else ""))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(out, indent=1), encoding="utf-8")
    if args.write:
        record(out, drop=read_table() if args.rejudge else None)
    return 1 if counts["fail"] or counts["contradiction"] else 0


def release(oracle, a: int) -> None:
    """Drop what judging the function at `a` left behind, once its verdict is reached: the original's runs
    (oracle.orig_runs, LAST: emulator machines with their memory, the bulk of it), the long runs judge() took
    again (oracle.retry_runs), its dictionary, and the inputs and notes its mutants left (EXTRA, EQUIVALENT,
    ALIAS_STATS, OPERAND_INPUTS). Nothing else reads them for another function, so a verdict does not change; without this a run
    over a long list held every function's runs to the end (2026-12-03: 14 to 17 GB over a few hundred drafts)."""
    oracle.orig_runs.pop(a, None)
    oracle.retry_runs.clear()
    oracle.dicts.pop(a, None)
    for table in (LAST, EXTRA, EQUIVALENT, ALIAS_STATS, OPERAND_INPUTS, HELPER_FOUND):
        table.pop(a, None)


RECORDED = (PROVED, TESTED, BEHAVES, "fail", "inconclusive")   # the verdicts data/equivalence.csv holds


def record(out: list[dict], path: Path = TABLE, drop: dict[int, dict] | None = None) -> int:
    """--write (and --write-from): the verdicts of functions under src/ into data/equivalence.csv, under RULES.
    A contradiction is never recorded, and takes out the function's row: neither the proof nor the test may stand
    for it. `drop` (--rejudge: the table as it was): the rows of it that this run did not record again are taken
    out too (their function is no longer a non-matching function of src/, or its difference is no longer one the
    run judges), so that no row is left under older rules. The table is read and rewritten under table_lock()."""
    with table_lock(path):
        return _record(out, path, drop)


def _record(out: list[dict], path: Path, drop: dict[int, dict] | None) -> int:
    table = read_table(path)
    n = 0
    kept = set()
    for o in out:
        if o["address"] and o["verdict"] == "contradiction":
            table.pop(int(o["address"], 16), None)
    # (a function stopped at a limit, limit_verdict(): nothing is recorded for it, and the row it had stays as it
    # was, --rejudge's included: the limit is the machine's, not a verdict on the function)
    limited = {int(o["address"], 16) for o in out if o["address"] and o.get("limit")}
    refused = 0
    for o in out:
        if o["file"].startswith("src/") and o["address"] and o["verdict"] in RECORDED and not o.get("limit"):
            why = evidence_ok(o)
            if why is not None:   # (fails closed: nothing is written for it; see evidence_ok())
                print(f"not recorded: {o['address']} ({o['verdict']}): {why}")
                refused += 1
                continue
            kept.add(int(o["address"], 16))
    if drop is not None:
        gone = sorted(a for a in drop if a not in kept and a not in limited and a in table)
        for a in gone:
            print(f"row taken out: {a:#x} (was {table[a]['verdict']} under rules {table[a]['rules']})")
            del table[a]
    for o in out:
        if int(o["address"] or "0", 16) in kept:
            proved = o["verdict"] == PROVED
            table[int(o["address"], 16)] = {"address": o["address"], "digest": o["digest"], "verdict": o["verdict"],
                                             "rules": str(RULES), "detail": short(o["detail"]),
                                             "proof": o["proof"] if proved else "",
                                             "crosscheck": short(o["crosscheck"]) if proved else ""}
            n += 1
    write_table(table, path)
    print(f"{n} rows written to {path.relative_to(ROOT).as_posix() if path.is_relative_to(ROOT) else path} "
          f"({len(table)} in all)" + (f"; {refused} not recorded (see above)" if refused else ""))
    return 1 if refused else 0


TARGETS: set[int] | None = None   # --rejudge: the only addresses judged
UNJUDGED: set[int] = set()        # --minor --unjudged: the addresses with a row other than `stale`, not judged
SIGNATURES: dict[int, tuple] = {}  # address -> ir_signature() of our function (judge(): the result's shape)
PARAMS: dict[int, frozenset] = {}  # address -> our function's argument registers, every attribute skipped (strict())
RESULT_SIZES: dict[int, int] = {}  # address -> result_size() of our function: its x8 result object (rule H)


def ir_text(src: Path) -> str | None:
    """The optimised LLVM IR the project compiler makes of a source (under WORK), or None when it does not build."""
    import buildcfg
    rel = src.relative_to(ROOT) if src.is_relative_to(ROOT) else Path(src.name)
    out = WORK / "ir" / rel.with_suffix(".ll")
    out.parent.mkdir(parents=True, exist_ok=True)
    cmd = [x for x in buildcfg.cxx_command(src, out, ["-S", "-emit-llvm"]) if x != "-c"]
    r, _ = compile_run(cmd)
    if r is None or r.returncode != 0 or not out.is_file():
        return None
    return out.read_text(encoding="utf-8", errors="replace")


def arg_bound(f) -> frozenset:
    """The argument registers a proof takes of a function's facts: their upper bound (abi_facts.Facts.bound), since
    a register left out of a callee's arguments is a register the proof does not compare at the call (review of
    2026-12-09, R2-21: the estimate, `args`, guesses at an indirect call and a variadic import)."""
    return getattr(f, "bound", f.args)


def input_registers(f) -> tuple[list, list]:
    """The registers the emulator test sets to chosen values in a function's inputs: (those of its estimate, those
    of its bound beyond it), x8 aside, x0-x7 when it has no facts. The searches try the estimate's first, as before
    rules 13, and the bound's last, so a register the function may read is varied too without a budget spent on
    them first."""
    if f is None:
        return list(range(8)), []
    est = sorted(f.args - {8})
    return est, sorted(arg_bound(f) - f.args - {8})


def prove_renaming(ctx: Context, res, code: bytes, targets, sig) -> tuple[bool, str]:
    """tools/dread/renaming.py's proof for a `registers` pair: every relocation must name the original's target
    with nothing left unchecked (a jump table, a symbol that does not resolve), the result's shape must be known
    from the IR, and the argument registers of each callee are what tools/abi_facts.py reads from its code
    (every one for an indirect call, an import or a callee without facts)."""
    import asmdiff
    from dread import renaming
    rep = asmdiff.check_relocs(res, ctx.orig, targets)
    if rep.mismatches:
        return False, f"a relocation names another target ({asmdiff.format_mismatch(rep.mismatches[0])})"
    if rep.unchecked:
        return False, "relocations not checked: " + ", ".join(f"{k} {v}" for k, v in sorted(rep.unchecked.items()))
    if sig is None or sig[0] == UNKNOWN:
        return False, "the result's shape is not known from the IR"
    orig = ctx.orig.function(res.address)
    a = res.address
    f = ctx.af.facts(a)
    results, args = abi_registers(sig, arg_bound(f) if f is not None else None, result_used(ctx, a),
                                  ctx.af.result_main(a), ctx.af.result_shape(a))

    def call_args(off: int):
        w = int.from_bytes(orig[off:off + 4], "little")
        if (w & 0x7C000000) != 0x14000000:
            return None  # (blr, br: the target is not named)
        f = ctx.af.facts(asmdiff.branch_target(w, res.address + off))
        if f is None:
            return None
        return frozenset(("x", k) if k < 100 else ("v", k - 100) for k in arg_bound(f) if k < 9 or 100 <= k < 108)
    return renaming.prove(orig, code, set(res.relocs), results, args, call_args, base=res.address)


def linked_code(ctx: Context, res, code: bytes, targets, statics=None) -> tuple[bytes | None, str]:
    """Our function's code with each relocated field filled as the linker would fill it with our function at the
    original's address and every symbol at the original's (asmdiff.check_relocs reads fields at the same offset,
    which an order pair does not keep): a call or jump's target, an address's page and low bits, a GOT slot of
    the original's that holds the symbol, a string at an address the original function itself forms whose bytes
    are the string's. `statics`: {symbol: original address} for function-local statics data/ does not name
    (forced_statics). (None, why) when a relocation's target is not known so."""
    import asmdiff
    statics = statics or {}
    lookup = targets

    def targets(sym: str):  # noqa: F811 (the resolver, then the paired statics)
        hit = lookup(sym)
        return hit if hit is not None else statics.get(sym)
    orig = ctx.orig.function(res.address)
    words = bytearray(code)
    refs = original_refs(orig, res.address)
    slots: dict[int, tuple] = {}
    for at in refs:
        got = ctx.orig.got_slot(at)
        if got != (None, None):
            slots[at] = got
    calls: dict[str, set[int]] = collections.defaultdict(set)   # an import's name -> where the original calls it
    for off in range(0, len(orig) - 3, 4):
        w = int.from_bytes(orig[off:off + 4], "little")
        if (w & 0x7C000000) == 0x14000000:
            t = asmdiff.branch_target(w, res.address + off)
            name = ctx.orig.plt_import(t)
            if name is not None:
                calls[name].add(t)

    def one(found: set[int], what: str) -> int:
        if len(found) != 1:
            raise LookupError(f"{what}: {'no' if not found else 'more than one'} place in the original")
        return next(iter(found))
    for off, r in sorted(res.relocs.items()):
        pc = res.address + off
        w = int.from_bytes(words[off:off + 4], "little")
        try:
            if r.section:
                if r.data is None or r.type not in asmdiff.ADRP_TYPES | set(asmdiff.LO12_SCALE):
                    return None, f"a section-relative relocation ({r.symbol}) the proof does not place"
                value = one({x for x in refs if ctx.orig.data_at(x, len(r.data)) == r.data}, "a string or constant")
                if r.type in asmdiff.LO12_SCALE and r.type != 277:
                    # (a load or store through the low bits: it may reach no byte beyond those compared, one
                    # string or one entry of a constant section, review of 2026-12-01; an address formed with add
                    # is used within its object, the string or the entry, as a compiler uses one)
                    size = access_bytes(w, pc)
                    if size is None or size > len(r.data):
                        return None, f"an access of {size} bytes to a constant of {len(r.data)} ({r.symbol})"
            elif r.type in (asmdiff.GOT_PAGE, asmdiff.GOT_LO12):
                target = targets(r.symbol)
                value = one({s for s, (t, name) in slots.items()
                             if (target is not None and t == target + r.addend) or (name is not None and name == r.symbol)},
                            f"a GOT slot for {r.symbol}")
            else:
                target = targets(r.symbol)
                if target is None and r.type in (asmdiff.CALL26, asmdiff.JUMP26) and not r.addend:
                    value = one(calls.get(r.symbol, set()), f"an import {r.symbol}")
                elif target is None:
                    return None, f"a relocation's target ({r.symbol}) is not known"
                else:
                    value = target + r.addend
        except LookupError as e:
            return None, str(e)
        w = fill_field(w, r.type, value, pc)
        if w is None:
            return None, f"a relocation of type {r.type} the proof does not place, or not aligned ({r.symbol})"
        words[off:off + 4] = w.to_bytes(4, "little")
    return bytes(words), ""


def access_bytes(w: int, pc: int = 0) -> int | None:
    """How many bytes the load or store `w` reaches from its address (a pair both registers; 64 for a structure
    load or store), or None for a word that is no load or store."""
    import capstone
    from capstone import arm64_const as c
    from dread import symbolic
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    i = next(cs.disasm(w.to_bytes(4, "little"), pc), None)
    if i is None or not any(o.type == c.ARM64_OP_MEM for o in i.operands):
        return None
    names = [cs.reg_name(o.reg) for o in i.operands if o.type == c.ARM64_OP_REG]
    return symbolic._access_size(i.mnemonic, names)


def fill_field(w: int, rtype: int, value: int, pc: int) -> int | None:
    """The instruction word `w` at `pc` with the field a relocation of type `rtype` fills set to reach `value`
    (a branch's target, an address's page, its low bits), or None for a type not placed or a low-bits value not
    aligned to its access."""
    import asmdiff
    if rtype in (asmdiff.CALL26, asmdiff.JUMP26):
        delta = value - pc
        if delta % 4 or not -(1 << 27) <= delta < (1 << 27):
            return None
        return (w & 0xFC000000) | ((delta >> 2) & 0x3FFFFFF)
    if rtype in asmdiff.ADRP_TYPES or rtype == asmdiff.GOT_PAGE:
        delta = ((value & ~0xFFF) - (pc & ~0xFFF)) >> 12
        if not -(1 << 20) <= delta < (1 << 20):
            return None
        return (w & 0x9F00001F) | ((delta & 3) << 29) | (((delta >> 2) & 0x7FFFF) << 5)
    if rtype in asmdiff.LO12_SCALE or rtype == asmdiff.GOT_LO12:
        scale = 3 if rtype == asmdiff.GOT_LO12 else asmdiff.LO12_SCALE[rtype]
        if value & ((1 << scale) - 1):
            return None
        return (w & ~(0xFFF << 10) & 0xFFFFFFFF) | (((value & 0xFFF) >> scale) << 10)
    return None


def forced_statics(ctx: Context, obj: Path, addr: int, relocs: dict | None = None) -> dict[str, int]:
    """The function-local statics of the function at `addr` of `obj` paired with the original's (local_statics),
    only when the pairing is forced: at most one guard, one other static and one function through the GOT, each
    with a single counterpart of its class in the original. Two or more of a class are paired in the order the
    function first forms them, which an order pair need not keep: none is used then. A recorded one
    (recorded_statics) is not paired, so it always counts and is never one of the two."""
    statics = object_names(ctx, obj, addr)[3]
    recorded = recorded_statics(relocs or {})
    kinds = collections.Counter("guard" if is_guard(s) else "object" if is_static(s) else "function"
                                for s in statics if s not in recorded)
    return statics if all(n <= 1 for n in kinds.values()) else {s: t for s, t in statics.items() if s in recorded}


def prove_order(ctx: Context, res, code: bytes, targets, sig, obj: Path | None = None) -> tuple[bool, str]:
    """tools/dread/symbolic.py's proof for an `order` pair (or a `registers` pair the renaming walk refused): our
    code linked at the original's address (linked_code, with forced_statics), the argument and result registers
    as for the renaming walk (prove_renaming)."""
    from dread import symbolic
    if sig is None or sig[0] == UNKNOWN:
        return False, "the result's shape is not known from the IR"
    linked, why = linked_code(ctx, res, code, targets, forced_statics(ctx, obj, res.address, res.relocs) if obj else None)
    if linked is None:
        return False, why
    orig = ctx.orig.function(res.address)
    a = res.address
    f = ctx.af.facts(a)
    results, args = abi_registers(sig, arg_bound(f) if f is not None else None, result_used(ctx, a),
                                  ctx.af.result_main(a), ctx.af.result_shape(a))
    return symbolic.prove(orig, linked, a, results, args, lambda off: call_reads(ctx, orig, a, off))


def call_reads(ctx: Context, orig: bytes, address: int, off: int):
    """The argument registers the callee of the original's call (or tail call) at `off` reads, from its facts
    (tools/abi_facts.py), or None for every one (an indirect call, a callee without facts)."""
    import asmdiff
    w = int.from_bytes(orig[off:off + 4], "little")
    if (w & 0x7C000000) != 0x14000000:
        return None
    f = ctx.af.facts(asmdiff.branch_target(w, address + off))
    if f is None:
        return None
    return frozenset(("x", k) if k < 100 else ("v", k - 100) for k in arg_bound(f) if k < 9 or 100 <= k < 108)


if __name__ == "__main__":
    from dread import runlock
    try:
        sys.exit(main())
    except runlock.Busy as e:   # another writer kept data/equivalence.csv locked (table_lock)
        print(e, flush=True)
        sys.exit(runlock.EXIT_BUSY)
