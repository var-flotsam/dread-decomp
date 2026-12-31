// CSamusMagnetGloveMovementState::CParams's unit (tools/tu_map.py unit 1466): the state's update. The
// tracked actor's move since the last update (+0x1f8), flattened to two components (fn_710007b430), is added
// to the two offsets at +0x1d0 and +0x1d8; after the step (fn_71009ab50c) the position is kept for next time,
// and when the owner's animation entry for one key changed, fn_710083daa4 runs on the owner's +0x2a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

void fn_710083daa4(void* self);

struct UnkMagnetGloveOwner_l9ab3e8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    void* field_0x2a8;  // 0x2a8
};

struct UnkMagnetGloveTarget_l9ab3e8 {
    u8 pad_0x0[0x10];
    UnkActor* tracked;  // 0x10
};

struct UnkMagnetGloveState_l9ab3e8 {
    u8 pad_0x0[0x30];
    UnkMagnetGloveOwner_l9ab3e8* owner;  // 0x30
    u8 pad_0x38[0x198];
    CVector2D offset;      // 0x1d0
    CVector2D offset2;     // 0x1d8
    u8 pad_0x1e0[0x8];
    UnkMagnetGloveTarget_l9ab3e8* target;  // 0x1e8
    u8 pad_0x1f0[0x8];
    Vector3 last;  // 0x1f8
};
static_assert(__builtin_offsetof(UnkMagnetGloveState_l9ab3e8, last) == 0x1f8, "layout");

void fn_71009ab50c(UnkMagnetGloveState_l9ab3e8* self, void* arg);

static const u64 kAnimationKey = 0xf4061ff25a2163d6;

static inline CVector2D& operator+=(CVector2D& a, const CVector2D& b) {
    a.x += b.x;
    a.y += b.y;
    return a;
}

void fn_71009ab3e8(UnkMagnetGloveState_l9ab3e8* self, void* arg) {
    void* before = fn_7101177d2c(self->owner->animation, kAnimationKey);
    const Vector3 pos = reinterpret_cast<const Transform*>(self->target->tracked->field_0x38)->GetTranslation();
    const Vector3 delta = pos - self->last;
    CVector2D move;
    fn_710007b430(&move, reinterpret_cast<const CVector3D*>(&delta));
    self->offset += move;
    self->offset2 += move;
    fn_71009ab50c(self, arg);
    self->last = pos;
    if (before != fn_7101177d2c(self->owner->animation, kAnimationKey))
        fn_710083daa4(self->owner->field_0x2a8);
}
