#pragma once

// base::IBuffer: a block of bytes behind a virtual interface. The name and the method names are inferred: no
// RTTI, reflection entry or string names the interface, its slots or the classes that implement it.
//
// Three classes implement it, with the same nine slots:
// - base::HeapBuffer (base/HeapBuffer.h, vtable via GOT 0x7101cbc2b8) holds one block from an allocator. The
//   file device base::file::nx::CDeviceNX reads a whole file into a new one (fn_710002ed98).
// - The file cache device's handle (vtable 0x7101a1af58, constructed by fn_71000872f4 over the forwarding base
//   at GOT 0x7101cbc318, base/UnkHandle.h) forwards each slot to the buffer the cache holds, and marks the
//   cache entry written when its contents are asked for to write (fn_7100087340). The cache device's open
//   (fn_7100086fa0) hands one out.
// - CPackManagerDevice's view into a pack (vtable 0x7101a1b090, constructed by fn_7100089284), which that
//   device's read (fn_7100088ff4) hands out.
//
// The file registry's load (its slot 0x28, fn_7100087ecc, on g_unk_7101d4b5a0) gives the device's buffer to
// the caller, who owns it and deletes it through slot 1. base::animation::CAnimationResource and
// base::curves::CCurveResource keep the one their file was loaded into.
//
// HeapBuffer and the handle are still declared on their own (base/HeapBuffer.h, base/UnkHandle.h), and the pack
// view not at all, not as classes derived from this one.
//
// CAnimationResource and CCurveResource keep their buffer in a std::unique_ptr: each deletes the old one when
// it takes a new one, and empties itself before deleting (CAnimationResource's fn_7100004db0, fn_7100004ed0
// and destructor fn_7100004fcc). base::res::CRes keeps a raw owning pointer (`buffer`): its load hands the
// member's address to the registry's load, and its unload (fn_71000e9670) deletes it through slot 1 and
// clears it; msapi::res::CRenderRes's load (fn_71001b27ac) does the same once it has built its data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <memory>

#include "types.h"

namespace base {

struct IBuffer {
    virtual ~IBuffer();
    // Whether a block is held (HeapBuffer: fn_7100081278).
    virtual bool IsAllocated() const = 0;
    // Frees the block and empties the buffer (HeapBuffer: fn_71000811e0).
    virtual void Free() = 0;
    // Documented unknown: slot 4 returns a value of more than 16 bytes in memory (through x8). HeapBuffer's
    // (fn_7100081288) stores 3 in its first word and nothing else; the handle's (fn_7100084364) forwards
    // to the held buffer. A whole-binary search found no caller (data/documented_unknowns.csv). Declared
    // here without that return value, which no caller reads.
    virtual void vf_0x20() = 0;
    // The contents (HeapBuffer: fn_7100081294).
    virtual void* Contents() const = 0;
    // Their size in bytes (HeapBuffer: fn_710008129c).
    virtual u64 Size() const = 0;
    // The contents, to write (HeapBuffer: fn_71000812a4; the devices read a file into them).
    virtual void* MutableContents() = 0;
    // Reallocates the block at `size` bytes, keeping what fits (HeapBuffer: fn_7100081214).
    virtual void Resize(u64 size) = 0;
};

}  // namespace base
