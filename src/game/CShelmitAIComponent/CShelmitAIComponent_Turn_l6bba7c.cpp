// CShelmitAIComponent's unit: turns towards a target. Remembers the target, takes the angle between the
// owner's facing and the direction to it (both positions from their models' root node when there is one),
// plays the left or right turn action and passes the angle on in degrees.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

// The two turn actions.
__attribute__((visibility("hidden"))) extern const u64 g_unk_7101647930;
__attribute__((visibility("hidden"))) extern const u64 g_unk_71016478f8;
// The property the turn angle is written to.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727071a0;

struct UnkShelmitTurnAI_l6bba7c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x14788 - 0x38];
    WeakHandle* target;  // 0x14788
    u32 field_0x14790;
};

static inline Transform* Xform(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline f32 Length(const Vector3& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline Vector3 Normalized(const Vector3& v) {
    f32 inv = 1.0f / (Length(v) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

// Where an actor is: its model's root node when it has one (whose matrix is read into `node`), otherwise
// its own translation.
static inline Vector3 Position(UnkActor* actor, Matrix44* node) {
    Vector3 pos = Xform(actor)->GetTranslation();
    base::math::CopyMatrix(node, g_unk_7101a1a680);
    u64 key;
    if (UnkEntity* entity = static_cast<UnkEntity*>(actor->field_0x228)) {
        key = GameManagerIdTable().field_0xd58.data->Key();
        if (fn_71011735e8(entity, &key, node, 0))
            return Vector3(node->m[3], node->m[7], node->m[11]);
    }
    return pos;
}

void fn_71006bba7c(UnkShelmitTurnAI_l6bba7c* self, UnkWeakTarget* target) {
    self->field_0x14790 = 0;
    AssignRef(&self->target, fn_7100d78378(target));

    UnkActor* owner = self->owner;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    UnkActor* other = fn_7100d7c990(owner);
    if (!animation || !other)
        return;

    Matrix44 node;
    Vector3 to = Position(other, &node);
    Vector3 from = Position(self->owner, &node);
    Vector3 dir = Normalized(Vector3(to.x - from.x, to.y - from.y, to.z - from.z));
    f32 heading = atan2f(dir.y, dir.x);
    f32 facing = atan2f(Xform(self->owner)->GetMatrix().m[5], Xform(self->owner)->GetMatrix().m[1]);
    f32 angle = heading - facing;
    if (Xform(self->owner)->GetAngle().y < 0.0f)
        angle = -angle;

    UnkSendAction(animation, !(angle <= 0.0f) ? g_unk_7101647930 : g_unk_71016478f8, 0xf4061ff25a2163d6, 1,
                  base::global::timeline::AllLayers().bits);
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_71727071a0,
                  angle * 180.0f / 3.141592653589793);
}
