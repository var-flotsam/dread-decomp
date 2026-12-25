// Unit 2702 (CAIComponent's neighbourhood): after the base update (fn_710024facc), copies the
// object's current callback set and word into an element, appends it to the object's list unless an
// equal element is already there, then clears a flag pair.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/CActorComponent.h"
#include "game/UnkCallbackSetVector.h"
#include "game/UnkTU341.h"
#include "game/UnkTU2702.h"
#include "types.h"

// The callback set of vtable 0x7101a20950, with its vtables spelled out.
struct UnkSet_l0f9e2c {
    void* vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;
    UnkRefCounted* owner;

    UnkSet_l0f9e2c() : field_0x30(0) {
        vtable = g_unk_7101a20950 + 2;
        owner = nullptr;
    }
    ~UnkSet_l0f9e2c() {
        vtable = g_unk_7101a20950 + 2;
        if (UnkRefCounted* p = owner) {
            if (--p->ref_count == 0)
                p->Delete();
        }
        vtable = g_unk_7101a20998 + 2;
    }
};

struct UnkElem_l0f9e2c {
    UnkSet_l0f9e2c set;
    u32 field_0x40;
};

struct UnkFlagPair_l0f9e2c {
    bool field_0x0;
    bool field_0x1;
};

struct UnkAIObject_l0f9e2c {
    u8 pad_0x0[0x1350];
    UnkSet_l0f9e2c current;     // 0x1350
    UnkCallbackSetVector list;          // 0x1390
    u32 field_0x13b8;
    u8 pad_0x13bc[0x14];
    UnkFlagPair_l0f9e2c flags;  // 0x13d0
};
static_assert(__builtin_offsetof(UnkAIObject_l0f9e2c, flags) == 0x13d0, "layout");

// The set's copy assignment: shares the owner and copies the count and the callbacks.
inline void AssignSet(UnkSet_l0f9e2c& dst, const UnkSet_l0f9e2c& src) {
    fn_7100234f78(reinterpret_cast<base::CountedRef*>(&dst.owner),
                  reinterpret_cast<const base::CountedRef*>(&src.owner));
    dst.field_0x30 = src.field_0x30;
    fn_710023b29c(&dst.callbacks, &src.callbacks);
}

inline bool Contains(const UnkCallbackSetVector& list, const UnkElem_l0f9e2c& value) {
    for (u64 i = 0; i < list.count; ++i) {
        if (fn_71011136b8(reinterpret_cast<const UnkCompared_0x48*>(&list.data[i]),
                          reinterpret_cast<const UnkCompared_0x48*>(&value)))
            return true;
    }
    return false;
}

void fn_71010f9e2c(UnkAIObject_l0f9e2c* self) {
    UnkFlagPair_l0f9e2c& flags = self->flags;
    fn_710024facc(reinterpret_cast<UnkSmBase_b60*>(self));
    UnkElem_l0f9e2c elem;
    elem.field_0x40 = self->field_0x13b8;
    AssignSet(elem.set, self->current);
    if (!Contains(self->list, elem))
        fn_7101114588(reinterpret_cast<UnkEntryVector*>(&self->list), reinterpret_cast<const UnkEntry*>(&elem));
    flags.field_0x0 = false;
    flags.field_0x1 = false;
}
