// CCharClassShootActivatorComponent unit: the reflected destructor slot (+0x40) of the array of 0x48-byte entries,
// identical to the CBeamBoxComponent unit's fn_71008ab0b8
// (src/game/CCharClassShootActivatorComponent/UnkEntryVector_Clear_A4_b73.cpp, whose layouts are copied here):
// destroys every entry, then frees the buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"


struct UnkClearEntry_A4_b75 {
    void* vtable;
    ErasedValueVector list;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    base::global::CStrId id;   // 0x40

    inline void Destroy() {
        id.Reset();
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        if (base::RefCounted* p = owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
        vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
        reinterpret_cast<OwnedErasedValueVector*>(&list)->~OwnedErasedValueVector();
    }
};
static_assert(sizeof(UnkClearEntry_A4_b75) == 0x48, "layout");

struct UnkClearVector_A4_b75 {
    UnkClearEntry_A4_b75* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    __attribute__((always_inline)) void Clear() {
        for (u64 i = 0; i < count; ++i)
            data[i].Destroy();
        count = 0;
    }

    __attribute__((always_inline)) void Destroy() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }
};

void fn_71008904b0(UnkClearVector_A4_b75* self) {
    self->Destroy();
}
