// CMeleeComponent's unit: plays an actor's reaction to a melee hit. The action is the one its AI names for where
// the hit came from, with the counter suffix, else one of the two default ones, else one its AI picks for the hit;
// then it stops moving and, when a default played, turns to face the attacker. Whether it reacted. Names and
// layouts are placeholders.
#include <math.h>

#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkActorPosition.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkReactOwner_l93094c;
struct UnkReactHit_l93094c;

// The definition the AI component holds.
struct UnkReactAIDef_l93094c : ReflectedObject {
    u8 pad_0x8[0x198 - 0x8];
    bool turns_to_attacker;  // 0x198
};

struct UnkReactAI_l93094c {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* def;  // 0x10

    // The action it picks for a hit.
    CStrId vf_0x1c8(UnkReactOwner_l93094c* attacker, UnkReactHit_l93094c* hit) {
        return reinterpret_cast<CStrId (*)(UnkReactAI_l93094c*, UnkReactOwner_l93094c*, UnkReactHit_l93094c*)>(
            vtable[0x1c8 / 8])(this, attacker, hit);
    }
    // Told of the attacker once it reacts.
    void vf_0x368(UnkReactOwner_l93094c* attacker) {
        reinterpret_cast<void (*)(UnkReactAI_l93094c*, UnkReactOwner_l93094c*)>(vtable[0x368 / 8])(this, attacker);
    }
};

struct UnkReactSideMovement_l93094c : ReflectedObject {
    u8 pad_0x8[0x1c38 - 0x8];
    s32 field_0x1c38;
};

struct UnkReactMovement_l93094c {
    void** vtable;

    Vector3 vf_0x360() {
        return reinterpret_cast<Vector3 (*)(UnkReactMovement_l93094c*)>(vtable[0x360 / 8])(this);
    }
};

struct UnkReactOwner_l93094c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    ReflectedObject* character;  // 0x1f0
    u8 pad_0x1f8[0x218 - 0x1f8];
    UnkReactMovement_l93094c* movement;  // 0x218
    UnkAnimationComponent* animation;    // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkReactAI_l93094c* ai;  // 0x240
    u8 pad_0x248[0x3c0 - 0x248];
    bool turned;  // 0x3c0

    void SetAngle(const Vector3& angle) {
        xform.SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkReactOwner_l93094c, turned) == 0x3c0, "layout");

struct UnkReactMelee_l93094c {
    u8 pad_0x0[0x30];
    UnkReactOwner_l93094c* owner;  // 0x30
};

// The action an actor's AI names for a hit from a direction.
CStrId fn_7101109858(UnkReactAI_l93094c* ai, const CVector2D* from);

// The difference of two positions, 16 bytes as they are.
struct UnkPositionOffset_l93094c {
    f32 x, y, z, w;

    UnkPositionOffset_l93094c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkPositionOffset_l93094c(const UnkPositionOffset_l93094c& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}
};

// The offset between two positions, projected.
static inline void ProjectOffset(CVector2D* out, const UnkActorPosition& to, const Vector3& from) {
    const UnkPositionOffset_l93094c offset(to.x - from.x, to.y - from.y, to.z - from.z);
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&offset));
}

// A request argument passed by value.
struct UnkActionArg_l93094c : base::reflection::UnkReflTypeIdArg {
    UnkActionArg_l93094c(u32 value) { id = value; }
    UnkActionArg_l93094c(const UnkActionArg_l93094c& other) { id = other.id; }
};

static inline void SendAction(UnkAnimationComponent* animation, u64 action, UnkActionArg_l93094c mode,
                              UnkActionArg_l93094c layers) {
    CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, &layers);
}

static inline bool HasAction(UnkAnimationComponent* animation, u64 action) {
    return fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation), reinterpret_cast<void*>(action), nullptr);
}

// The table's id at +0xc78, which its header has as padding.
static inline const CStrId& OtherDefaultAction() {
    return reinterpret_cast<const CStrId&>(GameManagerIdTable().pad_0xc38[0xc78 - 0xc38]);
}

// An id's string, counting the read.
static inline const CRntString* UseString(const CStrId& id) {
    ++id.data->reads;
    return &id.data->String();
}

static inline const CRntString* Addr(const CRntString& text) { return &text; }

static inline void Stop(UnkReactMovement_l93094c* movement) {
    UnkMovementVec_71010d08d4 still;
    still.x = 0.0f;
    still.y = 0.0f;
    still.z = 0.0f;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &still, true);
}

static inline UnkReactAIDef_l93094c* AIDef(ReflectedObject* def) {
    return fn_710009d50c(def->refl_GetDynamicClass(), fn_7100408b2c()) ? static_cast<UnkReactAIDef_l93094c*>(def)
                                                                       : nullptr;
}

static inline s32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

bool fn_710093094c(UnkReactMelee_l93094c* self, UnkReactOwner_l93094c* actor, UnkReactHit_l93094c* hit) {
    bool reacted = false;
    if (UnkAnimationComponent* animation = actor->animation) {
        CStrId name;
        UnkReactAI_l93094c* ai = actor->ai;
        if (ai) {
            CVector2D from;
            const UnkActorPosition attacker = fn_7100d7b7a8(reinterpret_cast<UnkActor*>(self->owner));
            ProjectOffset(&from, attacker, actor->xform.GetTranslation());
            name = fn_7101109858(ai, &from);
            ReflectedObject* character = actor->character;
            bool sideways = character && fn_710009d50c(character->refl_GetDynamicClass(), fn_71009b57c4());
            if (!(CStrId::Empty() == name) && sideways) {
                UnkReactSideMovement_l93094c* side = static_cast<UnkReactSideMovement_l93094c*>(character);
                if (GameManagerIdTable().field_0x15f0 == name)
                    side->field_0x1c38 = 0;
                else if (GameManagerIdTable().field_0x1df0 == name)
                    side->field_0x1c38 = 1;
            }
        }

        u64 action;
        fn_7100066630(&action, Addr(CRntString_Concat(UseString(name), UseString(GameManagerIdTable().field_0xc80))));
        bool plain = false;  // not the action asked for
        if (HasAction(animation, action)) {
            SendAction(animation, action, 1, base::global::timeline::AllLayers().bits);
            reacted = true;
        } else if (HasAction(animation, GameManagerIdTable().field_0xc80.data->Key())) {
            SendAction(animation, GameManagerIdTable().field_0xc80.data->Key(), 1,
                       base::global::timeline::AllLayers().bits);
            plain = true;
            reacted = true;
        } else if (HasAction(animation, OtherDefaultAction().data->Key())) {
            SendAction(animation, OtherDefaultAction().data->Key(), 1, base::global::timeline::AllLayers().bits);
            plain = true;
            reacted = true;
        } else if (ai) {
            CStrId picked = ai->vf_0x1c8(self->owner, hit);
            if (picked.data != &g_string_pool->empty) {
                SendAction(animation, picked.data->Key(), 1, base::global::timeline::AllLayers().bits);
                plain = true;
                reacted = true;
            }
        }

        if (reacted) {
            if (ai)
                ai->vf_0x368(self->owner);
            if (UnkReactMovement_l93094c* movement = actor->movement) {
                Stop(movement);
                if (AIDef(ai->def)->turns_to_attacker && fn_71010cc3a4(movement) != 1 && plain) {
                    Vector3 angle = movement->vf_0x360();
                    angle.y = fabsf(angle.y) *
                              Sign(self->owner->xform.GetTranslation().x - actor->xform.GetTranslation().x);
                    actor->SetAngle(angle);
                }
            }
        }
    }
    return reacted;
}
