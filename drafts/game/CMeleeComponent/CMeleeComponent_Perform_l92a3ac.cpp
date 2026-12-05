// CMeleeComponent's unit: carries out a melee hit on `actor`: updates the grab request, sends the owner's
// character class the melee action (picked by the success tracks it plays), and does the follow-up.
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFXComponent.h"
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
#include "reflected/CCharClassIgnoreAutoLockOnMeleeTrack.h"
#include "reflected/CCharClassMeleeSuccessActionTrack.h"
#include "reflected/CCharClassMeleeSuccessBigAIActionTrack.h"
#include "types.h"

struct UnkGrabComponent_ovb0057;
struct UnkGrabActor_ovb0057;
struct UnkGrabRequest_ovb0057;
struct UnkWeakTarget;
UnkGrabRequest_ovb0057* CGrabComponent_FindRequestAcceptingActor(UnkGrabComponent_ovb0057* self, UnkGrabActor_ovb0057* other);
void CGrabComponent_SetTarget(UnkGrabComponent_ovb0057* self, UnkWeakTarget* target);
char* fn_7100861048(char* p0);

// As in src/game/CGrabComponent/CGrabComponent_Grab_ovb0057.cpp.
struct __attribute__((packed, aligned(4))) UnkTrackBlend {
    u64 kind;
    f32 value;
};

