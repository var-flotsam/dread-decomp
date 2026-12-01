// CChozoRobotSoldierCannonShotAttack's unit: its update. After the base update it ends the attack when the
// recoil track is gone, may switch to a dash slash, counts down the shot timer and sends the shot tracks.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/UnkVtableList.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkSpitAttack.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

using base::math::CVector3D;

const base::reflection::CClass* fn_7100c471f8();  // CCharClassRecoilTrack::refl_GetClass
const base::reflection::CClass* fn_7100c103a8();  // CCharClassChozoRobotSoldierAllowForcedDashSlashTrack::refl_GetClass

struct UnkSoldierAI_l474760;
bool fn_7100474760(UnkSoldierAI_l474760* self, CVector3D* out);

// A counted reference released on destruction.
struct UnkCannonShotRef_l465598 {
    UnkRefObject* p;
    ~UnkCannonShotRef_l465598() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// A list of nodes (link at +8) freed through the allocator.
struct UnkCannonShotNodeList_l465598 : base::UnkVtableList<void> {
    ~UnkCannonShotNodeList_l465598() {
        vtable = g_unk_7101a21540 + 0x10;
        void* n = head;
        while (n) {
            void* next = *reinterpret_cast<void**>(static_cast<char*>(n) + 8);
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkCannonShotQuery_l465598 {
    UnkCannonShotRef_l465598 ref;
    f32 distance[2];  // 0x8
    u8 pad_0x10[0x18];
    UnkCannonShotNodeList_l465598 nodes;  // 0x28

    UnkCannonShotQuery_l465598(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};

// The AI's set of attacks: its slot 0x58 checks whether an attack can start with a query.
struct UnkCannonShotAttacks_l465598 {
    void** vtable;

    bool CanStart(UnkCannonShotQuery_l465598* query, u32 mode) {
        return reinterpret_cast<bool (*)(UnkCannonShotAttacks_l465598*, UnkCannonShotQuery_l465598*, u32)>(vtable[0x58 / 8])(
            this, query, mode);
    }
};

struct UnkCannonShotAI_l465598 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1140 - 0x8];
    u32 field_0x1140;
    u8 pad_0x1144[0x1168 - 0x1144];
    u8 field_0x1168[0x14a18 - 0x1168];  // the attack parameters
    UnkCannonShotAttacks_l465598 attacks;  // 0x14a18
};

struct UnkCannonShotAttackComponent_l465598 {
    void** vtable;

    void vf_0x178() { reinterpret_cast<void (*)(UnkCannonShotAttackComponent_l465598*)>(vtable[0x178 / 8])(this); }
};

struct UnkCannonShotStateInner_l465598 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkCannonShotState_l465598 {
    u8 pad_0x0[0x2d08];
    UnkCannonShotStateInner_l465598* field_0x2d08;
};

struct UnkCannonShotSource_l465598 {
    u8 pad_0x0[0x10];
    UnkActor* actor;
};

struct UnkCannonShotMoveParams_l465598 {
    void** vtable;
    CVector3D target;  // 0x8
    bool has_target;   // 0x14
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkCannonShotAttack_l465598 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28];
    f32 field_0x38;
    u8 pad_0x3c[0xc];
    f32 timer;  // 0x48
    bool field_0x4c;
    u8 pad_0x4d[3];
    u8 field_0x50[0xd];
    bool field_0x5d;
    u8 pad_0x5e;
    bool field_0x5f;
    UnkCannonShotSource_l465598* field_0x60;
    bool dash_slash;  // 0x68
};

void fn_7100466b80(UnkCannonShotAttack_l465598* self);
bool fn_7100464be8(UnkCannonShotAttack_l465598* self, CVector3D* pos, void* out, bool flag);
void fn_7100465bf4(UnkCannonShotAttack_l465598* self, f32 dt);
void fn_7100465d98(UnkCannonShotAttack_l465598* self, f32 dt);

void fn_7100465598(UnkCannonShotAttack_l465598* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    if (self->field_0x5d) {
        UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (!animation || !fn_710117b348(animation, fn_7100c471f8()))
            fn_7100466b80(self);
    }

    if (!self->dash_slash && self->field_0x5f) {
        UnkActor* owner = self->owner;
        if (owner->field_0x278 && self->field_0x60 && self->field_0x60->actor) {
            UnkActor* target = fn_7100d7c990(owner);
            UnkActor* source = self->field_0x60->actor;
            UnkActor* me = self->owner;
            f32 dot = (target->field_0x44 - source->field_0x44) * (me->field_0x44 - source->field_0x44) +
                      (target->field_0x54 - source->field_0x54) * (me->field_0x54 - source->field_0x54) +
                      (target->field_0x64 - source->field_0x64) * (me->field_0x64 - source->field_0x64);
            if (dot >= 0.0f) {
                UnkCannonShotState_l465598* state = static_cast<UnkCannonShotState_l465598*>(target->field_0x208);
                if (state && state->field_0x2d08 && state->field_0x2d08->state == 3)
                    self->dash_slash = true;
            }
        }
    }

    UnkCannonShotAI_l465598* ai = static_cast<UnkCannonShotAI_l465598*>(self->owner->field_0x240);
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c()))
        return;

