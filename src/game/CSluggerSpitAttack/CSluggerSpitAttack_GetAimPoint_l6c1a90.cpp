// CSluggerSpitAttack unit: the point the spit aims at, the AI component's aim point when it has one,
// else near the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSluggerAI_l6c1a90 {
    u8 pad_0x0[0x14699];
    bool hasAimPoint;            // 0x14699
    u8 pad_0x1469a[2];
    base::math::Vector3 aimPoint;  // 0x1469c
};

struct UnkSluggerSpitAttack_l6c1a90 {
    u8 pad_0x0[8];
    UnkActor* owner;  // 0x8
};

static inline Transform* GetActorXform(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

base::math::Vector3 fn_71006c1a90(UnkSluggerSpitAttack_l6c1a90* self) {
    base::math::Vector3 result = reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c);
    UnkActor* owner = self->owner;
    UnkSluggerAI_l6c1a90* ai = static_cast<UnkSluggerAI_l6c1a90*>(owner->field_0x240);
    if (ai && ai->hasAimPoint) {
        result = ai->aimPoint;
    } else if (owner) {
        UnkActor* target = fn_7100d7c990(owner);
        if (target) {
            base::math::Vector3 pos = GetActorXform(target)->GetTranslation();
            result = pos;
            f32 y = pos.y;
            void* movement = target->field_0x208;
            void* other = target->field_0x210;
            if (movement && fn_71009e12d0(movement)) {
                if (self->owner->field_0x54 < target->field_0x54)
                    result.y = y - 50.0f;
                if (GetActorXform(target)->GetAngle().y > 0.0f)
                    result.x = pos.x + 20.0f;
                else
                    result.x = pos.x - 20.0f;
            } else if (!other) {
                result.y = y - 50.0f;
            }
        }
    }
    return result;
}
