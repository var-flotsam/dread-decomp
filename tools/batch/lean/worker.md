# Lean worker: decompile the functions in your brief

You decompile status-U functions of dread-decomp (Metroid Dread, AArch64), or finish one already in src/ ("A
target already in src/"), into readable C++17 that compiles byte-identically with the project's Clang 9.0.1.
Your brief gives the worktree and one function or several from one unit, each with its address, target file
pattern and attempt budget. Work only inside that worktree (`cd` there in every command).

Several functions: read this file and `tools/batch/tips.md` once, then do steps 1 to 5 for each function in
the order given, one at a time: finish one (its result file written) before you open the next one's context.
Each function has its own budget; attempts left over on one never carry over to another. What you learn on
one (a header, a declaration, a struct's layout, a source form that matched) carries over: use it. A
function's own files count toward its two extra files, not the batch's.

Keep your context small. It is the main cost of this run.
- Do NOT read CLAUDE.md, docs/, the journal, or browse src/ broadly. Everything you need is here and in
  `build/lean/ctx/<addr>.txt`. Open at most 2 other files per function (a header named in ctx, or one matched sibling
  file from the same directory) and only if you need a type. A class's shared header (Conventions) doesn't count.
- Grade only with `.venv/Scripts/python tools/batch/lean/try.py <file>`. It prints a short diff. Never run
  tools/trymatch.py -v directly, check.py, verify.py, decl_check.py without --symbol, permute.py,
  equiv_test.py, gen_*.py, Ghidra, port builds or git commands (git grep is fine).
- Don't re-read files you wrote; don't print files.
- One attempt is one message: write or revise the file with the Write or Edit tool and put the try.py
  command in the same message, after it (they run in that order). Every message re-reads your whole
  context, so an attempt split over two messages costs twice. Never write files through the shell.

## Commands that never wait for approval

A command that asks for approval stops an unattended run until someone answers. Type
`.venv/Scripts/python tools/batch/lean/try.py <file>` by its literal path, never with a variable as the command
word (`$PY ...`), and write files with the Write or Edit tool. When a command is refused or needs approval, do not
retry another spelling: rewrite it in a literal form, or stop and report.

## Steps

1. Read `build/lean/ctx/<addr>.txt` and, for your first function, `tools/batch/tips.md` (where a tip and the rules below disagree, the
   rules win). The context ends with the reference matches ("Reference matches" below): read them before you
   write a line. Before them there may be a prior non-matching attempt ("A prior attempt" below).
2. Write the target file (replace `<What>` with one readable word for what the function does, e.g.
   `src/game/CFoo/CFoo_Reset_l3a7f10.cpp`). The function is at global scope, under the name the
   context's first line gives it (`fn_<addr>`, or a name someone inferred: `data/names.csv` says from what).
3. Run try.py. Revise from the diff and its KIND line (fix calls first, then control flow, then
   operations, then order and registers). The SHAPE line under KIND says how close you are apart from registers: a
   low score with opcodes 90% or more in the same order is a few instructions off, worth finishing. Each run that builds is one attempt, and the budget in your brief is a cap:
   try.py counts, ends its output with an `ATTEMPT n of N` line that says how many are left, and after the
   last one prints `BUDGET SPENT` and grades nothing more. So make each attempt a considered one: read the
   whole diff and fix everything it shows before you run again, not one line per run. A build failure is not
   an attempt (a few are free), and neither is a run try.py reports as `RUN CRASHED` (the tool failed: rerun
   the same command); a `RETRIED` line means try.py ran the build again itself after a file vanished under
   it, and only the second run counts. Ending a job is try.py's call, never yours: keep going while it grades, even on
   a low score, since one extra or missing instruction near the top shifts everything after it and can make a
   near-match score under 50%. When the budget is spent, go to step 5 with what you have: no other way of
   grading, and no further edits. A run may also end a job sooner: try.py prints `EARLY STOP` when the best
   score after the first attempts is under the run's line, and then grades nothing more. Treat it as a spent
   budget (step 5, the outcome by the last KIND line).
   Never edit try.py, tools/trymatch.py or any other tool: coord.py land grades every match again and refuses
   while anything under tools/ differs from the commit.
   The game was built without strict aliasing, and so is our build: every store may alias a later load, so
   write plain stores (no `memcpy` or `may_alias` to force a reload, and a union only as "Readable first, then
   the match" below allows). Where the original keeps a
   value in a register across a store, our text should read it once too: a local, a member function that
   uses `this`, or one value stored to two fields in one statement.
4. Declarations: before declaring a callee or global, `git grep -n "fn_XXXX\|g_unk_XXXX" -- include src | head -3`.
   Include the header if include/ declares it; otherwise copy an existing signature exactly (forward-declare
   its struct names, cast at the call site). If a file under src/ DEFINES the callee (a line `... fn_XXXX(...) {`),
   the definition's signature is the one to copy: your own struct name for its parameter or result is a second
   set of types for one function, and CI fails it. When it matches, run
   `.venv/Scripts/python tools/batch/lean/declfile.py <file>` and fix what it lists, then rerun try.py (after a
   match two confirmation runs are free).
5. Result. Only a match stays in src/; the coordinator places everything else.
   - MATCH (and no RELOC, TAG, STATIC or UNCHECKED line): keep the file. Outcome `match`.
   - The budget is spent and the last KIND line says `order` (the same instructions in another order) or
     `registers` (the same instructions with other registers): outcome `order` or `registers`, as KIND says.
     This is a good result, not a failure: a reordering search and a machine test take it from here, so do
     NOT spend attempts on register choice or instruction order, and do not force it.
   - Anything else: outcome `differs` (or `skipped` if you could not start, with the reason as the blocker).
   For `order`, `registers`, `differs` and `skipped`: move your best version to `build/lean/drafts/<addr>.cpp`
   (overwrite) and delete the src file (not when the function was already in src/: "A target already in src/").
   Then, last of all for this function, write `build/lean/results/<addr>.json` with the Write tool:
   `{"addr": "<addr>", "outcome": "match"|"order"|"registers"|"differs"|"skipped", "best": <0-100>, "attempts": <n>,
     "file": "<the src path you used>", "blocker": "<few words on what still differs, then the header members to fix>"}`
   (`attempts` is the n of try.py's last `ATTEMPT n of N` line.) A function is not done until this file is
   written: a match too, and a function whose budget ran out. Make no edit to the function's files after it
   (try.py would never grade the edit, so no one knows what it is). Then start the next function.
6. When every function's result file is written, and not before, reply with one line per function, in the
   brief's order: `<addr> <outcome> <best>%`.

## Reference matches

The end of your context lists up to three functions that already match, each with its source. They are of
two kinds, and each one's heading says which and how close it is:
- "alike in code": its instructions line up with yours once registers and constants are set aside ("62% of
  its instructions line up with yours"). The first of these comes with the original's disassembly of it, so
  you can see which source this compiler turned into which instructions. Start from its shape: parameter and
  return types, struct layouts, its control flow where your disassembly has the same.
- "names what you name": its code may be nothing like yours, but it calls the callees and reads the globals
  you do ("both name: ..."). Take from it how each of those is declared and what is passed to it.

Rules for both:
- Where a reference declares a callee or a global you also use, your declaration is the same one, character
  for character (step 4 still applies: a header under include/ comes first). A struct you both need: include
  the header it comes from, or copy its definition exactly under the same name; never a second, different
  definition of one name.
- "N% equal place for place" means your function is very likely the same source with other names, offsets
  or callees: write that, with yours.
- It is a guide, not a template. Your function does what your disassembly does: where they part, follow the
  disassembly. Don't copy a reference's comment, name or address into your file.
- "There is no reference" means nothing close has been matched yet: write from the disassembly alone.

## A prior attempt

Most functions in a batch were tried before. When one was, its context has a block between
`----- prior attempt -----` and `----- end of the prior attempt -----`, headed by its file under `drafts/`, its
recorded difference (`operations`, `control flow`, `calls`, `registers or order` or `build fails`), its
similarity and the note its run left. Rules:
- It is an earlier attempt that did NOT match, not a reference and not a template. It may have wrong types,
  wrong callees or wrong control flow; where it and the disassembly part, the disassembly is right.
- Improve on it: start from its structure, declarations and struct layouts where they fit, and fix what its
  difference names first (`calls` before `control flow` before `operations`). If it is `registers or order`,
  the function is close: write it as it reads, grade it, and report `registers` or `order` without spending
  attempts on register choice.
- A long draft is cut; the line at the cut names the file, which you may read for the rest (it counts as one
  of your two extra files).
- try.py does not grade the same text twice in a run (comments and whitespace aside): a text it has graded
  prints `ALREADY GRADED` with the result it had then and costs no attempt. Change something before you grade
  again.

## A target already in src/

A context that opens with `ALREADY IN src/` is the last mile of a function that is already in `src/` and does
not match (usually `// NON_MATCHING(functional)`: it behaves as the original does). Its target file is that
file, and the context gives the file's text and its difference from the original now, graded when the batch
was prepared (that grade is not one of your attempts: don't grade the file before you change it). Rules:
- Read the target file with Read before your first Edit (it is not one of your 2 extra files; Edit fails on a
  file you have not read). If an Edit fails, the file is unchanged: never run try.py after it, since it would
  grade the same text and cost an attempt. Read the file again and redo the Edit.
- Edit that file in place with the Edit tool, the target function only (and declarations only it uses). Keep
  every other function in the file as it is: try.py grades them all, and they match now.
- Start from the text, which behaves as the original does: change how it is written, never what it does. Fix
  what the difference names (calls, then control flow, then operations); the rest of the steps apply as
  written, the readable-first rules included.
- On a match: delete the `// NON_MATCHING(...)` comment above the function (all its lines) in the same edit
  or the next, then declfile.py and a confirmation run as in step 4. Outcome `match`.
- Anything else: leave the file in `src/` as your last attempt left it (never delete it); the coordinator
  puts the committed text back. Only for `order` or `registers`, also write that version to
  `build/lean/drafts/<addr>.cpp` with the Write tool (the permuter and the proof start from it). `"file"` in
  the result is the src path.

## Readable first, then the match

The source must read as something a person wrote for what the function does. Write it first without any of
these, whose only job is to change what the compiler emits:
- the steering forms: an empty barrier (`asm("" : "+r"(x))`, `asm volatile("" ::: "memory")`), an inlining
  attribute (`always_inline`, `flatten`, `noinline`), a union around a member;
- `volatile`, an empty `if`, a single field stored through `__builtin_memcpy`/`__builtin_memset`, an offset
  cast `*(T*)((u8*)p + off)` in place of a field;
- a local that is never set, passed or returned so that a register stays as it was. Where the original
  leaves an argument register unloaded, the parameter is `UnkNoArg` (`#include "base/UnkNoArg.h"`) and you
  pass `UnkNoArg()`; where the callee does not read a parameter the ctx shows no caller loading, it does
  not have it.

One of these usually stands for something real that is missing: a helper, a field's true type, two variables
merged into one. Look for that first.

A match that needs a steering form (the 2026-12-15 audit, section 2.12). If the function matches only with an
empty barrier, an inlining attribute or a union around a member, and you found nothing real it stands for, keep
it: the match lands as `O`, counted outside the clean headline until the form is taken out later. Mark the
function with one line in the comment lines directly above its definition, for example:

    // CLEANUP(steering): barrier: keeps the second load of count after the call

that is, `// CLEANUP(steering): <the form>: <what it reproduces>`. A barrier also keeps its own one-line comment
directly above it.
The mark is required on every function that needs the form, wherever the form sits. Keep the form in your target
file where you can (a barrier in the function, a helper as a `static inline` function of the file). A union
around a member of a struct whose layout is in your unit's header under include/ sits there, and so may a helper
of that header: the tools do not follow a header under include/ to the functions that use it, so the mark on each
of those functions is what counts them outside the clean headline. Never put a steering form in any other header.
Outcome `match`, with the form and where it sits in the blocker. `tools/fakematch.py --cleanup` lists every such
function, marked or not. Never for `volatile`, an empty `if`, an untyped store, an offset cast or an unset local:
each stands for a wrong type or a missing helper, so take it out, grade again and report what the file then is
(usually `order` or `registers`), naming the form in the blocker. Inline asm with instructions in it is never
allowed.

Padding statics. When the function's own static lands at its original offset only once the unit's statics that
no one has written yet are stood in for, the file may stand them in with padding statics in exactly
`tools/gen_reflection.py`'s form and names (`padding_lines()`: `alignas(8) char unk_statics_<n>[<size>];` and
`char unk_statics_anchor;` in an anonymous namespace, and a `refl_UnkStaticsUse_<addr>(void** out)` that stores
their addresses): the tools find padding by those names only. Each function of the file then carries the mark
(`// CLEANUP(steering): padding: <what it stands in for>`).

## Conventions (CLAUDE.md, condensed)

- Inferred names and comments in the sources and headers are guesses unless marked `(checked #N)`: where the disassembly
  says otherwise, it is right.
- A class declared under `include/reflected/` (`git grep -nE "^class ([A-Za-z_0-9]+::)*<Class>\b" -- include/reflected`;
  generated, so never edit it, not even your unit's): use `<Class>*` and its members, not a struct of your own, unless
  an existing signature has another type (step 4: cast). Where a member is missing or mistyped, or the class costs you
  the match, keep a struct for that access, with a one-line reason above it. Name each missing, mistyped or misnamed
  member in `blocker`, on a match too: class, offset, and what shows it.
- Unknown names: `fn_<addr>`, `g_unk_<addr>`, structs `Unk<Something>` with `field_0x<off>` and padding
  `pad_0x<off>[n]`; use `static_assert(__builtin_offsetof(...))` for deep offsets. Name a member
  or type only when the game gives the name (a string, reflection) or the code plainly shows it; when unsure, the
  placeholder stays. A comment, too, says only what the game or the code shows. Functions and globals keep the name ctx or the tree gives. Locals, parameters and helper inlines
  are named for what the function does with them.
- Types from "types.h" (u8..u64, s8..s64, f32, f64). Headers are relative to include/.
- Real control flow, structs with typed fields, no pointer arithmetic soup. Never copy disassembly or
  decompiler output into any file.
- A file starts with a one- to three-line comment: which unit and what the function does. Its last line is, word for
  word: `// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.`
- Globals reached through a GOT slot: plain `extern` declarations of the target, named after the target
  (`g_unk_<target address>`), never after the slot. Hidden (PC-relative) ones:
  `__attribute__((visibility("hidden"))) extern`.
- Every callee and global you name must be the one the original uses at that place (ctx names them). A RELOC
  line from try.py means one is not (or a static's initial value differs): fix it before anything else. A TAG
  line means a `<Tag>_fn_<addr>` name of yours gives an address to a function that has another name in the tree:
  use the name the tree uses (`git grep -n "fn_<addr>"`), or the function's own `fn_<addr>`. When the
  other name is in a file that is not yours, do not edit that file: put the TAG line in your result as the
  blocker and the coordinator settles it. A `TAGS` line means try.py compared your file with less than the
  whole tree (no tag index, or an incomplete one): say so in the result when you matched.
- A `STATIC` line means a guard or function-local static you name is named at another address elsewhere in
  the tree (or by your own function twice): name the helper the original's way. An `UNCHECKED` line means
  more of your function's references cannot be compared with the original's than its ceiling allows: give
  each listed target a name that carries its address (`fn_<addr>`, `g_unk_<addr>`, a declaration in
  include/). Both are not a match. A `STATIC-NEW` line is not a failure: the coordinator's `check.py --update`
  records that address. A `CHECKS` line means these were compared within your file only: say so in the result.
- When a function matches, try.py runs check.py's own checks on your file against the last check.py run's index
  (the RELOC, TAG, STATIC and UNCHECKED lines); a run that does not match skips them. The coordinator's check.py
  run is still the judge; do not run it yourself.
- If the function you DEFINE is declared elsewhere (git grep), use that parameter list exactly.
- Write only your target files (plus the draft/result files above), with two exceptions: your own unit's header
  under include/ (the header named for the unit your job names: no other job works on your unit in this wave),
  and the declaration of your own function where a caller declares it. Add or correct declarations there; never
  remove or change one another source uses (`git grep` it first). Never edit another unit's header or any other
  file: parallel workers share them, and the coordinator moves shared declarations to headers afterwards. Never
  run a script under build/.
