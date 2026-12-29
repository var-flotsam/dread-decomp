"""Project build configuration shared by every tool that compiles code.

Code generation flags are the ones identified in docs/compiler.md. System headers:
  - libc++ 9.0.1 headers (tools/fetch_sources.py; matches the project compiler)
  - musl (lib/musl, open-ead/botw-lib-musl) for the C library headers
  - NintendoSDK declarations from lib/nnsdk (open-ead/nnsdk, community-written)
The target stays aarch64-none-elf (the triple all matching results were obtained with);
libc++ is told about musl and pthreads explicitly instead.
"""

from __future__ import annotations

from pathlib import Path

import fetch_sources
import fetch_toolchains
from dread.paths import worktree_scratch  # noqa: F401  (the generators' trial-compile folder, per checkout)

ROOT = Path(__file__).resolve().parent.parent
COMPILER = "9.0.1"

# -fno-strict-aliasing: the game was built without type-based alias analysis (docs/compiler.md).
# -large-interval-freq-threshold: turns off a limit of Clang 9.0.1's register coalescer. Inferred: only 0x71000407f0
# shows that the game was built without the limit, and no other function changes (docs/compiler.md).
CODEGEN = ["--target=aarch64-none-elf", "-mcpu=cortex-a57", "-O3", "-fPIC",
           "-fasynchronous-unwind-tables", "-mno-implicit-float", "-ffunction-sections",
           "-fno-strict-aliasing", "-mllvm", "-large-interval-freq-threshold=100000"]
CXX = ["-std=c++1z", "-fno-rtti", "-fno-exceptions"]


def libcxx_include() -> Path:
    return fetch_sources.source_dir("libcxx-9.0.1.src") / "include"


def system_includes() -> list[str]:
    return ["-nostdinc++", "-isystem", str(libcxx_include()), "-isystem", str(ROOT / "lib" / "musl" / "include"),
            "-D_LIBCPP_HAS_MUSL_LIBC", "-D_LIBCPP_HAS_THREAD_API_PTHREAD"]


def project_includes() -> list[str]:
    return ["-I", str(ROOT / "include"), "-I", str(ROOT / "lib" / "nnsdk" / "include"), "-DSWITCH", "-DNNSDK"]


# The game's Lua objects have no type-based alias analysis either (every field store may alias a reload);
# found by tools/sigmatch.py: lcode, llex and lparser match completely only with this flag. CODEGEN has it
# too; the libraries keep their own list.
LUA_FLAGS = ["-fno-strict-aliasing"]


# A few sources match only with type-based alias analysis: their code keeps a value in a register across a
# store of another type. Such a source says so in its first lines with `// build-flags: strict-aliasing`;
# data/unit_flags.csv lists the units and the evidence for each. `debug-info` marks a source that matches only when
# built with debug information, whose records keep a few passes from moving or pairing instructions (owner,
# 2026-12-29: only where needed). Inferred: that the whole game was built so is not proven.
SOURCE_FLAGS = {"strict-aliasing": ["-fstrict-aliasing"], "debug-info": ["-g"]}
SOURCE_FLAGS_LINES = 40


def source_flags(src: Path) -> list[str]:
    """The flags a source's `// build-flags:` line asks for (unknown names are an error)."""
    try:
        with open(src, encoding="utf-8", errors="replace") as f:
            head = [next(f, "") for _ in range(SOURCE_FLAGS_LINES)]
    except OSError:
        return []
    out: list[str] = []
    for line in head:
        line = line.strip()
        if line.startswith("// build-flags:"):
            for name in line.split(":", 1)[1].split():
                if name not in SOURCE_FLAGS:
                    raise ValueError(f"{src}: unknown build flag {name!r} (known: {', '.join(SOURCE_FLAGS)})")
                out += SOURCE_FLAGS[name]
    return out


def cxx_command(src: Path, obj: Path, extra: list[str] | None = None) -> list[str]:
    """Compile a C++ source (or a C source as C++, as the game builds Lua), with its `// build-flags:`."""
    lang = ["-x", "c++"] if src.suffix == ".c" else []
    return [str(fetch_toolchains.clang_path(COMPILER)), *CODEGEN, *CXX, *system_includes(),
            *project_includes(), *source_flags(src), *(extra or []), *lang, "-c", str(src), "-o", str(obj)]
