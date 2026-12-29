// build-flags: debug-info
// CFlockingSwarmControllerComponent unit (tools/tu_map.py unit 1158): the flock's steering, one vector
// per member: its heading at cruise speed, away from close flock-mates or else towards their centre,
// away from obstacles and turned off a wall it is about to cross.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3_cs.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

struct UnkFlockMember_l74124c {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x1b];
    f32 field_0x40;
    f32 size;   // 0x44
    s32 group;  // 0x48
    u8 pad_0x4c[0x10];
    f32 lateral;     // 0x5c
    f32 half_width;  // 0x60
    u8 pad_0x64[0x7];
    bool field_0x6b;
    bool field_0x6c;
    u8 pad_0x6d[0x1b];
    Vector3 heading;  // 0x88
    Vector3 side;     // 0x94: across the way it follows
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkFlockMember_l74124c) == 0x148, "member size");

struct UnkFlock_l74124c {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x38];
    UnkFlockMember_l74124c* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Whether there is a member `index`.
    bool Has(s32 index) const { return index < count && members; }
};

struct UnkFlockHolder_l74124c {
    u8 pad_0x0[0x10];
    UnkFlock_l74124c* flock;  // 0x10
};

// What the flock steers by.
enum UnkFlockRule_l74124c : u32 {
    kCruise = 1,
    kSeparate = 2,
    kGather = 4,
    kAvoidObstacles = 8,
    kAvoidWalls = 0x10,
};

struct UnkFlockSwarm_l74124c {
    void** vtable;
    u8 pad_0x8[0x88];
    base::global::CRntVector<UnkVec3_cs> obstacles;  // 0x90
    u8 pad_0xb8[0x2c];
    f32 obstacle_weight;  // 0xe4
    UnkFlockHolder_l74124c* holder;  // 0xe8
    u8 pad_0xf0[0x248];
    u32 rules;  // 0x338

    bool Has(UnkFlockRule_l74124c rule) const { return (rules & rule) != 0; }
    UnkFlock_l74124c* Flock() { return holder ? holder->flock : nullptr; }
    UnkFlockMember_l74124c* Member(s32 index) {
        UnkFlock_l74124c* flock = Flock();
        return flock->Has(index) ? &flock->members[index] : nullptr;
    }
    f32 CruiseSpeed() { return reinterpret_cast<f32 (*)(UnkFlockSwarm_l74124c*)>(vtable[0x2a8 / 8])(this); }
    f32 GatherWeight() { return reinterpret_cast<f32 (*)(UnkFlockSwarm_l74124c*)>(vtable[0x2b0 / 8])(this); }
    f32 SeparateWeight() { return reinterpret_cast<f32 (*)(UnkFlockSwarm_l74124c*)>(vtable[0x2b8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkFlockSwarm_l74124c, obstacle_weight) == 0xe4, "layout");
static_assert(__builtin_offsetof(UnkFlockSwarm_l74124c, rules) == 0x338, "layout");

static inline UnkFlockMember_l74124c* MemberAt(UnkFlockSwarm_l74124c* self, s32 index) {
    return self->Member(index);
}

static inline const Vector3& AsVector3(const UnkVec3_cs& v) {
    return reinterpret_cast<const Vector3&>(v);
}

static inline void AddTo(Vector3& v, const Vector3& d) {
    v.x += d.x;
    v.y += d.y;
    v.z += d.z;
}

// The angle of a cosine, clamped to [0, pi].
static inline f32 SafeAcos(f32 c) {
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.14159265f;
    return acosf(c);
}

void fn_710074124c(UnkFlockingSwarmController* controller, base::global::CRntVector<UnkVec3_cs>* positions,
                   base::global::CRntVector<UnkVec3_cs>* targets) {
    // This function's view of the controller.
    UnkFlockSwarm_l74124c* self = reinterpret_cast<UnkFlockSwarm_l74124c*>(controller);
    base::reflection::ReflectedObject* char_class = self->holder->flock->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_710072be34()))
        return;

