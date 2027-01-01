// CChozoCommanderKiCounterAttack's unit: the region the counter attack covers, as a box. While it waits
// it grows the given box to the point ahead of the owner; once active it spans owner and player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkKiSettings_l42eb58 {
    u8 pad_0x0[0x10c];
    f32 reach;
};

struct UnkPart665 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x40];
    UnkKiSettings_l42eb58* settings;
    bool field_0x58;
    u8 pad_0x59[0x3];
    f32 cooldown;
};

struct UnkKiMovement_l42eb58 {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkKiBox_l42eb58 {
    Vector3 min;
    Vector3 max;

    UnkKiBox_l42eb58(const Vector3& lo, const Vector3& hi) : min(lo), max(hi) {}

    void Extend(const Vector3& point) {
        min = Vector3(min.x < point.x ? min.x : point.x, min.y < point.y ? min.y : point.y,
                      min.z < point.z ? min.z : point.z);
        max = Vector3(max.x > point.x ? max.x : point.x, max.y > point.y ? max.y : point.y,
                      max.z > point.z ? max.z : point.z);
    }
};

// The actor's position (the translation of its transform).
inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline const Matrix44* Transform(const UnkActor* actor) {
    return reinterpret_cast<const Matrix44*>(actor->field_0x38);
}

// The horizontal part of a transform's forward axis: which way it faces.
inline f32 Facing_l42eb58(const Matrix44* transform) {
    return fn_710002614c(transform).m[2];
}

// The point the counter attack reaches ahead of its owner.
inline Vector3 PointAhead(UnkKiSettings_l42eb58* const& settings, const UnkActor* owner) {
    const Vector3 position = Position(owner);
    const Matrix44& m = fn_710002614c(Transform(owner));
    const Vector3 forward(m.m[2], m.m[6], m.m[10]);
    return position + forward * settings->reach;
}

static inline f32 KeepApart(f32 v) {
    return __builtin_constant_p(v) ? v + 0.0f : v;
}

// CLEANUP(steering): __builtin_constant_p in KeepApart (always false here; either arm gives the same sum with 0.0f): keeps the
// two corners' equal z sums apart until code generation, so that the first Extend compares z once for the minimum and once for
// the maximum.
void fn_710042eb58(UnkPart665* part, void* arg) {
    if (part->field_0x58)
        return;
    if (part->cooldown < 0.0f) {
        static_cast<UnkKiBox_l42eb58*>(arg)->Extend(PointAhead(part->settings, part->owner));
    } else {
        UnkActor* player = fn_7100d7c990(part->owner);
        if (!player)
            return;
        const Vector3 at = Position(part->owner);
        UnkKiBox_l42eb58 area(at + Vector3(-100.0f, -210.0f, 0.0f),
                              Vector3(at.x, at.y, KeepApart(at.z)) + Vector3(100.0f, 270.0f, 0.0f));
        const Matrix44* transform = Transform(player);
        Vector3 front;
        if (static_cast<UnkKiMovement_l42eb58*>(player->field_0x1f0)->speed > 0.0f) {
            front = Position(player);
            front.x += Facing_l42eb58(transform) * 450.0f;
            front.y += 250.0f;
            if (IsNear(Facing_l42eb58(Transform(part->owner)), Facing_l42eb58(transform))) {
                Vector3 behind = Position(part->owner);
                behind.x += Facing_l42eb58(transform) * -300.0f;
                area.Extend(behind);
            }
        } else {
            front = Position(player);
            front.x += Facing_l42eb58(transform) * 100.0f;
            front.y += 250.0f;
        }
        Vector3 back = Position(player);
        back.x += Facing_l42eb58(transform) * -100.0f;
        back.y += -127.0f;
        area.Extend(front);
        area.Extend(back);
        *static_cast<UnkKiBox_l42eb58*>(arg) = area;
    }
}
