// Unit 2702 (hint CAIComponent): the owner of a drop component was killed: plays the death action or timeline,
// stops its movement, shows the death effects where it stood and hands its drop to the X parasite that preys on
// it or to its drop component. False when it has nothing to drop.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CActorComponent.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/UnkOptVec3_l5a5b98.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkDropSpawnComp_ovb0096;
struct UnkRefl_fn_710110dac8;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710110dac8>(void*);

bool fn_71007c1d50(UnkDropSpawnComp_ovb0096* self);

// The two death effects' files, and the names they are added under.
extern const CFilePathStrId g_unk_7172a06308 __attribute__((visibility("hidden")));
extern const CFilePathStrId g_unk_7172a06310 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a06318 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a06320 __attribute__((visibility("hidden")));
extern const f32 g_unk_710164cf5c[3] __attribute__((visibility("hidden")));  // the origin
extern const f32 g_unk_710164cf70[3] __attribute__((visibility("hidden")));  // the z axis

struct UnkDrop_l10dba4 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x150];
    u8 field_0x168;
};

struct UnkDeathLife_l10dba4 {
    u8 pad_0x0[0x330];
    u8 field_0x330;
};

// What fn_710110dac8 finds on the killer.
struct UnkKillerPart_l10dba4 {
    u8 pad_0x0[0x620];
    u8 field_0x620;
};

struct UnkDeathMessage_l10dba4 {
    u8 pad_0x0[8];
    WeakHandle* killer;  // 0x8
    u8 pad_0x10[0xa4];
    u32 flags;  // 0xb4
};

struct UnkDeathTuning_l10dba4 {
    u8 pad_0x0[0x470];
    f32 effect_scale;  // 0x470
};

struct UnkDeathAI_l10dba4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1578];
    WeakHandle* prey_handle;  // 0x15b0
    Vector3 field_0x15b8;
    u8 pad_0x15c4[0xc];
    bool dying;        // 0x15d0
    bool field_0x15d1;
    u8 pad_0x15d2[2];
    u32 field_0x15d4;
    u8 pad_0x15d8[0x38];
    UnkDeathTuning_l10dba4* tuning;  // 0x1610
    u8 pad_0x1618[0x13034];
    Vector3 direction;  // 0x1464c
};
static_assert(__builtin_offsetof(UnkDeathAI_l10dba4, prey_handle) == 0x15b0, "layout");
static_assert(__builtin_offsetof(UnkDeathAI_l10dba4, dying) == 0x15d0, "layout");
static_assert(__builtin_offsetof(UnkDeathAI_l10dba4, tuning) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkDeathAI_l10dba4, direction) == 0x1464c, "layout");

// A direction that may be unset: its value and flag.
struct UnkOptVec3_l10dba4 : UnkOptVec3_l5a5b98 {
    UnkOptVec3_l10dba4() : UnkOptVec3_l5a5b98() {}
};

// The block handed to the movement (fn_71010c7e6c); the vtable tells the kinds apart.
struct UnkStopParams_l10dba4 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_l10dba4 field_0x18;
    UnkOptVec3_l10dba4 field_0x28;
    u32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;

    UnkStopParams_l10dba4() : field_0xc(false), field_0x14(false), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        field_0x38 = 3;
    }
};
static_assert(__builtin_offsetof(UnkStopParams_l10dba4, field_0x38) == 0x38, "layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline Vector3 Cross(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline bool HasTarget(const WeakHandle* handle) {
    return handle && handle->target;
}

// Whether the killer has a part of the class fn_710110dac8 finds, with its flag set.
static inline bool IsFlaggedKiller(const WeakHandle* handle) {
    if (handle && handle->target) {
        if (auto* part = reinterpret_cast<UnkKillerPart_l10dba4*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_710110dac8>(handle->target)))
            return part->field_0x620 != 0;
    }
    return false;
}

// Whether the actor's target has a life component with its flag set.
static inline bool IsTargetFlagged(UnkActor* actor) {
    UnkActor* target = fn_7100d7c990(actor);
    if (!target || !target->field_0x1c0)
        return false;
    return reinterpret_cast<UnkDeathLife_l10dba4*>(target->field_0x1c0)->field_0x330 != 0;
}

static inline void SetPosition(UnkFxObject_ovb0041* fx, const Vector3& position) {
    fx->vtable->set_position(fx, &position);
}
static inline void SetRotation(UnkFxObject_ovb0041* fx, const Vector3& rotation) {
    fx->vtable->set_rotation(fx, &rotation);
}
static inline void SetScale(UnkFxObject_ovb0041* fx, const Vector3& scale) {
    fx->vtable->set_scale(fx, &scale);
}

