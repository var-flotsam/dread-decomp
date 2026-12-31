// UnkTU1501 (CSamusMovement): whether a floor at 45 degrees (or any, when the last floor was) fails to hold her:
// it is a polygon collection's, and its collider ignores slope support or the slope, measured both ways along
// the polygon, is less than 100.001 wide. Not in state 3, nor with a grapple or ignore-45 track, nor in the player state
// that fn_7100df5874 tells.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCharClassCollision_ovb0107.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkQueryTag_b50.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkPlayer;

inline base::math::CVector2D Negated(const base::math::CVector2D& v) {
    return {-v.x, -v.y};
}

// The point seen in the plane of the wall.
struct UnkWallPoint_l9e6684 : base::math::CVector2D {
    explicit UnkWallPoint_l9e6684(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkMoveState_l9e6684 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkActor_l9e6684 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* anim;
};

struct UnkSamusMovement_l9e6684 {
    u8 pad_0x0[0x30];
    UnkActor_l9e6684* actor;
    u8 pad_0x38[0x138];
    bool field_0x170;
    u8 pad_0x171[0x2b97];
    UnkMoveState_l9e6684* state;
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9e6684, state) == 0x2d08, "layout");

struct UnkCollisionComponent_l9e6684 {
    virtual const base::reflection::CType* GetType();
    u8 pad_0x8[0x8];
    UnkCharClassCollision_ovb0107* charClass;
};

struct UnkCollection_l9e6684 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual s32 GetKind();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 polygons;
};

struct UnkTransform_l9e6684 {
    f32 m[3][4];
};

struct UnkCollider_l9e6684 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual void vf_3();
    virtual void vf_4();
    virtual void vf_5();
    virtual void vf_6();
    virtual void vf_7();
    virtual void vf_8();
    virtual void vf_9();
    virtual void vf_10();
    virtual void vf_11();
    virtual void vf_12();
    virtual void vf_13();
    virtual const UnkTransform_l9e6684* GetTransform();
    u8 pad_0x8[0x8];
    UnkCollisionComponent_l9e6684* component;
    u8 pad_0x18[0x140];
    UnkCollection_l9e6684* collection;
};
static_assert(__builtin_offsetof(UnkCollider_l9e6684, collection) == 0x158, "layout");

struct UnkContactOwner_l9e6684 {
    u8 pad_0x0[0x10];
    UnkCollider_l9e6684* collider;
};

struct UnkContact_l9e6684 {
    UnkContactOwner_l9e6684* owner;
    u8 pad_0x8[0x8];
    u32 polygon;
    base::math::CVector3D point;
    u8 pad_0x20[0xc];
    base::math::CVector3D normal;
};
static_assert(__builtin_offsetof(UnkContact_l9e6684, normal) == 0x2c, "layout");

bool fn_71009e6684(UnkSamusMovement_l9e6684* self, UnkQueryTag_b50 unused, const UnkContact_l9e6684* contact) {
    if (self->state && self->state->kind == 3)
        return false;
    if (UnkAnimationComponent* anim = self->actor->anim) {
        if (fn_710117b348(anim, fn_7100d001f8()))
            return false;
    }
    if (fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
        return false;
    if (fn_710117b348(self->actor->anim, fn_7100c2d0cc()))
        return false;

    if (!self->field_0x170) {
        const f32 kQuarterPi = 0.7853982f;
        const base::math::CVector3D& n = contact->normal;
        f32 angle = acosf(n.x * 0.0f + n.y + n.z * 0.0f);
        f32 low = angle - 0.001f;
        f32 high = angle + 0.001f;
        if (!(high >= kQuarterPi && low <= kQuarterPi))
            return false;
    }

    UnkCollection_l9e6684* collection = contact->owner->collider->collection;
    if (!collection || collection->GetKind() != 0x10)
        return false;

    if (UnkCollisionComponent_l9e6684* component = contact->owner->collider->component) {
        if (fn_710009d50c(component->GetType(), fn_710085fc44())) {
            if (UnkCharClassCollision_ovb0107* charClass = component->charClass) {
                if (fn_710009d50c(charClass->refl_GetDynamicClass(), fn_710079a218()) &&
                    charClass->bShouldIgnoreSlopeSupport)
                    return true;
            }
        }
    }

    f32 nx = contact->normal.x;
    f32 sign = (f32)((nx > 0.0f) - (nx < 0.0f));
    base::math::CVector2D dir = {sign, sign * 0.0f};

    const UnkTransform_l9e6684* t = contact->owner->collider->GetTransform();
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(base::math::Vector3(t->m[0][3], t->m[1][3], t->m[2][3]));

    UnkStruct_0x48* polygon = ResolveHandleToPoolSlot(&collection->polygons, contact->polygon);
    UnkProbePoint_l9e6684 ahead = fn_71001182bc(polygon, 0.1f, UnkWallPoint_l9e6684(contact->point), dir, xf);

    polygon = ResolveHandleToPoolSlot(&collection->polygons, contact->polygon);
    UnkProbePoint_l9e6684 behind =
        fn_71001182bc(polygon, 0.1f, UnkWallPoint_l9e6684(contact->point), Negated(dir), xf);

    return fabsf(behind.x - ahead.x) < 100.001f;
}
