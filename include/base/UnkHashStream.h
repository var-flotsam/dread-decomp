#pragma once

// base::global::CRntFile (base/global/CRntFile.h) under an older name. The state checksums write their values
// into one and take the CRC-32 of its contents, fn_710007b750(data, size, -1); many users only load or write
// a file with it. The constructor, writer, size getter and destructor are fn_710007be8c, fn_710007c3f0,
// fn_710007c1a4 and fn_710007c0e4. Built with the allocation flags 0x3d, it is the property bag's stream
// (game/PropertyBag.h). Names are placeholders; nothing in the type hashes.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CRntFile.h"
#include "types.h"

// The stream is the in-memory file (its writer fn_710007c3f0 and the allocation fn_710007bf9c are
// declared in base/global/CRntFile.h).
using UnkHashStream_0x38 = base::global::CRntFile;

void fn_710007be8c(UnkHashStream_0x38* s, u32 alloc_flags, void* allocator);  // constructor
u64 fn_710007c1a4(UnkHashStream_0x38* s);  // the file's size in bytes (`size`)
void fn_710007c0e4(UnkHashStream_0x38* s);  // destructor
// `crc` updated by the CRC-32 of `length` bytes at `data` (no final xor)
u32 fn_710007b750(void* data, u64 length, s32 crc);

struct UnkScopedRntFile : UnkHashStream_0x38 {
    UnkScopedRntFile(s32 alloc_flags, void* allocator) { fn_710007be8c(this, alloc_flags, allocator); }
    ~UnkScopedRntFile() { fn_710007c0e4(this); }

    void Begin(s32 size) { CRntFile_Allocate(this, size); }  // the block's initial size
    void PutBytes(const void* data, u32 size) { CRntFile_Write(this, data, size); }

    // Writes a copy of the value, so each call owns its own temporary.
    template <class T>
    void Put(T v) {
        CRntFile_Write(this, &v, sizeof(T));
    }

    s32 Finish() { return fn_710007b750(data, fn_710007c1a4(this), -1); }
};
void fn_710007c144(UnkHashStream_0x38* s);