    if (self->dash_slash &&
        fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), fn_7100c103a8())) {
        UnkCannonShotQuery_l465598 query(self->owner, ai->field_0x1168);
        UnkActor* owner = self->owner;
        f32 x = owner->field_0x44;
        UnkActor* target = fn_7100d7c990(owner);
        UnkCannonShotAttacks_l465598* attacks = &ai->attacks;
        query.distance[0] = query.distance[1] = __builtin_fabsf(x - target->field_0x44);
        if (attacks->CanStart(&query, ai->field_0x1140)) {
            reinterpret_cast<UnkCannonShotAttackComponent_l465598*>(self->owner->field_0x278)->vf_0x178();
            static base::global::CStrId s_name("attackdashslashfromcannonshot", true);
            fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(self->owner->field_0x278), attacks, false, 0,
                          &s_name, -1.0f);
        }
    }

    bool counting = self->timer > 0.0f;
    UnkActor* owner = self->owner;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (!animation)
        return;
    if (counting && owner->field_0x1f0) {
        if (fn_710117b348(animation, fn_7100c471f8()))
            return;
        self->timer -= dt;
        if (!(self->timer <= 0.0f))
            return;
        // Declared past a goto (no lifetime markers), so it keeps its own slot.
        goto shot;
        CVector3D direction;
    shot:
        direction = {0.0f, 0.0f, 0.0f};
        bool found = fn_7100474760(reinterpret_cast<UnkSoldierAI_l474760*>(ai), &direction);
        void* track = self->owner->field_0x220;
        if (found)
            UnkSpitSend(track, 0xe50ff0ea4c40d857, 0xf4061ff25a2163d6);
        else
            UnkSpitSend(track, 0x984da61a47a2a7a1, 0xf4061ff25a2163d6);
        if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai))) {
            UnkCannonShotMoveParams_l465598 params;
            params.field_0x30 = 0;
            params.field_0x20 = 0;
            params.field_0x28 = 0;
            params.vtable = g_unk_7101a25b10 + 2;
            params.target = direction;
            params.kind = 5;
            params.field_0x39 = 0;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.field_0x18 = 0;
            params.field_0x1c = true;
            params.has_target = true;
            fn_71006f4b0c(navigation, &params, 1);
        }
        return;
    }

    if (fn_710117ae38(animation, 0x984da61a47a2a7a1, false))
        return;
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xe50ff0ea4c40d857, false))
        return;
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0x29c0a7b92ebd197a, false))
        return;
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0x25c94b5378a5d65e, false))
        return;
    if (!self->field_0x5d && self->field_0x38 <= 0.0f && self->timer <= 0.0f)
        self->timer = 0.06f;
    UnkActor* me = self->owner;
    CVector3D pos = {me->field_0x44, me->field_0x54, me->field_0x64};
    self->field_0x4c = fn_7100464be8(self, &pos, self->field_0x50, false);
    fn_7100465bf4(self, dt);
    fn_7100465d98(self, dt);
}
