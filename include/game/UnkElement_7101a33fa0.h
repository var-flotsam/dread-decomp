#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

// The 0x48-byte element of an array: vtable g_unk_7101a33fa0, an ErasedValueVector, a word, a counted
// reference and a string id.
struct UnkElement_7101a33fa0 {
    void* vtable;
    ErasedValueVector field_0x8;
    u32 field_0x30;
    base::CountedRef field_0x38;
    base::global::CStrId id;  // 0x40

    inline void Destroy() {
        id.Reset();
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        if (base::RefCounted* p = field_0x38.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
        vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
        reinterpret_cast<OwnedErasedValueVector*>(&field_0x8)->~OwnedErasedValueVector();
    }
};
static_assert(sizeof(UnkElement_7101a33fa0) == 0x48, "layout");
