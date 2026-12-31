// CChozoWarriorXGlaiveSpinAttack's unit (tools/tu_map.py unit 715): an event handler. On a kind-1 event whose
// source carries a fixed hash, with a target (fn_7100d7c990) and a character class, the owner either goes on
// spinning (when it faces the side its target is on) or first turns: its navigation is handed a parameter block
// (kind 5) pointing back along its facing, and the turn track is sent instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/behaviortree/UnkOpt_l5a5b98.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;

// The direction the owner looks at its target from, by the side the target is on.
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_7101649850;  // target on the right
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164985c;  // target on the left

struct UnkSpinHashed_l4819c8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkSpinSourceInner_l4819c8 {
    u8 pad_0x0[0x38];
    UnkSpinHashed_l4819c8* field_0x38;
};

struct UnkSpinSource_l4819c8 {
    u8 pad_0x0[0x10];
    UnkSpinSourceInner_l4819c8* field_0x10;
};

struct UnkSpinEvent_l4819c8 {
    s32 kind;
    UnkSpinSource_l4819c8* source;  // 0x8
};

struct UnkSpinAttack_l4819c8 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// The parameter block of kind 5 (game_s2/UnkParams.h) with a direction.
struct UnkSpinParams_l4819c8 {
    void** vtable;
    UnkOpt_l5a5b98<Vector3> direction;  // 0x8
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkSpinParams_l4819c8, kind) == 0x34, "layout");

inline f32 Dot_l4819c8(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline const base::math::Matrix44* Transform_l4819c8(const UnkActor* actor) {
    return reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}

// The way a transform faces: the third column of its matrix.
inline Vector3 Forward_l4819c8(const base::math::Matrix44* transform) {
    const base::math::Matrix44& m = fn_710002614c(transform);
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

bool fn_71004819c8(UnkSpinAttack_l4819c8* self, const UnkSpinEvent_l4819c8* event) {
    if (event->kind != 1 || event->source->field_0x10->field_0x38->hash != 0xedd10d119562e460)
        return true;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !self->owner->field_0x220)
        return true;

    const Vector3 forward = Forward_l4819c8(Transform_l4819c8(self->owner));
    const Vector3 side = target->field_0x44 > self->owner->field_0x44 ? g_unk_7101649850 : g_unk_710164985c;
    if (Dot_l4819c8(forward, side) > 0.0f) {
        UnkSendAction(self->owner->field_0x220, 0xffb95702ebd47524, 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
    } else {
        if (UnkAIComponent* ai = static_cast<UnkAIComponent*>(self->owner->field_0x240)) {
            if (UnkNavigation* navigation = fn_71010fccf8(ai)) {
                UnkSpinParams_l4819c8 params;
                params.direction.value.x = 0.0f;
                params.direction.value.y = 0.0f;
                params.direction.value.z = 0.0f;
                params.direction.has = false;
                params.field_0x30 = false;
                params.field_0x20 = 0;
                params.field_0x28 = 0;
                params.vtable = g_unk_7101a25b10 + 2;
                params.field_0x39 = false;
                params.field_0x3b = false;
                params.field_0x3d = false;
                params.kind = 5;
                params.field_0x18 = 0;
                params.field_0x1c = true;
                const base::math::Matrix44& m = fn_710002614c(Transform_l4819c8(self->owner));
                params.direction.value = Vector3(-m.m[2], -m.m[6], -m.m[10]);
                params.direction.has = true;
                fn_71006f4b0c(navigation, &params, 1);
            }
        }
        UnkSendAction(self->owner->field_0x220, 0xcd64baacf1736baf, 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
    }
    return true;
}
