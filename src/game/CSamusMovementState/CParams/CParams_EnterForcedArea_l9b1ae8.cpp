// CSamusMovementState's unit (1468): on entering, moves the owner's shape bounds by the animation's root motion and
// switches on the first enabled CForcedMovementAreaComponent they overlap, then listens to the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationLink.h"
#include "game/UnkBvhBox.h"
#include "game/UnkColliderBounds.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::reflection::ReflectedObject;

struct UnkForcedAreaBounds_ovb0124;
struct UnkAreaBox_ovb0124;
bool fn_71007ecc08(UnkForcedAreaBounds_ovb0124* self, const UnkAreaBox_ovb0124* box);
CRntVector<WeakHandle*>* fn_71007ecbf0();
void fn_71007e9a18(UnkWeakTarget* self, bool enable);
void fn_71009b3030();

struct UnkSamusStateOwner_l9b1ae8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x188];
    UnkFlagged* movement;  // 0x200
    u8 pad_0x208[0x18];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x88];
    void* body;  // 0x2b0
};

struct UnkSamusState_l9b1ae8 {
    u8 pad_0x0[0x30];
    UnkSamusStateOwner_l9b1ae8* owner;  // 0x30
    u8 pad_0x38[0x128];
    WeakHandle* area;  // 0x160
    UnkAnimationLink link;  // 0x168
};
static_assert(__builtin_offsetof(UnkSamusState_l9b1ae8, link.ref) == 0x180, "UnkSamusState_l9b1ae8 layout");

static inline UnkWeakTarget* Target(WeakHandle* handle) { return handle ? handle->target : nullptr; }

struct UnkSlideState_ovb0004;

// The second argument (the event) is not read.
void fn_71009b1ae8(UnkSlideState_ovb0004* state, const u64*) {
    auto* self = reinterpret_cast<UnkSamusState_l9b1ae8*>(state);
    if (void* body = self->owner->body)
        fn_7100352b14(body, nullptr, 1);

    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    fn_7101179d08(self->owner->animation, &motion, &g_unk_717270ec40);
    base::math::Matrix44 world = fn_71000127c8(fn_710002614c(&self->owner->xform),
                                      fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(&motion)));
    f32 x = world.m[3];
    f32 y = world.m[7];

    auto* shape = reinterpret_cast<UnkCollider*>(fn_7100976588(self->owner->movement));
    if (!shape)
        return;
    // The shape's bounds, centred on the moved position.
    const UnkCollider& bounds = UnkColliderWithBounds(shape);
    f32 min_x = bounds.minX, min_y = bounds.minY, max_x = bounds.maxX, max_y = bounds.maxY;
    f32 dx = x - (min_x + max_x) * 0.5f;
    f32 dy = y - (min_y + max_y) * 0.5f;
    UnkBvhBox box;
    box.minX = min_x + dx;
    box.minY = min_y + dy;
    box.maxX = max_x + dx;
    box.maxY = max_y + dy;

    CRntVector<WeakHandle*>* areas = fn_71007ecbf0();
    WeakHandle** end = areas->data + areas->count;
    for (WeakHandle** it = areas->data; it != end; ++it) {
        UnkWeakTarget* area = Target(*it);
        if (!area || !fn_710009d50c(reinterpret_cast<ReflectedObject*>(area)->refl_GetDynamicClass(), fn_71007e8fb0()))
            continue;
        if (!fn_710024fbc8(Target(*it)) ||
            !fn_71007ecc08(reinterpret_cast<UnkForcedAreaBounds_ovb0124*>(area),
                            reinterpret_cast<const UnkAreaBox_ovb0124*>(&box)))
            continue;

        fn_71007e9a18(area, true);
        AssignRef(&self->area, GetWeakHandle(area));

        if (UnkWeakTarget* animation = reinterpret_cast<UnkWeakTarget*>(self->owner->animation)) {
            self->link.context = self;
            self->link.callback = fn_71009b3030;
            self->link.Attach(animation);
        }
        return;
    }
}
