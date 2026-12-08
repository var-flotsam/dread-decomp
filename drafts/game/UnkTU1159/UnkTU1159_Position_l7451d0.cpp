// Unit 1159 (no name hint). fn_71007451d0: an element's position step: steps its motion (+0x78), then
// writes its position (+0x2c) plus offset (+0xac), scaled and moved by its parent unless the mode at
// +0xd8 is 1, into its render record. Names and layouts are placeholders.
#include "game/UnkBBElement_b218.h"
#include "game/UnkVec3_1161_b42.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkBBMotion_1159_l7451d0;

// The element's members the position step reads.
struct UnkBBElementPos_1159_l7451d0 {
    u8 pad_0x0[0x10];
    UnkBBElementParent_b218* parent;  // 0x10
    UnkBBElementRender_b218* render;  // 0x18
    u8 pad_0x20[0xc];
    f32 pos[3];  // 0x2c
    u8 pad_0x38[0x20];
    UnkBBElementNamed_b218* named;  // 0x58
    f32 motion_param;               // 0x60
    u8 pad_0x64[0x14];
    u8 motion[0x34];  // 0x78
    f32 offset[3];    // 0xac
    u8 pad_0xb8[0x20];
    s32 mode;  // 0xd8
};
static_assert(__builtin_offsetof(UnkBBElementPos_1159_l7451d0, motion) == 0x78, "layout");
static_assert(__builtin_offsetof(UnkBBElementPos_1159_l7451d0, mode) == 0xd8, "layout");

struct UnkBBParentScale_1159_l7451d0 {
    u8 pad_0x0[0x28];
    f32 scale;  // 0x28
};

void fn_7100745830(UnkBBMotion_1159_l7451d0* motion, UnkBBElementNamed_b218* named, f32 dt, f32 param);

// Defined in src/game/UnkUnit1161/UnkUnit1161_b42.cpp.
struct UnkPoint_1161_b42;
UnkVec3_1161_b42 GetPositionPlusParentTranslationAndOffset(const UnkPoint_1161_b42* self);

// The world position: own position plus offset, scaled and moved by the parent unless the mode is 1.
static inline base::math::Vector3 WorldPosition(const UnkBBElementPos_1159_l7451d0* self) {
    if (self->mode == 1) {
        return base::math::Vector3(self->pos[0] + self->offset[0], self->pos[1] + self->offset[1], self->pos[2] + self->offset[2]);
    }
    if (self->parent) {
        UnkVec3_1161_b42 base = GetPositionPlusParentTranslationAndOffset(reinterpret_cast<const UnkPoint_1161_b42*>(self->parent));
        f32 x = self->pos[0] + self->offset[0];
        f32 y = self->pos[1] + self->offset[1];
        f32 z = self->pos[2] + self->offset[2];
        f32 s = reinterpret_cast<const UnkBBParentScale_1159_l7451d0*>(self->parent)->scale;
        return base::math::Vector3(base.x + x * s, y * s + base.y, z * s + base.z);
    }
    f32 x = self->pos[0], y = self->pos[1], z = self->pos[2];
    return base::math::Vector3(x + self->offset[0], y + self->offset[1], z + self->offset[2]);
}

void fn_71007451d0(UnkBBElement_b218* element, f32 dt) {
    UnkBBElementPos_1159_l7451d0* self = reinterpret_cast<UnkBBElementPos_1159_l7451d0*>(element);
    fn_7100745830(reinterpret_cast<UnkBBMotion_1159_l7451d0*>(self->motion), self->named, dt, self->motion_param);
    base::math::Vector3 pos = WorldPosition(self);
    UnkBBElementRender_b218* render = self->render;
    render->pos[0] = pos.x;
    render->pos[1] = pos.y;
    render->pos[2] = pos.z;
}
