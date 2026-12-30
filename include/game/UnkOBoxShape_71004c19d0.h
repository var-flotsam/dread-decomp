#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/Vector3.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "types.h"

// A box of the given size, centred on the origin and turned by `angle`.
static inline UnkCooldownXBossAttackBox OBox_71004c19d0(f32 length, f32 width, f32 angle) {
    return {{{0.0f, 0.0f}, {cosf(angle), sinf(angle)}, {-sinf(angle), cosf(angle)}, {length, width}, angle, 0.0f}};
}

// A game::logic::collision::CShape by its virtual functions; slot 0x18 gives 0x40 for the box.
struct UnkShape_71004c19d0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70(const base::math::Vector3* center);
    virtual void vf_0x78();
    virtual void vf_0x80();
    u8 pad_0x8[0xa0];
};

// The box shape (game::logic::collision::COBoxShape2D).
struct UnkOBoxShape_71004c19d0 : UnkShape_71004c19d0 {
    UnkCooldownXBossAttackBox box;  // 0xa8

    void SetBox(const UnkCooldownXBossAttackBox& new_box) {
        box = new_box;
        vf_0x80();
    }
};
static_assert(__builtin_offsetof(UnkOBoxShape_71004c19d0, box) == 0xa8, "UnkOBoxShape_71004c19d0 layout");

// The shape when it is a box.
static inline UnkOBoxShape_71004c19d0* AsBox(UnkShape_71004c19d0* shape) {
    return shape && shape->vf_0x18() == 0x40 ? static_cast<UnkOBoxShape_71004c19d0*>(shape) : nullptr;
}
