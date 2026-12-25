// CChozoRobotSoldierCannonShotAttack's unit: its update. After the base update it ends the attack when the
// recoil track is gone, may switch to a dash slash, counts down the shot timer and sends the shot actions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU394.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkSoldierAI_l474760;
bool fn_7100474760(UnkSoldierAI_l474760* self, Vector3* out);

// A node of the list below: its link to the next node is at +8.
struct UnkCannonShotNode_l465598 {
    u64 field_0x0;
    UnkCannonShotNode_l465598* next;
};

// A list of nodes freed through the allocator.
struct UnkCannonShotNodeList_l465598 : base::UnkVtableList<void> {
    ~UnkCannonShotNodeList_l465598() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkCannonShotNode_l465598* n = static_cast<UnkCannonShotNode_l465598*>(head);
        while (n) {
            UnkCannonShotNode_l465598* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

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

// The query an attack check takes: built by fn_71002c6f80 from the actor and the attacks started last.
struct UnkCannonShotQuery_l465598 {
    UnkCannonShotRef_l465598 ref;
    f32 field_0x8;
    f32 distance;  // 0xc
    u8 pad_0x10[0x18];
    UnkCannonShotNodeList_l465598 nodes;  // 0x28

    UnkCannonShotQuery_l465598(UnkActor* actor, void* history) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, history);
    }
};

// The AI's dash slash attack: its slot 0x58 checks whether it can start with a query.
struct UnkDashSlash_l465598 {
    void** vtable;

    bool CanStart(UnkCannonShotQuery_l465598* query, u32 mode) {
        return reinterpret_cast<bool (*)(UnkDashSlash_l465598*, UnkCannonShotQuery_l465598*, u32)>(
            vtable[0x58 / 8])(this, query, mode);
    }
};

struct UnkCannonShotAI_l465598 {
    u8 pad_0x0[0x1140];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 history[0x138b0];              // 0x1168
    UnkDashSlash_l465598 dash_slash;  // 0x14a18
};
static_assert(__builtin_offsetof(UnkCannonShotAI_l465598, dash_slash) == 0x14a18, "layout");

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

// The turn parameters handed to the navigation (kind 5).
struct UnkCannonShotTurnParams_l465598 {
    void** vtable;
    Vector3 target;   // 0x8
    bool has_target;  // 0x14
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

struct UnkCannonTurn;

struct UnkCannonShotAttack_l465598 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28];
    f32 field_0x38;
    u8 pad_0x3c[0xc];
    f32 timer;  // 0x48: until the next shot
    bool in_line_of_fire;
    u8 pad_0x4d[3];
    u8 ignored[0xd];  // 0x50
    bool field_0x5d;
    u8 pad_0x5e;
    bool field_0x5f;
    UnkCannonShotSource_l465598* source;  // 0x60
    bool wants_dash_slash;                // 0x68

    UnkAnimationComponent* Animation() const { return static_cast<UnkAnimationComponent*>(owner->field_0x220); }
};
static_assert(__builtin_offsetof(UnkCannonShotAttack_l465598, wants_dash_slash) == 0x68, "layout");

void fn_7100466b80(UnkCannonShotAttack_l465598* self);
void fn_7100465bf4(UnkCannonTurn* self, f32 dt);
void fn_7100465d98(UnkCannonShotAttack_l465598* self, f32 dt);

