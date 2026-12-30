// CMeleeComponent's unit: carries out a melee hit on `actor`: updates the grab request, sends the owner's
// animation the melee action (picked by the success tracks it plays), and does the follow-up.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CFXComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU285.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineComponent.h"
#include "reflected/CCharClassBossAIComponent.h"
#include "reflected/CCharClassIgnoreAutoLockOnMeleeTrack.h"
#include "reflected/CCharClassMeleeSuccessActionTrack.h"
#include "reflected/CCharClassMeleeSuccessBigAIActionTrack.h"
#include "types.h"

using base::global::timeline::AllLayers;

struct UnkGrabComponent_ovb0057;
struct UnkGrabActor_ovb0057;
struct UnkGrabRequest_ovb0057;
struct UnkWeakTarget;
UnkGrabRequest_ovb0057* CGrabComponent_FindRequestAcceptingActor(UnkGrabComponent_ovb0057* self,
                                                                 UnkGrabActor_ovb0057* other);
void CGrabComponent_SetTarget(UnkGrabComponent_ovb0057* self, UnkWeakTarget* target);
char* fn_7100861048(char* p0);
// CAnimationComponent_SendActionToTrack with the types its arguments have (UnkReflStatics.h declares it with untyped
// pointers): the flags and the layers travel by value, through memory.
bool SendActionToTrack_l92a3ac(
    UnkAnimationComponent* self, u64 action, u64 track, UnkFlags_7101176ea8 flags, const ActionBlendTime& blend,
    const AnimTimeRef& start,
    UnkFlags_7101176ea8 layers) asm("_Z37CAnimationComponent_SendActionToTrackPvmmPN4base10reflection16UnkReflTypeIdArgEPKvS5_S3_");

struct UnkBossAI_l92a3ac : base::reflection::ReflectedObject {
    u8 pad_0x8[0x19b - 0x8];
    u8 field_0x19b;
};

struct UnkMeleeAI_l92a3ac {
    u8 pad_0x0[0x1610];
    UnkBossAI_l92a3ac* field_0x1610;
};

struct UnkVirtual_l92a3ac {
    void** vtable;
};

struct UnkSlot_l92a3ac {
    u8 pad_0x0[0x58];
    u8 field_0x58;
};

struct UnkHandle_l92a3ac {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkMelee_l92a3ac {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x58];
    u8 field_0x90;
    u8 pad_0x91[0x37];
    f32 field_0xc8;
    u8 pad_0xcc[4];
    UnkHandle_l92a3ac* field_0xd0;
    u8 pad_0xd8[0x1b0];
    UnkSlot_l92a3ac* field_0x288;
};
static_assert(__builtin_offsetof(UnkMelee_l92a3ac, field_0x288) == 0x288, "layout");

struct UnkIdSlots_l92a3ac {
    u8 pad_0x0[0x948];
    base::global::CStrId field_0x948;
    u8 pad_0x950[0x968 - 0x950];
    base::global::CStrId field_0x968;
};

static inline const UnkIdSlots_l92a3ac& TableIds() {
    return reinterpret_cast<const UnkIdSlots_l92a3ac&>(GameManagerIdTable());
}

struct UnkOwnerPart_l92a3ac {
    u8 pad_0x0[0xf9];
    u8 field_0xf9;
};

struct UnkMotion_l92a3ac {
    u8 pad_0x0[0x134];
    s32 field_0x134;
};

struct UnkBody_l92a3ac {
    u8 pad_0x0[0x691];
    u8 field_0x691;
};

struct UnkLife_l92a3ac {
    u8 pad_0x0[0x68];
    f32 field_0x68;
};

// The hash of the main track's name.
static const u64 kMainTrack_l92a3ac = 0xf4061ff25a2163d6;

static inline const CCharClassMeleeSuccessBigAIActionTrack* BigTrack(const UnkTrackQuery& query) {
    return static_cast<const CCharClassMeleeSuccessBigAIActionTrack*>(query.result);
}

static inline const CCharClassMeleeSuccessActionTrack* MeleeTrack(const UnkTrackQuery& query) {
    return static_cast<const CCharClassMeleeSuccessActionTrack*>(query.result);
}

static inline bool HasTrack(const UnkTrackQuery& query) {
    return query.result != nullptr;
}

