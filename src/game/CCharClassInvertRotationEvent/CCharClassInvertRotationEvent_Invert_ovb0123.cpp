// CCharClassInvertRotationEvent's unit (tools/tu_map.py): the event negates the angles of the
// target actor's transform (+0x38, game/UnkXformNode.h), notifies the actor through its slot 0x118
// (mode 2) when the event's flag (+0xc) is set, and marks the actor's +0x3c0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkInvertRotationActor_ovb0123 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x32c];
    bool field_0x3c0;

    void vf_0x118(Transform* xform, s32* mode) {
        reinterpret_cast<void (*)(UnkInvertRotationActor_ovb0123*, Transform*, s32*)>(vtable[0x118 / 8])(this, xform,
                                                                                                    mode);
    }
};
static_assert(__builtin_offsetof(UnkInvertRotationActor_ovb0123, field_0x3c0) == 0x3c0, "layout");

struct UnkInvertRotationEvent_ovb0123 {
    u8 pad_0x0[0xc];
    bool notify;  // 0xc
};

static inline base::math::Vector3 Inverted(const base::math::Vector3& v) {
    return base::math::Vector3(-v.x, -v.y, -v.z);
}

void CCharClassInvertRotationEvent_NegateTargetActorAngle(UnkInvertRotationEvent_ovb0123* self, UnkInvertRotationActor_ovb0123** target) {
    UnkInvertRotationActor_ovb0123* actor = *target;
    if (!actor)
        return;
    // The transform reached as the end of the bytes before it: the original computes its address
    // separately for the read and for the update.
    base::math::Vector3 angle = reinterpret_cast<Transform*>(&actor->pad_0x8[0x30])->GetAngle();
    base::math::Vector3 inverted = Inverted(angle);
    bool notify = self->notify;
    Transform* xform = &actor->transform;
    xform->SetAngle(inverted);
    if (notify) {
        s32 mode = 2;
        actor->vf_0x118(xform, &mode);
    }
    actor->field_0x3c0 = true;
}
