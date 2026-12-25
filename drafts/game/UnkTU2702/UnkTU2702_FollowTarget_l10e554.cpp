// Unit 2702: keeps the component's point on the owner (or on a named shape of it) and, while following,
// moves the owner towards its target, blending from the remembered point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkMatrix44Words.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkAIFollowAnchor_l10e554 {
    u8 pad_0x0[0x458];
    base::global::CStrId shape;  // 0x458
    base::math::Vector3 offset;  // 0x460
};

struct UnkAIFollowOwner_l10e554 : UnkActor {
    u8 pad_0x380[0x30];
    bool field_0x3b0;
};
static_assert(__builtin_offsetof(UnkAIFollowOwner_l10e554, field_0x3b0) == 0x3b0, "layout");

struct UnkAIFollow_l10e554;
struct UnkAIFollowVtbl_l10e554 {
    u8 pad_0x0[0x420];
    bool (*vf_0x420)(UnkAIFollow_l10e554* self);
};

struct UnkAIFollow_l10e554 {
    UnkAIFollowVtbl_l10e554* vtable;
    u8 pad_0x8[0x28];
    UnkAIFollowOwner_l10e554* owner;  // 0x30
    u8 pad_0x38[0x15b8 - 0x38];
    base::math::Vector3 last;  // 0x15b8
    base::math::Vector3 pos;   // 0x15c4
    u8 pad_0x15d0[0x40];
    UnkAIFollowAnchor_l10e554* anchor;  // 0x1610
    u8 pad_0x1618[0x14668 - 0x1618];
    f32 time;  // 0x14668
};
static_assert(__builtin_offsetof(UnkAIFollow_l10e554, anchor) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkAIFollow_l10e554, time) == 0x14668, "layout");

struct UnkStartSelf_i;

template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

// The actor's position (the translation column of its transform).
static inline base::math::Vector3 Position(UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline bool IsNearZero(f32 v) {
    return v + 0.001f >= 0.0f && v - 0.001f <= 0.0f;
}

static inline void SetPosition(UnkAIFollowOwner_l10e554* owner, const base::math::Vector3& pos) {
    base::math::Vector3 p = pos;
    owner->field_0x44 = p.x;
    owner->field_0x54 = p.y;
    owner->field_0x64 = p.z;
    owner->field_0x3b0 = true;
}


static inline base::math::Vector3 Blend(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    return to * t + from * (1.0f - t);
}

void fn_710110e554(UnkStartSelf_i* component) {
    UnkAIFollow_l10e554* self = reinterpret_cast<UnkAIFollow_l10e554*>(component);
    self->pos = Position(self->owner);
    if (UnkEntity* model = static_cast<UnkEntity*>(self->owner->field_0x228)) {
        if (self->anchor->shape.data != &g_string_pool->empty) {
            base::math::Matrix44 frame = {};
            frame.m[15] = 1.0f;
            frame.m[10] = 1.0f;
            frame.m[5] = 1.0f;
            frame.m[0] = 1.0f;
            bool found;
            {
                u64 key = self->anchor->shape.data->Key();
                found = fn_71011735e8(model, &key, &frame, 0);
            }
            if (found) {
                self->pos = base::math::Vector3(frame.m[3], frame.m[7], frame.m[11]);
                base::math::Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
                    reinterpret_cast<const UnkMat4f*>(AddressOf(
                        CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&frame)))),
                    &self->anchor->offset);
                self->pos.x = offset.x + self->pos.x;
                self->pos.y = offset.y + self->pos.y;
                self->pos.z = offset.z + self->pos.z;
            }
        }
    }

    if (IsNearZero(self->last.x) && IsNearZero(self->last.y) && IsNearZero(self->last.z))
        self->last = self->pos;

    if (!self->vtable->vf_0x420(self))
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return;
    UnkAIFollowOwner_l10e554* owner = self->owner;
    const base::math::Vector3 delta = Position(owner) - self->pos;
    f32 t = self->time / 0.8f;
    t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
    self->pos = Blend(self->last, Position(target), t);
    SetPosition(owner, delta + self->pos);
}