// A track the success queries found: its action's key and whether it is the second kind.
struct UnkActionKey_l92a3ac {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkMeleeTrack_l92a3ac {
    u8 pad_0x0[0x18];
    UnkActionKey_l92a3ac* action;  // 0x18
    u8 field_0x20;
};

struct UnkVirtual_l92a3ac {
    void** vtable;
};

struct UnkBossAI_l92a3ac {
    void** vtable;
    u8 pad_0x8[0x193];
    u8 field_0x19b;
};

struct UnkMeleeAI_l92a3ac {
    u8 pad_0x0[0x1610];
    UnkBossAI_l92a3ac* field_0x1610;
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

struct UnkOwnerParts_l92a3ac {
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

using base::reflection::UnkReflTypeIdArg;

// Sends the melee action under `key` with mode 1 and the all-bits mask.
inline void SendMeleeAction(void* animation, u64 key, const UnkTrackBlend* blend, UnkReflTypeIdArg* mode,
                                   UnkReflTypeIdArg* mask) {
    mode->id = 1;
    mask->id = UnkAll_SpitSend().value;
    CAnimationComponent_SendActionToTrack(animation, key, 0xf4061ff25a2163d6, mode, &g_unk_710164b958, blend, mask);
}

bool fn_710092a3ac(UnkMelee_l92a3ac* self, UnkActor* actor) {
    void* grabber = actor->field_0x260;
    UnkVirtual_l92a3ac* listener = static_cast<UnkVirtual_l92a3ac*>(actor->field_0x258);
    UnkMeleeAI_l92a3ac* ai = static_cast<UnkMeleeAI_l92a3ac*>(actor->field_0x240);

    UnkBossAI_l92a3ac* bossAI = nullptr;
    bool bossFlag = false;
    if (ai) {
        UnkBossAI_l92a3ac* sub = ai->field_0x1610;
        if (sub) {
            const base::reflection::CClass* cls =
                reinterpret_cast<const base::reflection::CClass* (*)(UnkBossAI_l92a3ac*)>(sub->vtable[0])(sub);
            if (fn_710009d50c(cls, fn_71004186ec()))
                bossAI = sub;
            bossFlag = true;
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
    bool flag = bossFlag && ai->field_0x1610->field_0x19b != 0;

    void* animation = self->owner->field_0x220;
    UnkTrackQuery meleeQuery = {CCharClassMeleeSuccessActionTrack::refl_GetClass(), nullptr, -1.0f};
    UnkTrackQuery bigQuery = {CCharClassMeleeSuccessBigAIActionTrack::refl_GetClass(), nullptr, -1.0f};
    if (animation) {
        UnkReflTypeIdArg modeA, modeB, modeC, modeD;
        UnkReflTypeIdArg maskA, maskB, maskC, maskD;
        UnkTrackBlend blend;
        fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &meleeQuery);
        fn_710117b08c(static_cast<UnkAnimationComponent*>(animation), &bigQuery);
        UnkMeleeTrack_l92a3ac* melee = reinterpret_cast<UnkMeleeTrack_l92a3ac*>(meleeQuery.result);
        UnkMeleeTrack_l92a3ac* big = reinterpret_cast<UnkMeleeTrack_l92a3ac*>(bigQuery.result);
        UnkMeleeTrack_l92a3ac* track = (flag && big) ? big : melee;
        if (track && track->field_0x20)
            blend = reinterpret_cast<const UnkTrackBlend&>(g_unk_7172769758);
        else
            blend = reinterpret_cast<const UnkTrackBlend&>(g_unk_7172769740);
        if (track) {
            SendMeleeAction(animation, track->action->key, &blend, &modeA, &maskA);
        } else {
            UnkOwnerParts_l92a3ac* shield = static_cast<UnkOwnerParts_l92a3ac*>(self->owner->field_0x208);
            if (shield && fn_71009e12d0(shield)) {
                UnkIdSlots_l92a3ac& ids = reinterpret_cast<UnkIdSlots_l92a3ac&>(GameManagerIdTable());
                SendMeleeAction(animation, ids.field_0x968.data->Key(), &blend, &modeB, &maskB);
            } else if (!shield->field_0xf9) {
                UnkIdSlots_l92a3ac& ids = reinterpret_cast<UnkIdSlots_l92a3ac&>(GameManagerIdTable());
                SendMeleeAction(animation, ids.field_0x948.data->Key(), &blend, &modeC, &maskC);
            }
        }
    }

    if (listener)
        reinterpret_cast<void (*)(UnkVirtual_l92a3ac*, UnkActor*, UnkGrabRequest_ovb0057*)>(listener->vtable[0x188 / 8])(
            listener, self->owner, request);

    if (bossAI) {
        if (self->field_0x288->field_0x58 &&
            !fn_710117b348(static_cast<UnkAnimationComponent*>(actor->field_0x220),
                           CCharClassIgnoreAutoLockOnMeleeTrack::refl_GetClass())) {
            UnkActor* owner = self->owner;
            UnkOwnerParts_l92a3ac* parts = static_cast<UnkOwnerParts_l92a3ac*>(owner->field_0x1f0);
            if (!parts || !parts->field_0xf9 ||
                (owner->field_0x208 && fn_71009e6434(static_cast<UnkHelper*>(owner->field_0x208)))) {
                void* body = self->owner->field_0x2b0;
                if (body) {
                    fn_7100352b14(body, actor, 1);
                    UnkMotion_l92a3ac* motion = static_cast<UnkMotion_l92a3ac*>(self->owner->field_0x2a8);
                    if (motion && motion->field_0x134 != 2)
                        static_cast<UnkBody_l92a3ac*>(body)->field_0x691 = 1;
                }
            }
        }
    } else {
        base::global::CRntString settings("22si");
        fn_7100df6d3c(g_unk_7101d47310, &settings, 0.2f, 0.5f);
    }

    UnkActor* owner = self->owner;
    u64 shieldKey = StringCrc64("onshieldsynchronizedblock", 25);
    fn_7100d7c828(owner, &shieldKey, false);
    f32 now = g_unk_7101d47310->field_0x2444;
    if (now - self->field_0xc8 > 0.25f) {
        UnkPart* part = fn_7101152b90(static_cast<UnkWorld*>(self->owner->field_0x280), self->field_0xd0->field_0x30);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(part), true);
        fn_7100208a40(reinterpret_cast<u8*>(part) + 0x28);
        self->field_0xc8 = now;
    }
    if (self->owner->field_0x1c0)
        *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->owner->field_0x1c0) + 0x68) = 0.03f;
    if (ai)
        reinterpret_cast<void (*)(UnkMeleeAI_l92a3ac*, UnkActor*)>(reinterpret_cast<UnkVirtual_l92a3ac*>(ai)->vtable[0x4d0 / 8])(
            ai, self->owner);
    if (self->field_0x90) {
        self->field_0x90 = 0;
        fn_7100861048(reinterpret_cast<char*>(self->owner->field_0x2a0));
    }
    return true;
}
