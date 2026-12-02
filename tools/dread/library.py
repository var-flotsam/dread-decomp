"""Which rows of the function list are library code (status L, excluded from every progress figure).

tools/gen_functions_csv.py writes the status from these rules and tools/fnlist_check.py checks the committed rows
against them; both import them from here, which needs nothing outside the standard library, so the hosted check can.
"""

from __future__ import annotations

# Code we don't decompile as game code: vendored upstream (Lua, dlmalloc), Nintendo
# middleware/SDK (nn::atk, nn::), and the C/C++ runtime. Marked L, like BotW's
# "library function" status, and excluded from progress.
LIBRARY_SUBSYSTEMS = {"middleware/nn-atk", "sdk", "runtime", "lua", "dlmalloc", "import", "linker"}
# Entries that are not code anyone wrote, so there is nothing to decompile (status L):
#   import  Ghidra's placeholders for imported functions (`<EXTERNAL>::...`), at addresses past the
#           end of the module; the import itself is declared in a header and, in the port, provided
#           by port/runtime or trapped by tools/port_link.py.
#   linker  PLT stubs (adrp x16; ldr x17; add x16; br x17), which the linker generates for every
#           imported function, and padding between functions (nop, or the 0xe7ffdefe filler).
PADDING_WORDS = {0xD503201F, 0xE7FFDEFE, 0x00000000}

# Subsystems where a neighbour's inferred subsystem ("lua?") does not make a function library code:
# the game added its own functions to Lua's auxiliary library (luaL_testudata, ...), between ones
# tools/sigmatch.py matches to lib/lua, and nothing in lib/lua provides them. Only a matched name is
# library there. Likewise "runtime": the C++ library's templates are instantiated in the game's own
# units (GUI::CSlotInfoComposition's unit holds four std::basic_stringstream thunks), and an inferred
# "runtime?" made the class's constructor, virtual getter and helpers library code that nothing
# generated or lifted (the port trapped on them after a press on the title, 2026-11-08).
INFERRED_NOT_LIBRARY = {"lua", "runtime"}


def is_library(subsystem: str, name_source: str) -> bool:
    """Whether a function of `subsystem` ("x?" when inferred from its neighbours) is library code (L).
    In an INFERRED_NOT_LIBRARY subsystem an inferred one is library only when its name says so (a
    symbol or a match against vendored code: the std::basic_stringstream thunks in a GUI unit)."""
    base_sub = subsystem.rstrip("?")
    if base_sub not in LIBRARY_SUBSYSTEMS:
        return False
    if subsystem.endswith("?") and base_sub in INFERRED_NOT_LIBRARY:
        return name_source in ("symbol", "library")
    return True


def is_plt_stub(w: list[int]) -> bool:
    """Four words that are a PLT stub: adrp x16, <page>; ldr x17, [x16, #<off>]; add x16, x16, #<off>; br x17."""
    return (len(w) == 4 and w[0] & 0x9F00001F == 0x90000010 and w[1] & 0xFFC003FF == 0xF9400211
            and w[2] & 0xFFC003FF == 0x91000210 and w[3] == 0xD61F0220)
