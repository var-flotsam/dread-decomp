// CSamusMovementState's unit (1468): on entering, moves the owner's shape bounds by the animation's root motion and
// switches on the first enabled CForcedMovementAreaComponent they overlap, then listens to the animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::reflection::ReflectedObject;

// As src/game/CForcedMovementAreaComponent/CForcedMovementAreaComponent_Area_ovb0124.cpp declares them.
struct UnkAreaBox_ovb0124 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

// A collider whose bounds (+0x40) are refreshed through slot 0x98 while its flag at +0x60 is set.
struct UnkAreaCollider_ovb0124 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkAreaBox_ovb0124 bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    const UnkAreaBox_ovb0124& Bounds() {
        if (dirty)
            reinterpret_cast<void (*)(UnkAreaCollider_ovb0124*)>(vtable[0x98 / 8])(this);
        return bounds;
    }
};

struct UnkForcedAreaBounds_ovb0124;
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

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkSamusStateLink_l9b1ae8 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    // Stops listening to the animation the handle points at, and drops the handle.
    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        fn_7100316018(animation, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

struct UnkSamusState_l9b1ae8 {
    u8 pad_0x0[0x30];
    UnkSamusStateOwner_l9b1ae8* owner;  // 0x30
    u8 pad_0x38[0x128];
    WeakHandle* area;  // 0x160
    UnkSamusStateLink_l9b1ae8 link;  // 0x168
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

    auto* shape = reinterpret_cast<UnkAreaCollider_ovb0124*>(fn_7100976588(self->owner->movement));
    if (!shape)
        return;
    // The shape's bounds, centred on the moved position.
    const UnkAreaBox_ovb0124& bounds = shape->Bounds();
    f32 min_x = bounds.min_x, min_y = bounds.min_y, max_x = bounds.max_x, max_y = bounds.max_y;
    f32 dx = x - (min_x + max_x) * 0.5f;
    f32 dy = y - (min_y + max_y) * 0.5f;
    UnkAreaBox_ovb0124 box;
    box.min_x = min_x + dx;
    box.min_y = min_y + dy;
    box.max_x = max_x + dx;
    box.max_y = max_y + dy;

    CRntVector<WeakHandle*>* areas = fn_71007ecbf0();
    WeakHandle** end = areas->data + areas->count;
    for (WeakHandle** it = areas->data; it != end; ++it) {
        UnkWeakTarget* area = Target(*it);
        if (!area || !fn_710009d50c(reinterpret_cast<ReflectedObject*>(area)->refl_GetDynamicClass(), fn_71007e8fb0()))
            continue;
        if (!fn_710024fbc8(Target(*it)) ||
            !fn_71007ecc08(reinterpret_cast<UnkForcedAreaBounds_ovb0124*>(area), &box))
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
