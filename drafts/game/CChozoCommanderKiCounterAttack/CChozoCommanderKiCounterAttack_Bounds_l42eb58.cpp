// CChozoCommanderKiCounterAttack's unit: the region the counter attack covers, as a box. While it waits
// it grows the given box to the point ahead of the owner; once active it spans owner and player. Names and
// layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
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

struct UnkKiMovement_l42eb58 {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkKiBox_l42eb58 {
    f32 minX;
    f32 minY;
    f32 minZ;
    f32 maxX;
    f32 maxY;
    f32 maxZ;

    void Extend(f32 x, f32 y, f32 z) {
        minX = minX < x ? minX : x;
        minY = minY < y ? minY : y;
        minZ = minZ < z ? minZ : z;
        maxX = maxX > x ? maxX : x;
        maxY = maxY > y ? maxY : y;
        maxZ = maxZ > z ? maxZ : z;
    }
};

// The actor's position (the translation of its transform).
static inline base::math::Vector3 Position(UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline const base::math::Matrix44& Transform(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

void fn_710042eb58(UnkPart665* part, void* arg) {
    UnkKiBox_l42eb58* box = static_cast<UnkKiBox_l42eb58*>(arg);
    if (part->field_0x58)
        return;
    if (part->cooldown < 0.0f) {
        UnkActor* owner = part->owner;
        f32 x = owner->field_0x44;
        f32 y = owner->field_0x54;
        f32 z = owner->field_0x64;
        const base::math::Matrix44& m = Transform(owner);
        f32 forwardX = m.m[2];
        f32 forwardY = m.m[6];
        f32 forwardZ = m.m[10];
        f32 reach = part->settings->reach;
        box->Extend(x + forwardX * reach, y + forwardY * reach, z + forwardZ * reach);
        return;
    }
    UnkActor* player = fn_7100d7c990(part->owner);
    if (!player)
        return;
    UnkActor* owner = part->owner;
    base::math::Vector3 playerPos = Position(player);
    UnkKiBox_l42eb58 area;
    area.minX = owner->field_0x44 + -100.0f;
    area.minY = owner->field_0x54 + -210.0f;
    area.minZ = owner->field_0x64 + 0.0f;
    area.maxX = owner->field_0x44 + 100.0f;
    area.maxY = owner->field_0x54 + 270.0f;
    area.maxZ = owner->field_0x64 + 0.0f;
    f32 speed = static_cast<UnkKiMovement_l42eb58*>(player->field_0x1f0)->speed;
    f32 facing = Transform(player).m[2];
    base::math::Vector3 front = playerPos;
    if (speed > 0.0f) {
        front.x = facing * 450.0f + front.x;
        front.y = front.y + 250.0f;
        f32 ownerFacing = Transform(part->owner).m[2];
        f32 playerFacing = Transform(player).m[2];
        if (ownerFacing + 0.001f >= playerFacing && ownerFacing - 0.001f <= playerFacing) {
            UnkActor* self = part->owner;
            f32 bx = self->field_0x44;
            f32 by = self->field_0x54;
            f32 bz = self->field_0x64;
            area.Extend(bx + Transform(player).m[2] * -300.0f, by, bz);
        }
    } else {
        front.x = facing * 100.0f + front.x;
        front.y = front.y + 250.0f;
    }
    area.Extend(front.x, front.y, front.z);
    f32 bx = player->field_0x44;
    f32 by = player->field_0x54;
    f32 bz = player->field_0x64;
    area.Extend(bx + Transform(player).m[2] * -100.0f, by + -127.0f, bz);
    *box = area;
}
