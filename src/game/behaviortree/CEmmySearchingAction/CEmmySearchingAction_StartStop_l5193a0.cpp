// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): decides what the E.M.M.I. does at the
// start of a search: plays its stop-and-search animation and listens to it, waits for the movement, or goes
// straight on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassSmartLinkWithStopAndSearchTrack.h"
#include "reflected/CEmmyConfiguration.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkCharClassEmmyAI_l5193a0 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkCharClassEmmyAI_l5193a0*)>(vtable[0])(this);
    }
    const CEmmyConfiguration* Configuration() {
        return reinterpret_cast<const CEmmyConfiguration* (*)(UnkCharClassEmmyAI_l5193a0*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l5193a0 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkCharClassEmmyAI_l5193a0* char_class;  // 0x10
    u8 pad_0x18[0x29400];
    u8 field_0x29418[0x10];  // a timer (fn_710002fb70)
    u8 pad_0x29428[0xafe];
    bool field_0x29f26;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l5193a0*)>(vtable[0])(this);
    }
};

struct UnkEmmyMovement_l5193a0 {
    void** vtable;
    u8 pad_0x8[0x1798];
    u8 event[0xd0];  // 0x17a0

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyMovement_l5193a0*)>(vtable[0])(this);
    }
};

struct UnkEmmyActor_l5193a0 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38, fn_710002614c returns its matrix
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x188];
    UnkEmmyMovement_l5193a0* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    void* field_0x218;         // the movement the search waits for
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkEmmyAI_l5193a0* ai;  // 0x240
    u8 pad_0x248[0x18];
    void* grab;  // 0x260
};

// One step of the search path, which can tell its position.
struct UnkPathNode_l5193a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkHeading2D Position();
    u8 pad_0x8[0x18];
    UnkPathNode_l5193a0* next;  // 0x20
};

struct UnkPathList_l5193a0 {
    u32 count;
    UnkPathNode_l5193a0* head;  // 0x8

    UnkPathNode_l5193a0* At(u32 index) {
        UnkPathNode_l5193a0* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node;
    }
};

// The listener on the owner's animation: the callback with its context, and the weak handle of what it listens to.
struct UnkEmmyAnimLink_l5193a0 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;  // 0x18

    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkEmmySearchingAction_l5193a0 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l5193a0* actor;  // 0x18
    u8 pad_0x20[0x20];
    UnkEmmyAnimLink_l5193a0 link;  // 0x40
    u8 pad_0x60[0x12aa8];
    UnkPathList_l5193a0 path;  // 0x12b08
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l5193a0, path) == 0x12b08, "layout");

struct UnkEmmyStateAction_l51db48;
bool fn_710051db48(UnkEmmyStateAction_l51db48* self);  // plays the animation; false when it can't

// The object when it is of the class, else null.
template <const base::reflection::CClass* (*GetClass)(), class T>
static inline T* Cast_l5193a0(T* object) {
    return object && fn_710009d50c(object->vf_0x0(), GetClass()) ? object : nullptr;
}

static inline bool HasTrack_l5193a0(UnkWeakTarget* animation, const base::reflection::CClass* track) {
    return fn_710117b348(reinterpret_cast<UnkAnimationComponent*>(animation), track);
}

static inline Vector3 Forward_l5193a0(UnkEmmyActor_l5193a0* actor) {
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->transform));
    return Vector3(m.m[2], m.m[6], m.m[10]);
}

static inline UnkHeading2D Flat_l5193a0(const Vector3& v) {
    return UnkHeading2D(reinterpret_cast<const CVector3D&>(v));
}

// Whether the path's step at `index` lies behind the E.M.M.I.; within 50 units of that step the path's second one
// is taken instead, when there is a step after `index`.
static inline bool PathTurnsBack_l5193a0(UnkEmmySearchingAction_l5193a0* self, UnkEmmyAI_l5193a0* ai, u32 index) {
    UnkHeading2D own = Flat_l5193a0(Vector3(self->actor->x, self->actor->y, self->actor->z));
    UnkHeading2D step = self->path.At(index)->Position();
    if (base::math::LengthSq(own - step) < 2500.0f && self->path.count > index + 1)
        step = self->path.head->next->Position();
    UnkHeading2D heading =
        fn_710055657c(reinterpret_cast<UnkEmmyAI_l51aaec*>(ai), &own, &step, false);
    UnkHeading2D forward = Flat_l5193a0(Forward_l5193a0(self->actor));
    return base::math::Dot(forward, heading) < -0.3f;
}

// Returns 0 when the current animation already leads into a stop, 1 when the stop-and-search animation starts,
// 2 when the movement has to end first, and 3 when the search goes on without stopping.
s32 fn_71005193a0(UnkEmmySearchingAction_l5193a0* self, bool wait, u32 index) {
    UnkWeakTarget* animation = self->actor->animation;
    if (animation && HasTrack_l5193a0(animation, CCharClassSmartLinkWithStopAndSearchTrack::refl_GetClass()))
        return 0;
    bool stop = animation && !HasTrack_l5193a0(animation, fn_7100c35eb8()) &&
                !HasTrack_l5193a0(animation, fn_7100c18138());

    UnkEmmyAI_l5193a0* ai = Cast_l5193a0<fn_710053b934>(self->actor->ai);
    if (stop && ai && index < self->path.count)
        stop = Cast_l5193a0<fn_710051e010>(ai->char_class)->Configuration()->bSetStopAndSearchAnimInLastPerception ||
               PathTurnsBack_l5193a0(self, ai, index);
    stop = stop && !fn_710002fb70(ai->field_0x29418) && !ai->field_0x29f26 && self->actor->grab &&
           !fn_710113d83c(self->actor->grab);

    UnkEmmyMovement_l5193a0* movement = Cast_l5193a0<fn_710057134c>(self->actor->movement);
    if (fn_71010cc3a4(movement) == 4 && HasTrack_l5193a0(animation, fn_7100c0f988()))
        fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(movement->event), 1);

    if (stop && wait && fn_71010cc3a4(self->actor->field_0x218) == 4)
        return 2;
    if (stop && fn_710051db48(reinterpret_cast<UnkEmmyStateAction_l51db48*>(self))) {
        UnkWeakTarget* playing = self->actor->animation;
        self->link.context = self;
        self->link.callback = fn_710051d568;
        self->link.Attach(playing);
        return 1;
    }
    return 3;
}