static inline void AddEffect(UnkActor* owner, UnkFxObject_ovb0041* fx, CStrId* name) {
    CFXComponent_AddNamedEffect(static_cast<UnkRinkaControl_ovb0090*>(owner->field_0x280), fx,
                                reinterpret_cast<UnkRinkaEntry_ruc**>(name), nullptr, 0);
}

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Hands the drop on: to the X parasite whose prey the owner is, else to the owner's drop component.
static inline void HandOver(UnkDeathAI_l10dba4* self, void* source, void* from, void* offset, bool flag) {
    if (HasTarget(self->prey_handle)) {
        auto* component =
            static_cast<ReflectedObject*>(reinterpret_cast<UnkActor*>(self->prey_handle->target)->field_0x240);
        if (!component)
            return;
        if (fn_710009d50c(component->refl_GetDynamicClass(), fn_71006e5f28()))
            XParasiteAI_SetPrey(reinterpret_cast<UnkXParasiteAI*>(component),
                                reinterpret_cast<UnkWeakTarget*>(self->owner));
        return;
    }
    if (char* drop = fn_71004dad10(self->owner))
        fn_71007c3a38(reinterpret_cast<CDropComponent*>(drop), static_cast<UnkActor*>(source),
                      static_cast<const Vector3*>(from), static_cast<const Vector3*>(offset), self->field_0x15d4, flag);
}

bool fn_710110dba4(UnkDeathAI_l10dba4* self, const UnkDeathMessage_l10dba4* message) {
    Vector3 offset(0.0f, 0.0f, 0.0f);
    u64 timeline_id = 0x1dc83fd9e190b0ef;

    auto* drop = reinterpret_cast<UnkDrop_l10dba4*>(fn_71004dad10(self->owner));
    if (!drop)
        return false;
    ReflectedObject* char_class = drop->char_class;
    if (!char_class)
        return false;
    if (!fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71007be344()))
        return false;
    if (!fn_71007c1d50(reinterpret_cast<UnkDropSpawnComp_ovb0096*>(drop)))
        return false;
    if (message->flags & 0x10000)
        return false;
    if (!HasTarget(message->killer) && !HasTarget(self->prey_handle) && !drop->field_0x168)
        return false;

    self->dying = true;
    if (void* animation = self->owner->field_0x220) {
        self->dying = UnkSendAction(animation, 0xcef7312ebaf49f72, 0xf4061ff25a2163d6, 2,
                                    ActionBlendTime{kNoBoneMask, {0.25f, kAnimTimeSeconds}}, g_anim_time_ref_start,
                                    base::global::timeline::AllLayers().bits);
    }
    if (self->dying) {
        self->dying = false;
        self->field_0x15d1 = (message->flags & 0x2008000) != 0;
        self->field_0x15b8 = Vector3(0.0f, 0.0f, 0.0f);
        bool frozen = self->owner->field_0x2c8 && fn_71007f9f20(self->owner->field_0x2c8) &&
                      !fn_71007f9fd0(static_cast<UnkFrostbiteComponent*>(self->owner->field_0x2c8));
        bool flagged = (message->flags & 2) && IsFlaggedKiller(message->killer);
        if (frozen || flagged)
            timeline_id = 0x2046eecdd93ce2c3;
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
            if (fn_7100a2c13c(timeline, &timeline_id)) {
                self->dying = true;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &timeline_id, &mask.id, false, -1.0f);
            }
        }
    }

    UnkActor* source = nullptr;
    bool stop = false;
    if (self->dying) {
        source = self->owner;
        stop = IsTargetFlagged(source);
        if (void* movement = self->owner->field_0x218) {
            if (stop) {
                UnkStopParams_l10dba4 params;
                fn_71010c7e6c(static_cast<UnkEffectSink*>(movement), &params, 1);
            } else {
                fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(movement), false);
            }
        }
        if (!HasTarget(self->prey_handle)) {
            Vector3 direction = self->direction;
            Vector3 side = Cross(direction, Vector3(0.0f, 0.0f, 1.0f));
            base::math::Matrix44 m;
            fn_71000769f0(&m, &side, &direction, g_unk_710164cf70, g_unk_710164cf5c);
            if (auto* fx = static_cast<UnkFxObject_ovb0041*>(
                    fn_7100846678(ModelManager(), &g_unk_7172a06308, 0, 1))) {
                AddEffect(self->owner, fx, &g_unk_7172a06318);
                SetPosition(fx, Position(self->owner));
                SetRotation(fx, fn_7100076acc(reinterpret_cast<const Transform*>(&m)));
                f32 scale = self->tuning->effect_scale;
                base::math::CVector3D size = {scale * 0.75f, scale * 1.5f, scale * 0.75f};
                SetScale(fx, reinterpret_cast<const Vector3&>(size));
            }
            if (auto* fx = static_cast<UnkFxObject_ovb0041*>(
                    fn_7100846678(ModelManager(), &g_unk_7172a06310, 0, 1))) {
                AddEffect(self->owner, fx, &g_unk_7172a06320);
                SetPosition(fx, Position(self->owner));
                SetRotation(fx, fn_7100076acc(reinterpret_cast<const Transform*>(&m)));
                f32 scale = self->tuning->effect_scale;
                SetScale(fx, Vector3(scale, scale, scale));
            }
        }
    }
    HandOver(self, source, const_cast<f32*>(g_unk_710164cf5c), &offset, stop);
    return true;
}