bool fn_710092a3ac(UnkMelee_l92a3ac* self, UnkActor* actor) {
    UnkVirtual_l92a3ac* listener = static_cast<UnkVirtual_l92a3ac*>(actor->field_0x258);
    UnkMeleeAI_l92a3ac* ai = static_cast<UnkMeleeAI_l92a3ac*>(actor->field_0x240);
    void* grabber = actor->field_0x260;

    UnkBossAI_l92a3ac* bossAI = nullptr;
    UnkBossAI_l92a3ac* sub = nullptr;
    bool hasSub = false;
    if (ai) {
        sub = ai->field_0x1610;
        if (sub) {
            bossAI = fn_710009d50c(sub->refl_GetDynamicClass(), CCharClassBossAIComponent::refl_GetClass()) ? sub : nullptr;
            hasSub = true;
        }
    }
    UnkGrabRequest_ovb0057* request = nullptr;
    if (grabber) {
        request = CGrabComponent_FindRequestAcceptingActor(static_cast<UnkGrabComponent_ovb0057*>(grabber),
                                                           reinterpret_cast<UnkGrabActor_ovb0057*>(self->owner));
        if (request)
            CGrabComponent_SetTarget(static_cast<UnkGrabComponent_ovb0057*>(grabber),
                                     reinterpret_cast<UnkWeakTarget*>(self->owner));
    }
    const bool flag = hasSub && sub->field_0x19b != 0;

    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    UnkTrackQuery meleeQuery = {CCharClassMeleeSuccessActionTrack::refl_GetClass(), nullptr, -1.0f};
    UnkTrackQuery bigQuery = {CCharClassMeleeSuccessBigAIActionTrack::refl_GetClass(), nullptr, -1.0f};
    if (animation) {
        fn_710117b08c(animation, &meleeQuery);
        fn_710117b08c(animation, &bigQuery);
        bool maintain = false;
        if (flag && HasTrack(bigQuery))
            maintain = BigTrack(bigQuery)->bMaintainFrame;
        else if (HasTrack(meleeQuery))
            maintain = MeleeTrack(meleeQuery)->bMaintainFrame;
        const AnimTimeRef start = maintain ? g_anim_time_ref_from_playing_frames : g_anim_time_ref_start;
        if (flag && HasTrack(bigQuery)) {
            SendActionToTrack_l92a3ac(animation, BigTrack(bigQuery)->sAction.data->Key(), kMainTrack_l92a3ac, 1,
                                      g_action_blend_time_default, start, AllLayers().bits);
        } else if (HasTrack(meleeQuery)) {
            SendActionToTrack_l92a3ac(animation, MeleeTrack(meleeQuery)->sAction.data->Key(), kMainTrack_l92a3ac, 1,
                                      g_action_blend_time_default, start, AllLayers().bits);
        } else {
            UnkOwnerPart_l92a3ac* shield = static_cast<UnkOwnerPart_l92a3ac*>(self->owner->field_0x208);
            if (shield && fn_71009e12d0(shield)) {
                SendActionToTrack_l92a3ac(animation, TableIds().field_0x968.data->Key(), kMainTrack_l92a3ac, 1,
                                          g_action_blend_time_default, start, AllLayers().bits);
            } else if (!shield->field_0xf9) {
                SendActionToTrack_l92a3ac(animation, TableIds().field_0x948.data->Key(), kMainTrack_l92a3ac, 1,
                                          g_action_blend_time_default, start, AllLayers().bits);
            }
        }
    }

    if (listener)
        reinterpret_cast<void (*)(UnkVirtual_l92a3ac*, UnkActor*, UnkGrabRequest_ovb0057*)>(listener->vtable[0x188 / 8])(
            listener, self->owner, request);

    if (bossAI) {
        if (self->field_0x288->field_0x58 && !fn_710117b348(static_cast<UnkAnimationComponent*>(actor->field_0x220),
                                                            CCharClassIgnoreAutoLockOnMeleeTrack::refl_GetClass())) {
            UnkActor* owner = self->owner;
            UnkOwnerPart_l92a3ac* motion = static_cast<UnkOwnerPart_l92a3ac*>(owner->field_0x1f0);
            if (!(motion && motion->field_0xf9) ||
                (owner->field_0x208 && fn_71009e6434(static_cast<UnkHelper*>(owner->field_0x208)))) {
                UnkBody_l92a3ac* body = static_cast<UnkBody_l92a3ac*>(self->owner->field_0x2b0);
                if (body) {
                    fn_7100352b14(body, actor, true);
                    UnkMotion_l92a3ac* gun = static_cast<UnkMotion_l92a3ac*>(self->owner->field_0x2a8);
                    if (gun && gun->field_0x134 != 2)
                        body->field_0x691 = 1;
                }
            }
        }
    } else {
        UnkGameManager* manager = g_unk_7101d47310;
        base::global::CRntString name("22si");
        fn_7100df6d3c(manager, &name, 0.2f, 0.5f);
    }

    {
        UnkActor* owner = self->owner;
        const u64 key = StringCrc64("onshieldsynchronizedblock", 0x19);
        fn_7100d7c828(owner, &key, false);
    }

    const f32 time = g_unk_7101d47310->field_0x2444;
    if (time - self->field_0xc8 > 0.25f) {
        UnkPart* part = fn_7101152b90(static_cast<UnkWorld*>(self->owner->field_0x280), self->field_0xd0->field_0x30);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(part), true);
        fn_7100208a40(reinterpret_cast<u8*>(part) + 0x28);
        self->field_0xc8 = time;
    }
    UnkLife_l92a3ac* life = reinterpret_cast<UnkLife_l92a3ac*>(self->owner->field_0x1c0);
    if (life)
        life->field_0x68 = 0.03f;
    if (ai) {
        UnkVirtual_l92a3ac* component = reinterpret_cast<UnkVirtual_l92a3ac*>(ai);
        reinterpret_cast<void (*)(UnkVirtual_l92a3ac*, UnkActor*)>(component->vtable[0x4d0 / 8])(component, self->owner);
    }
    if (self->field_0x90) {
        UnkActor* owner = self->owner;
        self->field_0x90 = 0;
        fn_7100861048(reinterpret_cast<char*>(owner->field_0x2a0));
    }
    return true;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
