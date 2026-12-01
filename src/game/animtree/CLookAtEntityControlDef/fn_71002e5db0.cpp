// Copy constructor (returns this) of a four-level object (each level sets its own vtable and copies
// its members): the string ids at 0x8, 0x10 and 0x40 are copied (counting a use on each non-empty
// one) and the words at 0x18..0x37 and 0x38 are copied plainly.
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

struct UnkLevelA {
    void** vtable;
    base::UnkPooledString field_0x8;

    UnkLevelA(const UnkLevelA& other) {
        vtable = g_unk_7101a21718 + 2;
        CopyId(field_0x8, other.field_0x8);
    }
};

struct UnkLevelB_2e5db0 : UnkLevelA {
    base::UnkPooledString field_0x10;
    UnkPair field_0x18;

    UnkLevelB_2e5db0(const UnkLevelB_2e5db0& other) : UnkLevelA(other) {
        vtable = g_unk_7101a21af8 + 2;
        CopyId(field_0x10, other.field_0x10);
        field_0x18 = other.field_0x18;
    }
};

struct UnkLevelC : UnkLevelB_2e5db0 {
    UnkPair field_0x28;
    u32 eUpAxis;
    u8 pad_0x3c[4];

    UnkLevelC(const UnkLevelC& other) : UnkLevelB_2e5db0(other) {
        vtable = g_unk_7101a21fc8 + 2;
        field_0x28 = other.field_0x28;
        eUpAxis = other.eUpAxis;
    }
};

struct UnkLevelD : UnkLevelC {
    base::UnkPooledString field_0x40;

    UnkLevelD(const UnkLevelD& other) : UnkLevelC(other) {
        vtable = g_unk_7101a21ef0 + 2;
        CopyId(field_0x40, other.field_0x40);
    }
};

// NON_MATCHING(minor): the copied words at 0x28..0x38 are held in other registers (x10/x11 and w9
// instead of x9/x10 and w11)
UnkLevelD* fn_71002e5db0(UnkLevelD* self, const UnkLevelD* other) {
    new (self) UnkLevelD(*other);
    return self;
}
