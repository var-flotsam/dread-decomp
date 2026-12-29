#pragma once

// The members of the reflected CCooldownXBossAttack, whose generated class only has padding there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
#include "reflected/CAttack.h"
#include "types.h"

struct UnkCooldownAttackDef_ovb0118;

struct UnkCooldownXBossAttackBox : base::spatial::COBox2D {
    UnkCooldownXBossAttackBox& operator=(const UnkCooldownXBossAttackBox& other) {
        center.x = other.center.x;
        center.y = other.center.y;
        axis_x.x = other.axis_x.x;
        axis_x.y = other.axis_x.y;
        axis_y.x = other.axis_y.x;
        axis_y.y = other.axis_y.y;
        size.x = other.size.x;
        size.y = other.size.y;
        angle = other.angle;
        offset = other.offset;
        return *this;
    }
};

struct UnkCooldownXBossAttackData : CAttack {
    ~UnkCooldownXBossAttackData() override;
    UnkCooldownAttackDef_ovb0118* def;  // 0x28
    UnkCooldownXBossAttackBox field_0x30;
    void* field_0x58;
    bool active;  // 0x60
};
static_assert(sizeof(UnkCooldownXBossAttackData) == 0x68, "UnkCooldownXBossAttackData size");
