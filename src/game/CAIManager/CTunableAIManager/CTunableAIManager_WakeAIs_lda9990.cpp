// CTunableAIManager's unit: wakes every AI in the manager's list, optionally skipping the Emmy and
// central unit AIs, those their navigation group refuses and those outside the game's view.
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAISmartObjectComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkScaledRecord.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU341.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::reflection::ReflectedObject;

bool fn_710112baa0(void* actor);

struct UnkFrustumView;
struct UnkBoundSphere;
s32 fn_71001bab30(const UnkFrustumView* self, UnkBoundSphere* sphere);
void fn_710021688c(f32, UnkScaledRecord*, const u32*);

namespace {

struct UnkAIState_lda9990;
struct UnkAIStateVtbl_lda9990 {
    void* pad_0x0[0x30];
    void (*vf_0x180)(UnkAIState_lda9990* self, bool on, bool force);
};
struct UnkAIState_lda9990 {
    const UnkAIStateVtbl_lda9990* vtable;
};

struct UnkAIActor_lda9990 {
    u8 pad_0x0[0x38];
    Matrix44 placement;  // 0x38
    u8 pad_0x78[0x140];
    UnkAIState_lda9990* state;  // 0x1b8
    u8 pad_0x1c0[0x80];
    ReflectedObject* component;  // 0x240

    CVector3D GetPosition() const { return CVector3D{placement.m[3], placement.m[7], placement.m[11]}; }
};
static_assert(__builtin_offsetof(UnkAIActor_lda9990, state) == 0x1b8, "UnkAIActor_lda9990 layout");
static_assert(__builtin_offsetof(UnkAIActor_lda9990, component) == 0x240, "UnkAIActor_lda9990 layout");

struct UnkAILink_lda9990 {
    UnkAIActor_lda9990* actor;
    UnkAILink_lda9990* next;
};

struct UnkAIManagerView_lda9990 {
    u8 pad_0x0[0x20];
    UnkAILink_lda9990* ais;  // 0x20
};

struct UnkNavResult_lda9990 {
    u8 pad_0x0[0x350];
    bool field_0x350;
};

struct UnkCamera_lda9990 {
    u8 pad_0x0[0x130];
    UnkFrustumView* frustum;
};

struct UnkView_lda9990 {
    u8 pad_0x0[0x40];
    UnkCamera_lda9990* camera;
};

// The tunable's member read here.
struct UnkViewTunable_lda9990 {
    u8 pad_0x0[0x24];
    f32 view_radius;
};

// The bounding sphere tested against the frustum.
struct UnkViewSphere_lda9990 {
    UnkScaledRecord record;

    UnkViewSphere_lda9990(const CVector3D& center, f32 radius) {
        fn_710021688c(radius, &record, reinterpret_cast<const u32*>(&center));
    }
    ~UnkViewSphere_lda9990() { fn_7100216934(reinterpret_cast<char*>(&record)); }
};

template <const base::reflection::CClass* (*GetClass)()>
inline bool IsKindOf(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

inline s32 TestSphere(const UnkView_lda9990* view, f32 radius, const CVector3D& center) {
    UnkViewSphere_lda9990 sphere(center, radius);
    // The original passes a null third argument, which the two-parameter definition does not name.
    auto test = reinterpret_cast<s32 (*)(const UnkFrustumView*, UnkBoundSphere*, void*)>(&fn_71001bab30);
    return test(view->camera->frustum, reinterpret_cast<UnkBoundSphere*>(&sphere.record), nullptr);
}

}  // namespace

void fn_7100da9990(UnkAIManager_da92b0* self_, bool visible_only, bool skip_special, bool check_nav) {
    auto* self = reinterpret_cast<UnkAIManagerView_lda9990*>(self_);
    for (UnkAILink_lda9990* link = self->ais; link; link = link->next) {
        UnkAIActor_lda9990* actor = link->actor;
        if (skip_special) {
            if (!actor->component)
                continue;
            if (IsKindOf<fn_710053b934>(actor->component))
                continue;
            if (!actor->component)
                continue;
            if (IsKindOf<fn_71004030f4>(actor->component))
                continue;
        }
        ReflectedObject* component = actor->component;
        UnkAIState_lda9990* state = actor->state;
        if (!component || !state)
            continue;
        if (check_nav) {
            if (UnkNavGroupInfo* info = fn_710110c3d8(reinterpret_cast<UnkNavComponent*>(component))) {
                auto* nav = reinterpret_cast<UnkNavResult_lda9990*>(fn_7100360044(info));
                if (nav && (!nav->field_0x350 || fn_710112baa0(nav)))
                    continue;
            }
        }
        if (visible_only) {
            if (auto* view = static_cast<UnkView_lda9990*>(fn_7100defcec(g_unk_7101d47310))) {
                const f32 radius = reinterpret_cast<const UnkViewTunable_lda9990&>(g_unk_71726e0aa8).view_radius;
                if (TestSphere(view, radius, actor->GetPosition()) != 1)
                    continue;
            }
        }
        state->vtable->vf_0x180(state, true, false);
        fn_7100232c68(actor);
    }
}
