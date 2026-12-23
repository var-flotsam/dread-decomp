// CSwarmControllerComponent's unit: launches the valid swarm members near a point, each away from it (or along a
// given direction) at a random speed, releasing some and starting the billboard effect on the others; returns
// how many it released. Names and layouts are placeholders.
#include <cstdlib>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "game/UnkTarget.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;

extern u8 g_unk_710164a9f8[];
extern u8 g_unk_710164aa00[];

struct UnkMember_l74d95c {
    u8 pad_0x0[0x28];
    s32 level;  // 0x28
};

struct UnkMemberList_l74d95c {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x93];
    UnkMember_l74d95c** members;  // 0xb8
    u32 count;                    // 0xc0
};

struct UnkKeyHolder_l74d95c {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkBillboard_l74d95c {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkKeyHolder_l74d95c* field_0xd0;
};

struct UnkChain2_l74d95c {
    u8 pad_0x0[0x10];
    UnkBillboard_l74d95c* billboard;  // 0x10
};

struct UnkChain1_l74d95c {
    u8 pad_0x0[0x10];
    UnkChain2_l74d95c* field_0x10;
};

struct UnkSpeedRange_l74d95c {
    u8 pad_0x0[0xc8];
    f32 min_speed;  // 0xc8
    f32 max_speed;  // 0xcc
};

struct UnkSwarmController_l74d95c;

struct UnkSwarmControllerVtbl_l74d95c {
    u8 pad_0x0[0x220];
    bool (*effects_enabled)(UnkSwarmController_l74d95c* self);  // 0x220
};

struct UnkSwarmController_l74d95c {
    UnkSwarmControllerVtbl_l74d95c* vtable;  // 0x0
    u8 pad_0x8[0xe0];
    UnkChain1_l74d95c* field_0xe8;
    u8 pad_0xf0[0xf0];
    UnkSpeedRange_l74d95c* speeds;  // 0x1e0
    u8 pad_0x1e8[0x20];
    CRntVector<UnkMember_l74d95c*> launched;  // 0x208
};

void fn_710074b680(UnkSwarmController_l74d95c* self, UnkMember_l74d95c* member, void* searcher, bool flag);
void fn_710074547c(UnkMember_l74d95c* member, f32 speed, f32 a, f32 b, const CVector3D* direction, s32 level);

inline f32 RandRange(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return lo + (hi - lo) * r;
}

inline bool Contains(const CRntVector<UnkMember_l74d95c*>& v, UnkMember_l74d95c* member) {
    for (u32 i = 0; i < v.count; ++i)
        if (v.data[i] == member)
            return true;
    return false;
}

// Starts the billboard component's effect on the member, the one for its side.
inline void StartEffect(UnkSwarmController_l74d95c* self, UnkMember_l74d95c* member, const CVector3D& dir) {
    UnkBillboard_l74d95c* billboard = nullptr;
    if (self->field_0xe8 && self->field_0xe8->field_0x10) {
        UnkBillboard_l74d95c* obj = self->field_0xe8->field_0x10->billboard;
        if (obj && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkBillboard_l74d95c*)>(obj->vtable[0])(obj),
                                 fn_710072be34()))
            billboard = obj;
    }
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    u64 key = billboard->field_0xd0->key;
    fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member),
                  fn_7100e1cb50(manager, &key, dir.x > 0.0f ? g_unk_710164a9f8 : g_unk_710164aa00), 0);
}

s32 fn_710074d95c(UnkSwarmController_l74d95c* self, UnkMemberList_l74d95c* list, const CVector2D* point, f32 radius,
                  f32 chance, f32 a, f32 b, s32 min_count, s32 max_count, s32 level, const CVector2D* direction) {
    const f32 cx = point->x;
    const f32 cy = point->y;
    const bool effects = self->vtable->effects_enabled(self);
    s32 released = 0;
    const f32 radius_sq = radius * radius;
    for (u64 i = 0; i < list->count && list->active; ++i) {
        UnkMember_l74d95c* member = list->members[i];
        if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
            continue;
        const bool eligible = member->level > level || member->level == 0;
        if (!eligible)
            continue;
        CVector3D dir;
        {
            // The member's offset from the point, flat.
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
            dir.x = pos.x - cx;
            dir.y = pos.y - cy;
            dir.z = pos.z;
        }
        if (!(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y) < radius_sq))
            continue;
        bool release = (max_count < 0 || released < max_count) && (released < min_count || RandRange(0.0f, 1.0f) < chance);
        if (release) {
            fn_710074b680(self, member, nullptr, false);
            ++released;
        } else if (effects) {
            StartEffect(self, member, dir);
        }
        if (!effects)
            continue;
        if (direction) {
            dir.x = direction->x;
            dir.y = direction->y;
            dir.z = 0.0f;
        } else {
            dir = base::math::Normalized(dir);
        }
        fn_710074547c(member, RandRange(self->speeds->min_speed, self->speeds->max_speed), a, b, &dir, level);
        if (!Contains(self->launched, member))
            self->launched.PushBack(member);
    }
    return released;
}
