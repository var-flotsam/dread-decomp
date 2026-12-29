// CCollisionComponent unit (tools/tu_map.py unit 1319): decides a contact between two colliders: 1
// when either collider's actor ignores the other by its collision-mask track and the other does not
// collide against ignored colliders, else the result of the component's filter lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCollisionComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkObjectArray_7100865d38.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkCollider_l865d38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    u8 unk_0x8[0x8];
    ReflectedObject* component;  // 0x10
};

struct UnkColliderRef_l865d38 {
    u8 unk_0x0[0x10];
    UnkCollider_l865d38* collider;  // 0x10
};

struct UnkCollisionPair_l865d38 {
    u8 unk_0x0[0x10];
    UnkColliderRef_l865d38* first;   // 0x10
    UnkColliderRef_l865d38* second;  // 0x18
};

struct UnkCollisionActor_l865d38 {
    u8 unk_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkCollisionComponentView_l865d38 {
    u8 unk_0x0[0x30];
    UnkCollisionActor_l865d38* owner;  // 0x30
};

// The record of a CCharClassIgnoreCollisionMaskTrack.
struct UnkIgnoreMaskTrack_l865d38 {
    u8 unk_0x0[0x28];
    u32 mask;    // 0x28
    u32 except;  // 0x2c
};

struct UnkCollisionFilters_l865d38 {
    u8 unk_0x0[0xd8];
    UnkObjectArray_7100865d38* lists;  // 0xd8
    u8 unk_0xe0[0x8];
    u32 listCount;  // 0xe8
};

static inline bool IsCollisionComponent(ReflectedObject* component) {
    const CType* type = component->refl_GetDynamicClass();
    fn_710085fc44();
    return fn_710009d50c(type, &g_unk_7172728bf0);
}

static inline UnkAnimationComponent* Animation(ReflectedObject* component) {
    return reinterpret_cast<UnkCollisionComponentView_l865d38*>(component)->owner->animation;
}

// Whether `self`'s actor ignores `other` by its collision-mask track.
static inline bool Ignores(UnkCollider_l865d38* self, UnkCollider_l865d38* other) {
    ReflectedObject* component = self->component;
    if (!component || !IsCollisionComponent(component))
        return false;
    UnkAnimationComponent* animation = Animation(component);
    if (!animation)
        return false;
    UnkTrackQuery query = {fn_7100c291f8(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    UnkIgnoreMaskTrack_l865d38* track = reinterpret_cast<UnkIgnoreMaskTrack_l865d38*>(query.result);
    if (!track)
        return false;
    u32 mask = track->mask;
    u32 except = track->except;
    return (other->vf_0x58() & mask) && !(other->vf_0x58() & except);
}

// Whether `collider`'s actor collides against colliders that ignore it.
static inline bool CollidesAgainstIgnored(UnkCollider_l865d38* collider) {
    ReflectedObject* component = collider->component;
    if (!component || !IsCollisionComponent(component))
        return false;
    UnkAnimationComponent* animation = Animation(component);
    return !animation || fn_710117b348(animation, fn_7100bf88b8());
}

// Whether either collider of the pair ignores the other while the other does not collide against
// ignored colliders.
static inline bool IgnoredContact(UnkCollisionPair_l865d38* pair) {
    if (pair) {
        UnkCollider_l865d38* a = pair->second ? pair->second->collider : nullptr;
        UnkCollider_l865d38* b = pair->first ? pair->first->collider : nullptr;
        if (a && b) {
            if (Ignores(a, b) && !CollidesAgainstIgnored(b))
                return true;
            if (Ignores(b, a) && !CollidesAgainstIgnored(a))
                return true;
        }
    }
    return false;
}

u32 fn_7100865d38(UnkCollisionFilters_l865d38* self, UnkCollisionPair_l865d38* pair) {
    if (IgnoredContact(pair))
        return 1;
    u32 result = 0;
    for (UnkObjectArray_7100865d38* list = self->lists; list != self->lists + self->listCount; ++list) {
        UnkObjectArray_7100865d38 filters = *list;
        for (UnkObject_7100865d38** filter = filters.begin(); filter != filters.end(); ++filter) {
            result = (*filter)->vf_0x0(pair);
            if (result == 1)
                break;
        }
    }
    return result;
}

// The same decision through the filters' second check (vf_0x8).
u32 fn_7100866034(UnkCollisionFilters_l865d38* self, UnkCollisionPair_l865d38* pair) {
    if (IgnoredContact(pair))
        return 1;
    u32 result = 0;
    for (UnkObjectArray_7100865d38* list = self->lists; list != self->lists + self->listCount; ++list) {
        UnkObjectArray_7100865d38 filters = *list;
        for (UnkObject_7100865d38** filter = filters.begin(); filter != filters.end(); ++filter) {
            result = (*filter)->vf_0x8(pair);
            if (result == 1)
                break;
        }
    }
    return result;
}
