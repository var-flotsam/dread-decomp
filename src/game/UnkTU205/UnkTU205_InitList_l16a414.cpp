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

struct UnkList_710016a414 {  // vtable g_unk_7101a1d898
    UnkList_710016a414() : field_0x8(0xf) {
        field_0x8.Reserve(20);
        field_0x8.Clear();
    }
    virtual ~UnkList_710016a414();  // fn_710016a37c

    base::global::CRntVector<Unk0_710016a414> field_0x8;  // 0x8
};

extern UnkList_710016a414* g_unk_716e34c300;

void fn_710016a414() {
    if (g_unk_716e34c300 != nullptr)
        return;
    static UnkList_710016a414 s_instance;
    g_unk_716e34c300 = &s_instance;
}
