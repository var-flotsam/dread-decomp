// Move constructor of a four-level object (each level sets its own vtable and takes its members):
// the string id at 0x8 is copied, those at 0x10 and 0x40 are taken over (the source is left with
// the empty string) and the words at 0x18..0x37 and 0x38 are copied plainly.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkPair.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"
#include "game/animtree/CLookAtEntityControlDef.h"
#include "game/animtree/CLookAtPosControlDef.h"
#include "types.h"

using base::global::StringPoolEntry;

// What CStrId's copy constructor does.
__attribute__((always_inline)) static inline void CopyId(base::UnkPooledString& dst, const base::UnkPooledString& src) {
    dst.data = src.data;
    if (&g_string_pool->empty != dst.data)
        ++dst.data->ref_count;
}

// Takes the string over and leaves the empty one behind.
__attribute__((always_inline)) static inline void MoveId(base::UnkPooledString& dst, base::UnkPooledString& src) {
    dst.data = src.data;
    src.data = &g_string_pool->empty;
}

struct UnkLevelA_2e5e80 {
    void** vtable;
    base::UnkPooledString field_0x8;

    UnkLevelA_2e5e80(UnkLevelA_2e5e80& other) {
        vtable = g_unk_7101a21718 + 2;
        CopyId(field_0x8, other.field_0x8);
    }
};

struct UnkLevelB : UnkLevelA_2e5e80 {
    base::UnkPooledString field_0x10;
    UnkPair field_0x18;

    UnkLevelB(UnkLevelB& other) : UnkLevelA_2e5e80(other) {
        vtable = g_unk_7101a21af8 + 2;
        MoveId(field_0x10, other.field_0x10);
        field_0x18 = other.field_0x18;
    }
};

struct UnkLevelC_2e5e80 : UnkLevelB {
    UnkPair field_0x28;
    u32 eUpAxis;
    u8 pad_0x3c[4];

    UnkLevelC_2e5e80(UnkLevelC_2e5e80& other) : UnkLevelB(other) {
        vtable = g_unk_7101a21fc8 + 2;
        field_0x28 = other.field_0x28;
        eUpAxis = other.eUpAxis;
    }
};

struct UnkLevelD_2e5e80 : UnkLevelC_2e5e80 {
    base::UnkPooledString field_0x40;

    UnkLevelD_2e5e80(UnkLevelD_2e5e80& other) : UnkLevelC_2e5e80(other) {
        vtable = g_unk_7101a21ef0 + 2;
        MoveId(field_0x40, other.field_0x40);
    }
};

// NON_MATCHING(minor): the copied words at 0x28..0x38 are loaded and stored in a different order
// (the pair before the u32 instead of after it)
void fn_71002e5e80(UnkLevelD_2e5e80* self, UnkLevelD_2e5e80* other) {
    new (self) UnkLevelD_2e5e80(*other);
}
