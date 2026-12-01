"""C runtime symbols the compiler refers to by their standard names, and where main has them (2.1.0).

Clang emits a call to `__cxa_atexit(dtor, object, &__dso_handle)` for every static object with a destructor, so
these two names appear in most static initialisers without the source ever spelling them. main defines both
itself and exports neither (neither is in its dynamic symbol table), so no import name can stand for them, and
tools/check.py counted every such reference as unchecked (12,671 on 2026-12-01). With the addresses below each is
compared with the original's target like any other callee or global: a reference whose original target differs
is a RELOC mismatch.

How the addresses were established from the binary itself, not from our sources:
  __dso_handle  0x7101a19000: the first word of main's .data segment, holding an R_AARCH64_RELATIVE relocation
                that points to itself, which is crtbegin's `void* __dso_handle = &__dso_handle`.
  __cxa_atexit  0x7100000250: a 136-byte function in main's startup code that returns -1 when its third
                argument (the DSO handle) is null and otherwise reserves the next 24-byte entry of a table with
                an atomic increment and stores its three arguments there: the registration __cxa_atexit makes.
                Every static initialiser of the tree calls it with __dso_handle as the third argument.
                (Hand-written code that names it spells it fn_7100000250, include/base/UnkAtExit.h.)

The addresses are those of main in update 2.1.0, the version this project targets. Standard library only.
"""

from __future__ import annotations

ADDRESSES = {
    "__cxa_atexit": 0x7100000250,
    "__dso_handle": 0x7101a19000,
}


def address(name: str) -> int | None:
    """The original address of a runtime symbol (a demangled name, parameters left out), or None."""
    return ADDRESSES.get(name)
