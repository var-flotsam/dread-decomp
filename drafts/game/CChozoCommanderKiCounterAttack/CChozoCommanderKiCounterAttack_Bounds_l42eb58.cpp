// CChozoCommanderKiCounterAttack's unit: the region the counter attack covers, as a box. While it waits
// it grows the given box to the point ahead of the owner; once active it spans owner and player. Names and
// layouts are placeholders.
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "types.h"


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

// The part as the waiting branch reads it.
struct UnkKiWaiting_l42eb58 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
};

struct UnkKiMovement_l42eb58 {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkKiPoint_l42eb58 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkKiBox_l42eb58 {
    UnkKiPoint_l42eb58 min;
    UnkKiPoint_l42eb58 max;

    UnkKiBox_l42eb58() {}
    UnkKiBox_l42eb58(const base::math::Vector3& lo, const base::math::Vector3& hi)
        : min{lo.x, lo.y, lo.z}, max{hi.x, hi.y, hi.z} {}

    void Extend(const base::math::Vector3& point) {
        min = UnkKiPoint_l42eb58{min.x < point.x ? min.x : point.x, min.y < point.y ? min.y : point.y,
                                 min.z < point.z ? min.z : point.z};
        max = UnkKiPoint_l42eb58{max.x > point.x ? max.x : point.x, max.y > point.y ? max.y : point.y,
                                 max.z > point.z ? max.z : point.z};
    }
};

// The actor's position (the translation of its transform).
inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline const base::math::Matrix44& Transform(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

void fn_710042eb58(UnkPart665* part, void* arg) {
    UnkKiBox_l42eb58* box = static_cast<UnkKiBox_l42eb58*>(arg);
    if (part->field_0x58)
        return;
    if (part->cooldown < 0.0f) {
        // Read through a second view: the original loads the owner in each arm.
        const UnkKiWaiting_l42eb58* view = reinterpret_cast<const UnkKiWaiting_l42eb58*>(part);
        const base::math::Vector3 position = Position(view->owner);
        const base::math::Matrix44& m = Transform(view->owner);
        const base::math::Vector3 forward(m.m[2], m.m[6], m.m[10]);
        box->Extend(position + forward * part->settings->reach);
        return;
    }
    UnkActor* player = fn_7100d7c990(part->owner);
    if (!player)
        return;
    const base::math::Vector3 playerPosition = Position(player);
    UnkKiBox_l42eb58 area(Position(part->owner) + base::math::Vector3(-100.0f, -210.0f, 0.0f),
                          Position(part->owner) + base::math::Vector3(100.0f, 270.0f, 0.0f));
    const f32 speed = static_cast<UnkKiMovement_l42eb58*>(player->field_0x1f0)->speed;
    const f32 facing = Transform(player).m[2];
    base::math::Vector3 front = playerPosition;
    if (speed > 0.0f) {
        front.x = facing * 450.0f + front.x;
        front.y = front.y + 250.0f;
        if (IsNear(Transform(part->owner).m[2], Transform(player).m[2])) {
            const base::math::Vector3 position = Position(part->owner);
            area.Extend(base::math::Vector3(position.x + Transform(player).m[2] * -300.0f, position.y, position.z));
        }
    } else {
        front.x = facing * 100.0f + front.x;
        front.y = front.y + 250.0f;
    }
    area.Extend(front);
    const base::math::Vector3 position = Position(player);
    area.Extend(base::math::Vector3(position.x + Transform(player).m[2] * -100.0f, position.y + -127.0f, position.z));
    *box = area;
}