    for (u64 i = 0; i < targets->count; ++i) {
        UnkFlockMember_l74124c* member = MemberAt(self, i);
        if (!member->active)
            continue;
        member->field_0x6b = false;
        member->field_0x6c = false;
        const Vector3& pos = AsVector3(positions->data[i]);
        f32 radius = member->size * 0.7f;
        f32 radius_sq = radius * radius;

        // The places of all the flock-mates, and the offsets of those close by.
        Vector3 sum(0.0f, 0.0f, 0.0f);
        Vector3 offset(0.0f, 0.0f, 0.0f);
        u32 close = 0;
        u32 mates = 0;
        for (u32 j = 0; j < positions->count; ++j) {
            if (i == j)
                continue;
            UnkFlockMember_l74124c* other = &self->holder->flock->members[static_cast<s32>(j)];
            if (!other->active || member->group != other->group)
                continue;
            const Vector3& p = AsVector3(positions->data[j]);
            f32 distance_sq = DistanceSq(p, pos);
            AddTo(sum, p);
            ++mates;
            if (distance_sq < radius_sq) {
                AddTo(offset, p - pos);
                ++close;
            }
        }

        Vector3 heading = member->heading;
        Vector3 steer(0.0f, 0.0f, 0.0f);
        if (self->Has(kCruise))
            AddTo(steer, heading * self->CruiseSpeed());

        bool separate = self->Has(kSeparate);
        bool gather = self->Has(kGather);
        if (close != 0 && separate) {
            f32 n = close;
            Vector3 away = -Normalized(Vector3(offset.x / n, offset.y / n, 0.0f));
            if (Dot(heading, away) > 0.0f)
                AddTo(steer, away * self->SeparateWeight());
        } else if (mates != 0 && gather) {
            f32 n = mates;
            f32 center_y = sum.y / n;
            f32 center_x = sum.x / n;
            Vector3 inward = Normalized(Vector3(center_x - pos.x, center_y - pos.y, 0.0f));
            f32 extent = radius * n;
            f32 spread = extent * 0.5f;
            UnkVec3Result at = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
            Vector3 center(center_x, center_y, 0.0f);
            f32 ratio = Length(center - reinterpret_cast<const Vector3&>(at)) / spread;
            if (Dot(inward, heading) > 0.0f) {
                Vector3 pull = inward * self->GatherWeight() * ratio;
                member->field_0x6b = ratio > 0.7f;
                AddTo(steer, pull);
                member->field_0x6c = true;
            } else {
                member->field_0x6c = ratio > 0.7f;
                member->field_0x6b = true;
            }
        }

        if (self->Has(kAvoidObstacles)) {
            Vector3 push(0.0f, 0.0f, 0.0f);
            for (u32 k = 0; k < self->obstacles.count; ++k) {
                if (DistanceSq(AsVector3(*fn_71000cc374(&self->obstacles, k)), pos) < radius_sq)
                    AddTo(push, pos - AsVector3(*fn_71000cc374(&self->obstacles, k)));
            }
            AddTo(steer, push * self->obstacle_weight);
        }

        if (self->Has(kAvoidWalls)) {
            f32 reach = member->lateral + member->field_0x40 + 20.0f;
            Vector3 side = member->side;
            if (!(Dot(side, heading) < 0.0f)) {
                side.x = -side.x;
                side.y = -side.y;
                side.z = -side.z;
            }
            if (reach > member->half_width) {
                f32 into = Dot(steer, side);
                if (into > 0.0f) {
                    f32 cosine = fabsf(cosf(SafeAcos(into / (Length(side) * Length(steer)))));
                    steer = steer - side * 2.0f * Length(steer) * cosine;
                }
            }
        }
        reinterpret_cast<Vector3&>(*fn_71000cc374(targets, i)) = steer;
    }
}
