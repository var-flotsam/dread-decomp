// Unit 205: lazily creates a static list object (vtable, vector reserved for 20 entries) and registers its destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"

struct Unk2_710016a414 {
    u64 field_0x0;   // 0x0
    u64 field_0x8;   // 0x8
    u64 field_0x10;  // 0x10
    u64 field_0x18;  // 0x18

    Unk2_710016a414(u64 a, u64 b, u64 c, u64 d) {
        field_0x10 = c;
        field_0x18 = d;
        field_0x0 = a;
        field_0x8 = b;
    }
};

struct Unk0_710016a414 {
    u64 field_0x0;                  // 0x0
    Unk2_710016a414 field_0x8;  // 0x8

    Unk0_710016a414(Unk0_710016a414&& other)
        : field_0x0(other.field_0x0),
          field_0x8(other.field_0x8.field_0x0, other.field_0x8.field_0x8, other.field_0x8.field_0x10,
                    other.field_0x8.field_0x18) {}
};

// The vtable is g_unk_7101a1d898 and the destructor fn_710016a37c, both defined elsewhere.
struct UnkList_710016a414 {
    UnkList_710016a414() : field_0x8(0xf) {
        field_0x8.Reserve(20);
        field_0x8.Clear();
    }
    virtual ~UnkList_710016a414();

    base::global::CRntVector<Unk0_710016a414> field_0x8;  // 0x8
};

extern UnkList_710016a414* g_unk_716e34c300;

static inline UnkList_710016a414* GetStaticInstance_710016a414() {
    static UnkList_710016a414 s_instance;
    return &s_instance;
}

void fn_710016a414() {
    if (g_unk_716e34c300 != nullptr)
        return;
    g_unk_716e34c300 = GetStaticInstance_710016a414();
}