static inline Vector3 PositionOf(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_7100465598(UnkCannonShotAttack_l465598* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    if (self->field_0x5d) {
        UnkAnimationComponent* animation = self->Animation();
        if (!animation || !fn_710117b348(animation, fn_7100c471f8()))
            fn_7100466b80(self);
    }

    if (!self->wants_dash_slash && self->field_0x5f && self->owner->field_0x278 && self->source &&
        self->source->actor) {
        UnkActor* target = fn_7100d7c990(self->owner);
        // The target and the owner are on the same side of the source.
        const Vector3 target_position = PositionOf(target);
        const Vector3 source = PositionOf(self->source->actor);
        const Vector3 position = PositionOf(self->owner);
        if (Dot(target_position - source, position - source) >= 0.0f) {
            UnkCannonShotState_l465598* state = static_cast<UnkCannonShotState_l465598*>(target->field_0x208);
            if (state && state->field_0x2d08 && state->field_0x2d08->state == 3)
                self->wants_dash_slash = true;
        }
    }

    ReflectedObject* component = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710046ea2c()))
        return;
    UnkCannonShotAI_l465598* ai = reinterpret_cast<UnkCannonShotAI_l465598*>(component);

    if (self->wants_dash_slash && fn_710117b348(self->Animation(), fn_7100c103a8())) {
        UnkCannonShotQuery_l465598 query(self->owner, ai->history);
        query.field_0x8 = query.distance =
            fabsf(self->owner->field_0x44 - fn_7100d7c990(self->owner)->field_0x44);
        UnkDashSlash_l465598* dash_slash = &ai->dash_slash;
        if (dash_slash->CanStart(&query, ai->mode)) {
            reinterpret_cast<UnkCannonShotAttackComponent_l465598*>(self->owner->field_0x278)->vf_0x178();
            static base::global::CStrId s_name("attackdashslashfromcannonshot", true);
            fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(self->owner->field_0x278), dash_slash, false, 0,
                          &s_name, -1.0f);
        }
    }

    if (self->timer > 0.0f && self->Animation() && self->owner->field_0x1f0) {
        if (fn_710117b348(self->Animation(), fn_7100c471f8()))
            return;
        self->timer -= dt;
        if (!(self->timer <= 0.0f))
            return;
        Vector3 direction(0.0f, 0.0f, 0.0f);
        const bool found = fn_7100474760(reinterpret_cast<UnkSoldierAI_l474760*>(ai), &direction);
        UnkAnimationComponent* shooter = self->Animation();
        switch (static_cast<u32>(found)) {
        case 0:
            // Declared ahead of later case labels (no lifetime markers): each request keeps its own slots.
            base::reflection::UnkReflTypeIdArg mode, layers;
            mode.id = 0;
            layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(shooter, 0x984da61a47a2a7a1, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &layers);
            break;
        case 1:
            base::reflection::UnkReflTypeIdArg found_mode, found_layers;
            found_mode.id = 0;
            found_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(shooter, 0xe50ff0ea4c40d857, 0xf4061ff25a2163d6, &found_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &found_layers);
            break;
        default:
            break;
        }
        if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai))) {
            UnkCannonShotTurnParams_l465598 params;
            params.field_0x30 = 0;
            params.field_0x20 = 0;
            params.field_0x28 = 0;
            params.vtable = g_unk_7101a25b10 + 2;
            params.field_0x39 = 0;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.kind = 5;
            params.field_0x18 = 0;
            params.field_0x1c = true;
            params.target = direction;
            params.has_target = true;
            fn_71006f4b0c(navigation, &params, 1);
        }
        return;
    }

    if (!self->Animation() || fn_710117ae38(self->Animation(), 0x984da61a47a2a7a1, false) ||
        fn_710117ae38(self->Animation(), 0xe50ff0ea4c40d857, false) ||
        fn_710117ae38(self->Animation(), 0x29c0a7b92ebd197a, false) ||
        fn_710117ae38(self->Animation(), 0x25c94b5378a5d65e, false))
        return;
    if (!self->field_0x5d && self->field_0x38 <= 0.0f && self->timer <= 0.0f)
        self->timer = 0.06f;
    Vector3 position(self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64);
    self->in_line_of_fire = fn_7100464be8(reinterpret_cast<UnkLineOfFire_l477e48*>(self), &position, self->ignored, 0);
    fn_7100465bf4(reinterpret_cast<UnkCannonTurn*>(self), dt);
    fn_7100465d98(self, dt);
}
