// Copy constructor (returns this) of a four-level animtree control definition: each level sets its
// vtable and copies its members, counting a use on each non-empty string id it copies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkPair.h"
#include "game/animtree/CAnimatedNodeDef.h"
#include "game/animtree/CBoneControlDef.h"
#include "game/animtree/CLookAtEntityControlDef.h"
#include "game/animtree/CLookAtPosControlDef.h"
#include "types.h"

// What CStrId's copy constructor does.
static inline void CopyId(base::UnkPooledString& dst, const base::UnkPooledString& src) {
    dst.data = src.data;
    if (&g_string_pool->empty != dst.data)
        ++dst.data->ref_count;
}

struct UnkLevelA_2e5db0 {
    void** vtable;
    base::UnkPooledString field_0x8;

    UnkLevelA_2e5db0(const UnkLevelA_2e5db0& other) {
        vtable = g_unk_7101a21718 + 2;
        CopyId(field_0x8, other.field_0x8);
    }
};

struct UnkLevelB_2e5db0 : UnkLevelA_2e5db0 {
    base::UnkPooledString field_0x10;
    UnkPair field_0x18;

    UnkLevelB_2e5db0(const UnkLevelB_2e5db0& other) : UnkLevelA_2e5db0(other) {
        vtable = g_unk_7101a21af8 + 2;
        CopyId(field_0x10, other.field_0x10);
        field_0x18 = other.field_0x18;
    }
};

// The words at 0x28..0x3b, copied as one value; the last is the up axis.
struct UnkAxisParams_2e5db0 {
    u32 field_0x0[4];
    u32 eUpAxis;
};

struct UnkLevelC_2e5db0 : UnkLevelB_2e5db0 {
    UnkAxisParams_2e5db0 params;
    u8 pad_0x3c[4];

    UnkLevelC_2e5db0(const UnkLevelC_2e5db0& other) : UnkLevelB_2e5db0(other) {
        vtable = g_unk_7101a21fc8 + 2;
        params = other.params;
    }
};

struct UnkLevelD_2e5db0 : UnkLevelC_2e5db0 {
    base::UnkPooledString field_0x40;

    UnkLevelD_2e5db0(const UnkLevelD_2e5db0& other) : UnkLevelC_2e5db0(other) {
        vtable = g_unk_7101a21ef0 + 2;
        CopyId(field_0x40, other.field_0x40);
    }
};

UnkLevelD_2e5db0* fn_71002e5db0(UnkLevelD_2e5db0* self, const UnkLevelD_2e5db0* other) {
    new (self) UnkLevelD_2e5db0(*other);
    return self;
}
