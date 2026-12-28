// CSwarmControllerComponent's unit: launches the valid swarm members near a point, each away from it (or along a
// given direction) at a random speed, releasing some and starting the billboard effect on the others; returns
// how many it released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "game/UnkTarget.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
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

struct UnkSwarmController_l74b57c;
struct UnkSwarmMember_l74b57c;
struct UnkTU1159Obj;
void fn_710074547c(UnkTU1159Obj* self, const Vector3* pos, s32 level, f32 scale, f32 lo, f32 hi);

static inline f32 RandRange_l74d95c(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return lo + (hi - lo) * r;
}

static inline bool Contains_l74d95c(const CRntVector<UnkMember_l74d95c*>& v, UnkMember_l74d95c* member) {
    for (u32 i = 0; i < v.count; ++i)
        if (v.data[i] == member)
            return true;
    return false;
}

static inline void* EffectPlayer_l74d95c() {
    void* player = g_unk_71726da048;
    if (!player) {
        player = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(player);
        g_unk_71726da048 = player;
    }
    return player;
}

// The swarm's billboard component, or null.
static inline UnkBillboard_l74d95c* Billboard_l74d95c(UnkSwarmController_l74d95c* self) {
    UnkBillboard_l74d95c* billboard = nullptr;
    if (self->field_0xe8 && self->field_0xe8->field_0x10) {
        UnkBillboard_l74d95c* object = self->field_0xe8->field_0x10->billboard;
        if (object && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkBillboard_l74d95c*)>(object->vtable[0])(object),
                                    fn_710072be34()))
            billboard = object;
    }
    return billboard;
}

static inline void* PlayEffect_l74d95c(void* player, u64 key, void* arg) {
    return fn_7100e1cb50(player, &key, arg);
}

// Starts the billboard component's effect on the member, the one for the side it goes to.
static inline void StartEffect_l74d95c(UnkSwarmController_l74d95c* self, UnkMember_l74d95c* member, const Vector3& dir) {
    UnkBillboard_l74d95c* billboard = Billboard_l74d95c(self);
    const f32 side = dir.x;
    void* player = EffectPlayer_l74d95c();
    void* effect;
    if (side > 0.0f)
        effect = PlayEffect_l74d95c(player, billboard->field_0xd0->key, g_unk_710164a9f8);
    else
        effect = PlayEffect_l74d95c(player, billboard->field_0xd0->key, g_unk_710164aa00);
    fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member), effect, 0);
}

static inline void Normalize_l74d95c(Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x = v.x * inv;
    v.y = inv * v.y;
    v.z = inv * v.z;
}

struct UnkSwarmController_ovb6;
struct UnkSwarmGroup_ovb6;

s32 fn_710074d95c(UnkSwarmController_ovb6* controller, UnkSwarmGroup_ovb6* group, void* centre_at, f32 radius, f32 chance,
                  s32 min_count, s32 max_count, f32 a, f32 b, s32 level, void* direction_at) {
    auto* self = reinterpret_cast<UnkSwarmController_l74d95c*>(controller);
    auto* list = reinterpret_cast<UnkMemberList_l74d95c*>(group);
    auto* point = static_cast<const CVector2D*>(centre_at);
    auto* direction = static_cast<const CVector2D*>(direction_at);
    const CVector2D centre = *point;
    const bool effects = self->vtable->effects_enabled(self);
    const f32 radius_sq = radius * radius;
    u64 i = 0;
    s32 released = 0;
    for (; i < list->count && list->active; ++i) {
        UnkMember_l74d95c* member = list->members[i];
        if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
            continue;
        if (member->level <= level && member->level != 0)
            continue;
        Vector3 dir;
        f32 distance_sq;
        {
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
            dir.x = pos.x - centre.x;
            dir.y = pos.y - centre.y;
            const f32 z = pos.z;
            dir.z = z;
            const f32 flat_sq = dir.x * dir.x + dir.y * dir.y;
            distance_sq = z * z + flat_sq;
        }
        if (!(distance_sq < radius_sq))
            continue;
        const bool release = (max_count < 0 || released < max_count) &&
                             (released < min_count || RandRange_l74d95c(0.0f, 1.0f) < chance);
        if (release) {
            fn_710074b680(reinterpret_cast<UnkSwarmController_l74b57c*>(self),
                          reinterpret_cast<UnkSwarmMember_l74b57c*>(member), nullptr, false);
            ++released;
        } else if (effects) {
            StartEffect_l74d95c(self, member, dir);
        }
        if (!effects)
            continue;
        if (direction)
            dir = Vector3(direction->x, direction->y, 0.0f);
        else
            Normalize_l74d95c(dir);
        fn_710074547c(reinterpret_cast<UnkTU1159Obj*>(member), &dir, level,
                      RandRange_l74d95c(self->speeds->min_speed, self->speeds->max_speed), a, b);
        if (!Contains_l74d95c(self->launched, member))
            self->launched.PushBack(member);
    }
    return released;
}
