// SNavMeshPath unit: grows the point table so that `index` exists (new points get the default values),
// then takes a temporary copy of that point and flags the copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkNavMeshPath.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "types.h"


struct UnkPayload_l2ac720 {
    u64 unk_0x0[0x20];

    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }

    UnkPayload_l2ac720() { fn_71002b57bc(Object()); }
    UnkPayload_l2ac720(const UnkPayload_l2ac720& other) { fn_71002b58c0(Object(), other.Object()); }
    ~UnkPayload_l2ac720() { fn_71002b6094(Object()); }
};

#pragma pack(push, 1)
struct UnkPointId_l2ac720 {
    u16 field_0x0 = 0xffff;
    u8 field_0x2 = 0xff;
};
#pragma pack(pop)

struct UnkPointFlags_l2ac720 {
    u8 field_0x0;
    u8 field_0x1;

    UnkPointFlags_l2ac720() : field_0x0(0), field_0x1(0) {}
};

#pragma pack(push, 4)
struct UnkPoint_l2ac720 {
    void** vtable;
    UnkPointId_l2ac720 id;  // 0x8
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    UnkPayload_l2ac720 field_0x18;
    UnkPointFlags_l2ac720 flags;  // 0x118
    u8 pad_0x11a[6];

    UnkPoint_l2ac720()
        : vtable(g_unk_7101a21120 + 2), id(), field_0xc(0), field_0x10(0),
          field_0x14(0), flags() {}
    UnkPoint_l2ac720(const UnkPoint_l2ac720& other)
        : vtable(g_unk_7101a21120 + 2), id(other.id),
          field_0xc(other.field_0xc), field_0x10(other.field_0x10), field_0x14(other.field_0x14),
          field_0x18(other.field_0x18), flags(other.flags) {}
    ~UnkPoint_l2ac720() { vtable = g_unk_7101a21120 + 2; }
};

struct UnkPointTable_l2ac720 {
    void** vtable;
    u32 count;
    UnkPoint_l2ac720 points[250];

    UnkPoint_l2ac720& GrowAt(u32 index) {
        if (index + 1 > count) {
            for (u32 i = count; i < index + 1; ++i) {
                new (&points[i]) UnkPoint_l2ac720;
            }
            count = index + 1;
        }
        return points[index];
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkPoint_l2ac720) == 0x120, "UnkPoint_l2ac720 layout");


void fn_71002ac720(UnkPointTable_l2ac720* self, u32 index) {
    UnkPoint_l2ac720 point = self->GrowAt(index);
    point.flags.field_0x0 = 1;
}
