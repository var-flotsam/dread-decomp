#pragma once

// The camera-rail node (0x58 bytes: vtable, three words, a callback set) as the arrays of them build it:
// copied (its insert fn_7100c0c10c and append fn_7100c090cc) or moved into unused storage when they grow.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "game/SCameraRailNode.h"
#include "game/UnkTU341.h"
#include "types.h"

// The callback set a node holds: a base with the callbacks, and the counted owner. Its vtable is the base's
// (g_unk_7101a20998) while the base part is built and the set's own (g_unk_7101a20950) after.
struct UnkCopiedRailSetBase {
    void** vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkCopiedRailSetBase() : vtable(&g_unk_7101a20998[2]), field_0x30(0) {}
};

struct UnkCopiedRailSet : UnkCopiedRailSetBase {
    base::CountedRef owner;

    UnkCopiedRailSet(const UnkCopiedRailSet& other) {
        vtable = &g_unk_7101a20950[2];
        owner.ptr = nullptr;
        owner.Set(other.owner.ptr);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
};
static_assert(sizeof(UnkCopiedRailSet) == 0x40, "UnkCopiedRailSet layout");

struct UnkCopiedRailNode;

struct UnkCopiedRailNodeVtbl {
    void* vf_0x0;
    void (*Destroy)(UnkCopiedRailNode* self);
};

struct UnkCopiedRailNode {
    const UnkCopiedRailNodeVtbl* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    UnkCopiedRailSet set;

    UnkCopiedRailNode(const UnkCopiedRailNode& other)
        : vtable(reinterpret_cast<const UnkCopiedRailNodeVtbl*>(g_unk_7101aa2888 + 0x10)),
          field_0x8(other.field_0x8), field_0xc(other.field_0xc), field_0x10(other.field_0x10), set(other.set) {}

    // Moves this node into the unused storage at `to`; the set moves with its own move constructor.
    void MoveTo(UnkCopiedRailNode* to) {
        to->vtable = reinterpret_cast<const UnkCopiedRailNodeVtbl*>(g_unk_7101aa2888 + 0x10);
        to->field_0x8 = field_0x8;
        to->field_0xc = field_0xc;
        to->field_0x10 = field_0x10;
        new (&to->set) UnkHalf_cu(reinterpret_cast<UnkHalf_cu&&>(set));
    }
    void Destroy() { vtable->Destroy(this); }
};
static_assert(sizeof(UnkCopiedRailNode) == 0x58, "UnkCopiedRailNode layout");
