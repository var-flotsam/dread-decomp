// CModelUpdaterComponent's unit: moves the model with its owner for a frame. The place is the mover's (+0x238 of the
// owner) or the owner's own, turned round when asked, moved by the wobble and by the component's offsets; a slot may
// change it, then the model takes it and animates.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CActorComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU127.h"
#include "game/UnkTU58.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkWobble_l172f40;
struct UnkUnit32Object_b65a1;
struct UnkModelUpdater_l1729b4;
struct UnkAnimationComponent;

struct UnkModelUpdater_l1732a8;
void fn_71011732a8(UnkModelUpdater_l1732a8* self, f32 dt);
void fn_71011727e8(UnkModelUpdater_l1729b4* self);
void fn_7101172f40(UnkWobble_l172f40* self, f32 dt);
void fn_7100025cf0(UnkUnit32Object_b65a1* self, bool flag);
bool fn_710117ac88(UnkAnimationComponent* self);

struct UnkMover_l1729b4 {
    u8 pad_0x0[0x40];
    Vector3 position;  // 0x40
    Vector3 angle;     // 0x4c
};

struct UnkOwner_l1729b4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x10];
    UnkMover_l1729b4* mover;  // 0x238
};
static_assert(__builtin_offsetof(UnkOwner_l1729b4, animation) == 0x220, "");

struct UnkModel_l1729b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual UnkUnit32Object_b65a1* vf_0x20();
    u8 pad_0x8[0x110];
    bool field_0x118;
    u8 pad_0x119[0x17];
    bool field_0x130;
};
static_assert(__builtin_offsetof(UnkModel_l1729b4, field_0x130) == 0x130, "");

struct UnkAttachment_l1729b4 {
    u8 pad_0x0[0x10];
    void* target;  // 0x10
};

struct UnkModelUpdater_l1729b4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l1729b4* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkModel_l1729b4* model;  // 0x50
    u8 pad_0x58[0xc];
    f32 last_update;  // 0x64
    bool changed;     // 0x68
    u8 pad_0x69[0x7];
    u8 wobble[0x38];      // 0x70
    f32 wobble_duration;  // 0xa8
    u8 pad_0xac[0x40];
    Vector3 wobble_offset;  // 0xec
    u8 pad_0xf8[0x8];
    Vector3 offset;        // 0x100
    Vector3 angle_offset;  // 0x10c
    bool turned;           // 0x118
    u8 pad_0x119[0x37];
    UnkAttachment_l1729b4* attachment;  // 0x150

    // Slot 0x170: may change the place before the model takes it.
    void AdjustPlace(Vector3* position, Vector3* angle) {
        typedef void (*Fn)(UnkModelUpdater_l1729b4*, Vector3*, Vector3*);
        reinterpret_cast<Fn>(vtable[0x170 / 8])(this, position, angle);
    }
};
static_assert(__builtin_offsetof(UnkModelUpdater_l1729b4, wobble_offset) == 0xec, "");
static_assert(__builtin_offsetof(UnkModelUpdater_l1729b4, attachment) == 0x150, "");

// Moves `to` by `v`.
static inline void Add_l1729b4(Vector3& to, const Vector3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

void fn_71011729b4(UnkModelUpdater_l1729b4* self, f32 dt, bool changed) {
    fn_71011732a8(reinterpret_cast<UnkModelUpdater_l1732a8*>(self), dt);
    fn_71011727e8(self);
    Vector3 position(0.0f, 0.0f, 0.0f);
    Vector3 angle(0.0f, 0.0f, 0.0f);
    if (!self->model)
        return;

    if (self->attachment && self->attachment->target) {
        position = Vector3(0.0f, 0.0f, 0.0f);
        angle = Vector3(0.0f, 0.0f, 0.0f);
    } else {
        UnkOwner_l1729b4* owner = self->owner;
        UnkMover_l1729b4* mover = owner->mover;
        if (mover && fn_710024fbc8(mover)) {
            position = mover->position;
            angle = mover->angle;
        } else if (owner) {
            position = owner->xform.GetTranslation();
            angle = owner->xform.GetAngle();
        }
        if (self->turned)
            angle.y = (f32)(owner->xform.GetAngle().y - 3.141592653589793);
    }

    if (self->wobble_duration > 0.0f) {
        fn_7101172f40(reinterpret_cast<UnkWobble_l172f40*>(self->wobble), dt);
        Add_l1729b4(position, self->wobble_offset);
    }
    Add_l1729b4(position, self->offset);
    Add_l1729b4(angle, self->angle_offset);
    self->AdjustPlace(&position, &angle);

    fn_7100025cf0(self->model->vf_0x20(), false);
    fn_7100143578(reinterpret_cast<UnkModel_ovb0032*>(self->model), &position);
    fn_71001435b4(reinterpret_cast<UnkModel_ovb0032*>(self->model), &angle);
    if (UnkAnimationComponent* animation = self->owner->animation)
        changed = fn_710117ac88(animation) || changed;
    fn_7100143618(reinterpret_cast<UnkAnimEffect*>(self->model), changed, dt);
    fn_7100025cf0(self->model->vf_0x20(), true);
    if (self->model->field_0x130) {
        self->changed = false;
    } else {
        changed = self->model->field_0x118 || changed;
        self->changed = changed;
        if (changed)
            self->last_update = fn_7100080eac(g_unk_7101d47328);
    }
}
