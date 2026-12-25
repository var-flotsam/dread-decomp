// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

extern "C" float sqrtf(float);

struct Unk4_710074bc40 {
    f32 x;  // 0x0
    f32 y;  // 0x4
    f32 z;  // 0x8
};

struct Unk1_710074bc40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Unk4_710074bc40& vf_0x18();
};

struct UnkSwarmPath_710074bc40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();
    virtual Unk1_710074bc40* vf_0x30(u32 index);
};

struct UnkSwarmPathPos_710074bc40 {
    u32 field_0x0;  // 0x0
    u32 field_0x4;  // 0x4
};

struct UnkSwarmController_710074bc40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual UnkSwarmPath_710074bc40* vf_0x1a8(u32 id);
};

inline f32 Distance_710074bc40(const Unk4_710074bc40& to, const Unk4_710074bc40& from) {
    f32 dx = to.x - from.x;
    f32 dy = to.y - from.y;
    f32 dz = to.z - from.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

// Distance along the path from position a (offset fa) to position b (offset fb), or FLT_MAX when
// the two are not on the same path or an index is out of range.
f32 fn_710074bc40(UnkSwarmController_710074bc40* self, const UnkSwarmPathPos_710074bc40& a, f32 fa,
                  const UnkSwarmPathPos_710074bc40& b, f32 fb) {
    const u32 id = a.field_0x0;
    if (id != b.field_0x0)
        return 3.4028235e38f;
    UnkSwarmPath_710074bc40* owner = self->vf_0x1a8(id);
    if (owner == nullptr)
        return 3.4028235e38f;
    const u32 count = owner->vf_0x28();
    if (a.field_0x4 >= count || b.field_0x4 >= count)
        return 3.4028235e38f;
    f32 dist = fa - fb;
    if (fa >= fb && a.field_0x4 == b.field_0x4)
        return dist;
    const u32 end = b.field_0x4;
    for (u32 i = a.field_0x4 + 1;; ++i) {
        i = i < count ? i : 0;
        UnkSwarmPath_710074bc40* path = self->vf_0x1a8(id);
        const u32 path_count = path->vf_0x28();
        u32 next = i + 1 < path_count ? i + 1 : 0;
        const Unk4_710074bc40& to = path->vf_0x30(next)->vf_0x18();
        const Unk4_710074bc40& from = path->vf_0x30(i)->vf_0x18();
        dist += Distance_710074bc40(to, from);
        if (i == end)
            break;
    }
    return dist;
}
