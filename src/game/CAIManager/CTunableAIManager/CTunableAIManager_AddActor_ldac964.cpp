// CTunableAIManager unit: appends `actor`'s weak handle to a fixed array of up to seven counted references
// (count +0x8, slots from +0xc), gives the actor the parameter of its slot from a table, renumbers the actors
// by slot and clears the flag at +0x44 when none is listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// One row per slot.
struct UnkSlotParams_ldac964 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};
__attribute__((visibility("hidden"))) extern const UnkSlotParams_ldac964 g_unk_710164bc3c[];

struct UnkSlotActor_ldac964 : UnkWeakTarget {
    u8 pad_0x8[0x14c40 - 0x8];
    u32 field_0x14c40;
    u8 pad_0x14c44[0x10];
    u32 slot;  // 0x14c54
};

// Holds a reference for as long as it lives.
struct UnkRefHold_ldac964 {
    WeakHandle* ptr;

    explicit UnkRefHold_ldac964(WeakHandle* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkRefHold_ldac964() {
        if (ptr && --ptr->ref_count == 0)
            ptr->vf_0x10();
    }

    UnkSlotActor_ldac964* Get() const { return ptr ? static_cast<UnkSlotActor_ldac964*>(ptr->target) : nullptr; }
};

struct UnkSlotList_ldac964 {
    void** vtable;
    u32 count;                            // 0x8
    u8 storage[7 * sizeof(WeakHandle*)];  // 0xc
    bool field_0x44;

    WeakHandle** begin() { return reinterpret_cast<WeakHandle**>(storage); }
    WeakHandle** end() { return begin() + count; }

    void PushBack(WeakHandle* handle) {
        WeakHandle** slot = &begin()[count];
        *slot = nullptr;
        AssignRef(slot, handle);
        ++count;
    }

    // Tells every listed actor its slot.
    void Renumber() {
        if (count != 0) {
            u32 slot = 0;
            for (WeakHandle* handle : *this) {
                UnkRefHold_ldac964 hold(handle);
                hold.Get()->slot = slot++;
            }
        } else {
            field_0x44 = false;
        }
    }
};

void fn_7100dac964(UnkSlotList_ldac964* self, UnkSlotActor_ldac964* actor) {
    actor->field_0x14c40 = g_unk_710164bc3c[self->count].field_0x10;
    {
        UnkRefHold_ldac964 handle(GetWeakHandle(actor));
        self->PushBack(handle.ptr);
    }
    self->Renumber();
}
