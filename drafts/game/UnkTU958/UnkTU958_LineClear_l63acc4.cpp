// Unit 958 of tools/tu_map.py: tests whether the segment from an actor to a point is free of collision.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkShapeFilter_590ac.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

extern void* g_unk_7101a23080[];

char* fn_7101127ac4(char* p0);
UnkColliderResult fn_7100d56604(UnkShapeTester_A5_b68* tester, void* a, void* owner, const base::math::Matrix44& transform,
                                UnkShapeFilter_590ac* filter, u32 flags);

struct UnkActorLink_acc4 {
    u8 pad_0x0[0x10];
    char* field_0x10;
};

struct UnkActorWithLink_acc4 : UnkActor {
    u8 pad_0x60[0x398 - sizeof(UnkActor)];
    UnkActorLink_acc4* link;  // 0x398
};

struct UnkPos_acc4 {
    f32 x, y, z;
};

struct UnkVec2_acc4 {
    f32 x, y;
};

struct UnkSegment_acc4 {
    UnkVec2_acc4 from;
    UnkVec2_acc4 to;
    UnkVec2_acc4 delta;
    UnkSegment_acc4(const UnkVec2_acc4& a, const UnkPos_acc4& b)
        : from(a), to{b.x, b.y}, delta{b.x - a.x, b.y - a.y} {}
};

struct UnkSegFilter_acc4 {
    void** vtable;
    s32 field_0x8;
    u8 pad_0xc[0x2c];
    bool hit;  // 0x38
    UnkPos_acc4 pos;
    u64 field_0x50;
    UnkSegFilter_acc4(const UnkPos_acc4& p)
        : vtable(g_unk_7101a23080 + 2), field_0x8(-1), pad_0xc{}, hit(false), pos(p), field_0x50(0) {}
};

static inline UnkShapeTester_A5_b68* Tester_acc4() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

bool fn_710063acc4(void* unused, UnkActorWithLink_acc4* actor, const UnkPos_acc4* target) {
    if (!actor || !fn_7100d7c990(actor) || !actor->link || !actor->link->field_0x10)
        return true;
    char* shape = fn_7101127ac4(actor->link->field_0x10);
    if (!shape)
        return true;
    UnkActor* base = fn_7100d7c990(actor);
    UnkVec2_acc4 start = {base->field_0x44, base->field_0x54};
    UnkPos_acc4 pos = *target;
    UnkSegment_acc4 seg(start, pos);
    UnkSegFilter_acc4 filter(pos);
    base::math::Matrix44 identity = {};
    identity.m[15] = 1.0f;
    identity.m[10] = 1.0f;
    identity.m[5] = 1.0f;
    identity.m[0] = 1.0f;
    UnkShapeTester_A5_b68* tester = Tester_acc4();
    fn_7100d56604(tester, &seg, shape, identity, reinterpret_cast<UnkShapeFilter_590ac*>(&filter), 2);
    if (filter.hit)
        return false;
    return true;
}
