// CEmmyGrabSamusAttack's unit: the grab's hit on the player. Builds a damage request from the E.M.M.I. to
// the player; an impact-only track hands it over and staggers the AI, else it carries the grab animation id
// and, unless the player dies of it, fades and registers "EmmyGrab". Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/CInputComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrId_71005077f8.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU811.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkDoorKeyOwner_dae8a4;
struct UnkEmmyAIStagger_b57a3;
struct UnkGrabAttack6_ovb0014;

const base::reflection::CClass* fn_7100c15fd8();  // CCharClassEmmyGrabOnlyImpactTrack::refl_GetClass

struct UnkGrabAnswer_ovb0014 {
    f32 x, y, z;
    UnkGrabAnswer_ovb0014() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkGrabAnswer_ovb0014(const UnkGrabAnswer_ovb0014& o) : x(o.x), y(o.y), z(o.z) {}
};
struct UnkGrabAim_ovb0014 {
    UnkGrabAnswer_ovb0014 answer;
    CVector2D dir;
};
UnkGrabAim_ovb0014 fn_710050bd10(UnkGrabAttack6_ovb0014* self);

// The damage request (game/DamageRequest.h) with the members this hit sets.
struct UnkGrabRequest_l50b928 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x4];
    u32 forced_damage_mode;  // 0x1c
    u8 pad_0x20[0x2];
    bool field_0x22;
    bool field_0x23;
    u8 pad_0x24[0x74];
    void* field_0x98;
    u8 id_raw[0x8];  // 0xa0: a CStrId
    u8 pad_0xa8[0x20];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];

    CStrId& Id() { return *reinterpret_cast<CStrId*>(id_raw); }

    UnkGrabRequest_l50b928() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkGrabRequest_l50b928() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkGrabRequest_l50b928) == 0x100, "request layout");
static_assert(__builtin_offsetof(UnkGrabRequest_l50b928, field_0xc8) == 0xc8, "request layout");

struct UnkGrabLife_l50b928 {
    void** vtable;
    u8 pad_0x8[0x68];
    s32 field_0x70;

    void vf_0x188(UnkGrabRequest_l50b928* request) {
        reinterpret_cast<void (*)(UnkGrabLife_l50b928*, UnkGrabRequest_l50b928*)>(vtable[0x188 / 8])(this, request);
    }
};

struct UnkGrabAI_l50b928 {
    void** vtable;
    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkGrabAI_l50b928*)>(vtable[0])(this);
    }
};

struct UnkGrabAttack_l50b928 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
};

// An actor's position.
inline CVector3D Pos(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_710050b928(UnkGrabAttack_l50b928* self) {
    fn_7100dec788(g_unk_7101d47310);
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    UnkGrabLife_l50b928* life = reinterpret_cast<UnkGrabLife_l50b928*>(player->field_0x1c0);
    UnkGrabAim_ovb0014 aim = fn_710050bd10(reinterpret_cast<UnkGrabAttack6_ovb0014*>(self));
    CVector2D to_player;
    {
        CVector3D d = Pos(player) - CVector3D{aim.answer.x, aim.answer.y, aim.answer.z};
        fn_710007b430(&to_player, &d);
    }
    CVector2D to_owner;
    {
        CVector3D d = Pos(self->owner) - Pos(player);
        fn_710007b430(&to_owner, &d);
    }

    UnkGrabRequest_l50b928 request;
    AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    AssignRef(&request.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(fn_7100d7c990(self->owner))));
    request.field_0x22 = true;
    if (player->field_0x1d8)
        fn_7100872460(static_cast<UnkInputComponent*>(player->field_0x1d8), true, false, &g_unk_71726de5d0);

    auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100c15fd8())) {
        request.field_0xc8 = 0;
        life->vf_0x188(&request);
        auto* ai = static_cast<UnkGrabAI_l50b928*>(self->owner->field_0x240);
        if (ai && fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
            fn_7100552f10(reinterpret_cast<UnkEmmyAIStagger_b57a3*>(ai));
    } else {
        request.field_0xc8 = 1;
        request.field_0x23 = true;
        UnkStrId_71005077f8 id =
            CEmmyGrabSamusAttack_BuildAnimationIdForKind(reinterpret_cast<UnkStruct_71005077f8*>(self), 2);
        // The id is a CStrId: taken into the request, then released.
        CStrId& anim_id = *reinterpret_cast<CStrId*>(&id);
        request.Id().ReleaseAndTake(anim_id);
        anim_id.~CStrId();
        request.forced_damage_mode = 2;
        static CStrId s_character("Character", true);
        request.field_0x98 = fn_71008640a4(self->owner->field_0x2a0, &s_character);
        life->vf_0x188(&request);
        if (life->field_0x70 != 2) {
            fn_7100df6c78(g_unk_7101d47310, 0.6f, 0.1f);
            static CStrId s_emmy_grab("EmmyGrab", true);
            fn_7100dae8a4(reinterpret_cast<UnkDoorKeyOwner_dae8a4*>(g_unk_71726af0a8), true, &s_emmy_grab);
            return;
        }
    }
    fn_7100507d24(reinterpret_cast<UnkGrabAttack_b58a3*>(self));
}
