// CEmmyWaveMovementComponent's unit (tools/tu_map.py unit 796): fn_71005026d0 sets the wave size (+0x5dc)
// when it changes (or when bit 0 of `mode` forces it): the collision object named g_unk_71726ddc40 gets its
// shape resized to the size less 40 (at least 20) when the shape is of kind 2, and the effects "emywave",
// "wave" and "wavewall" of the owner's FX world (+0x280) get the size over the base size (+0x5e0) as a
// uniform scale. The parameter types are those of src/game/CEmmyWaveMovementComponent/fn_7100502628.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkSphereShape_ovb0135.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

struct UnkWorld;
struct UnkPart;

// The collision object's name.
extern base::global::CStrId g_unk_71726ddc40 __attribute__((visibility("hidden")));

struct UnkWaveCollider_ovb0136 {
    void** vtable;
    u8 pad_0x8[0x150];
    UnkSphereShape_ovb0135* shape;  // 0x158
    void vf_0x48() { reinterpret_cast<void (*)(UnkWaveCollider_ovb0136*)>(vtable[0x48 / 8])(this); }
};

static inline UnkWorld* FxWorld(UnkChargeComponent* self) {
    return self->field_0x30->field_0x280;
}

static inline void ScaleFx(UnkWorld* world, const char* name, u64 length, f32 scale) {
    if (auto* fx = reinterpret_cast<UnkFxObject_ovb0041*>(fn_7101152b90(world, StringCrc64(name, length)))) {
        base::math::Vector3 v(scale, scale, scale);
        fx->vtable->set_scale(fx, &v);
    }
}

void CEmmyWaveMovementComponent_SetSizeAndRescaleShapeAndFX(UnkChargeComponent* self, u32 mode, f32 value) {
    if (!(mode & 1) && self->field_0x5dc == value)
        return;
    self->field_0x5dc = value;
    if (auto* collision = static_cast<UnkCollisionContainer*>(self->field_0x30->field_0x2a0)) {
        auto* collider = reinterpret_cast<UnkWaveCollider_ovb0136*>(fn_71008640a4(collision, &g_unk_71726ddc40));
        if (collider) {
            UnkSphereShape_ovb0135* shape = collider->shape;
            if (shape && shape->vf_0x18() == 2) {
                f32 size = self->field_0x5dc + -40.0f;
                fn_7100d618f8(shape, !(size < 20.0f) ? size : 20.0f);
                shape->vf_0x78();
                collider->vf_0x48();
            }
        }
    }
    UnkWorld* world = FxWorld(self);
    if (!world)
        return;
    f32 scale = self->field_0x5dc / self->field_0x5e0;
    ScaleFx(world, "emywave", 7, scale);
    ScaleFx(FxWorld(self), "wave", 4, scale);
    ScaleFx(FxWorld(self), "wavewall", 8, scale);
}
