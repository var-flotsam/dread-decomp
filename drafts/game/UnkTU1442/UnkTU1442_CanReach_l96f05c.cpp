// Unit 1442: whether the actor may go on toward a point. Never under a push or crazy track; else, while a
// reach limit is set, runs the path follower's side search and checks the distance it finds against the
// limit. Names and layouts are placeholders.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPathAI_l96f05c {
    void** vtable;
    u8 pad_0x8[0x60];
    u8 follower[0x30];  // 0x68, the path follower

    f32 vf_0x6f0() { return reinterpret_cast<f32 (*)(UnkPathAI_l96f05c*)>(vtable[0x6f0 / 8])(this); }
};

struct UnkOwner_l96f05c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x220 - 0x78];
    UnkAnimationComponent* track;  // 0x220
    u8 pad_0x228[0x18];
    UnkPathAI_l96f05c* ai;  // 0x240
};

struct UnkMovement_l96f05c {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
};

struct UnkTarget_l96f05c {
    u8 pad_0x0[0x20];
    CVector2D pos;  // 0x20
};

struct UnkSelf_l96f05c {
    u8 pad_0x0[0x30];
    UnkOwner_l96f05c* owner;  // 0x30
    UnkMovement_l96f05c* movement;  // 0x38
    u8 pad_0x40[0x49];
    bool flag;  // 0x89
    u8 pad_0x8a[0xc80 - 0x8a];
    f32 limit;  // 0xc80
    bool has_limit;  // 0xc84
};

// The side search's result as this function holds it: 0x14 bytes.
struct UnkSearchOut_l96f05c {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkSearchOut_l96f05c() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// The third column of a transform: the direction it faces.
static inline CVector3D UnkAxisZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// Runs the side search from `from` to `to`; `distance` receives the length it finds.
static inline bool UnkSearchSide(UnkSelf_l96f05c* self, const CVector2D* from, const UnkTarget_l96f05c* target,
                                 f32* distance) {
    UnkPathAI_l96f05c* ai = self->owner->ai;
    UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(ai->follower);
    u32 forward;
    CVector2D point = {0.0f, 0.0f};
    bool blocked;
    s32 edge_from = -1;
    s32 edge_to = -1;
    f32 step = ai->vf_0x6f0();
    const CVector2D* to = &target->pos;
    UnkSearchOut_l96f05c out;

    CVector2D dir;
    fn_710007b430(&dir, &self->movement->dir);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    CVector2D facing;
    CVector3D axis = UnkAxisZ(m);
    fn_710007b430(&facing, &axis);

    return fn_710035e8d8(follower, from, to, &dir, &facing, self->flag, &point, &forward, step, &blocked,
                         reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                         reinterpret_cast<u32*>(distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                         std::function<void()>());
}

bool fn_710096f05c(UnkSelf_l96f05c* self, UnkTarget_l96f05c* target, const CVector2D* from, bool near_only,
                   f32* out_distance) {
    UnkAnimationComponent* track = self->owner->track;
    if (track && (fn_710117b348(track, fn_7100d253f8()) || fn_710117b348(track, fn_7100cf3508())))
        return false;

    f32 distance = 0.0f;
    if (!self->has_limit)
        return true;
    f32 limit = self->limit;
    if (!(limit < 3.4028235e38f))
        return true;
    if (!(limit < 10.0f) && near_only)
        return true;

    if (!UnkSearchSide(self, from, target, &distance))
        return true;
    bool within = distance <= limit + 1.0f;
    if (out_distance)
        *out_distance = distance;
    return within;
}
