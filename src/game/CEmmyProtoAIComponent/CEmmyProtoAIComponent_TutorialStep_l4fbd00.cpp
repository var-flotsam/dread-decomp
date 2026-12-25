// CEmmyProtoAIComponent unit (tools/tu_map.py unit 791): the per-frame step of the prototype EMMI's grab
// tutorial. Marks the tutorial launched once the player is ahead, starts the slow-motion slide when the player
// is close, ends it when the player has got past, and counts down the push.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkDestructors.h"
#include "base/math/Matrix44.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/global/CRntVector.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::UnkRefPtrMember;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdInline;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkEntityWithSound;
void* fn_7100df6d84(UnkGameManager* gm);

// The property as a blackboard definition (game/UnkGameBlackboard.h): its qualified id at +0x10.
struct UnkProtoNamedId_A3_b66 : GameBBPropDef {
    u64 field_0x8;
    CGameBBPropID qid;
};

struct UnkEmmyProtoAI_l4fb4ec;
void fn_71004fb4ec(UnkEmmyProtoAI_l4fb4ec* self, bool on);
void fn_71004fd8cc();

struct UnkCollisionContainer_l864e34;
struct UnkShape;
struct UnkMtx44;
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);

// The tunables: the distance the player must get past the EMMI by.
struct UnkEmmyProtoTunables_l4fbd00 {
    u8 pad_0x0[0x228];
    f32 pass_distance;  // 0x228
};
extern UnkEmmyProtoTunables_l4fbd00 g_tunable_emmy_proto_ai_component;

// The game manager's slow-motion callback.
struct UnkSlomoManager_l4fbd00 {
    u8 pad_0x0[0x720];
    void* callback_owner;  // 0x720
    void (*callback)();    // 0x728
};

struct UnkEmmyProtoHit_l4fbd00 {
    void** vtable;
    u8 pad_0x8[0x150];
    UnkShape* shape;  // 0x158

    const UnkMtx44* Transform() {
        return reinterpret_cast<const UnkMtx44* (*)(UnkEmmyProtoHit_l4fbd00*)>(vtable[0x70 / 8])(this);
    }
};

struct UnkEmmyProtoPart_l4fbd00 {
    u8 pad_0x0[0x10];
    s32 id;  // 0x10
    u8 pad_0x14[0x1e4];
    u8 timer[8];  // 0x1f8
};

struct UnkEmmyProtoParts_l4fbd00 {
    void** vtable;
    u8 pad_0x8[0x2d10];
    base::UnkCountedArray<UnkEmmyProtoPart_l4fbd00*, 16> parts;  // 0x2d18

    UnkEmmyProtoHit_l4fbd00* Hit() {
        return reinterpret_cast<UnkEmmyProtoHit_l4fbd00* (*)(UnkEmmyProtoParts_l4fbd00*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkEmmyProtoMove_l4fbd00 {
    u8 pad_0x0[0x70];
    f32 dir[3];  // 0x70
};

struct UnkEmmyProtoActor_l4fbd00 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x1a0];
    UnkEmmyProtoParts_l4fbd00* parts;  // 0x208
    u8 pad_0x210[0x8];
    UnkEmmyProtoMove_l4fbd00* move;  // 0x218
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x70];
    void* pushable;  // 0x298
    UnkCollisionContainer_l864e34* collision;  // 0x2a0

    f32 X() const { return transform[0][3]; }
    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
};
static_assert(__builtin_offsetof(UnkEmmyProtoActor_l4fbd00, parts) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkEmmyProtoActor_l4fbd00, collision) == 0x2a0, "layout");

static inline UnkEmmyProtoActor_l4fbd00* TargetOf(UnkEmmyProtoActor_l4fbd00* actor) {
    return reinterpret_cast<UnkEmmyProtoActor_l4fbd00*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)));
}

// What the hit test found: two references, an id, three vectors and the hit's data.
struct UnkEmmyProtoHitRecord_l4fbd00 {
    UnkRefPtrMember object;
    UnkRefPtrMember other;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkEmmyProtoHitRecord_l4fbd00()
        : object{nullptr}, other{nullptr}, id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f), field_0x38(0), flags(0), field_0x40(0) {}
};

// The collision query the hit test fills.
struct UnkEmmyProtoQuery_l4fbd00 {
    void** vtable;
    UnkEmmyProtoHitRecord_l4fbd00 hit;

    UnkEmmyProtoQuery_l4fbd00() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkEmmyProtoQuery_l4fbd00() { vtable = g_unk_7101a20ed8 + 2; }
};

// The kind-5 push block: the push direction and its flags.
struct UnkEmmyProtoPush_l4fbd00 {
    void** vtable;
    f32 dir[3];  // 0x8
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkEmmyProtoState_l4fbd00 {
    bool active;  // 0x29f26
    u8 pad_0x1[0x7e1];
    bool sliding;  // 0x2a708
    bool tutorial;  // 0x2a709
    u8 pad_0x7e4;
    bool slomo;  // 0x2a70b
};

struct UnkEmmyProtoGrab_l4fbd00 {
    void* handle;  // 0x2a710
    u8 pad_0x8[0x10];
    f32 cooldown;  // 0x2a728
};

struct UnkEmmyProtoAI_l4fbd00 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEmmyProtoActor_l4fbd00* owner;  // 0x30
    u8 pad_0x38[0x29418 - 0x38];
    u8 slide_timer[0x29f26 - 0x29418];  // 0x29418
    UnkEmmyProtoState_l4fbd00 state;  // 0x29f26
    u8 pad_0x2a70c[4];
    UnkEmmyProtoGrab_l4fbd00 grab;  // 0x2a710

    bool CanGrab() { return reinterpret_cast<bool (*)(UnkEmmyProtoAI_l4fbd00*)>(vtable[0x818 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyProtoAI_l4fbd00, grab) == 0x2a710, "layout");

static inline CGameBBPropID& TutoLaunchedId() {
    UnkProtoNamedId_A3_b66& def = reinterpret_cast<UnkProtoNamedId_A3_b66&>(g_unk_71726dd158);
    if (def.qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&def.qid, &def, g_empty_str_id);
    return def.qid;
}

// CLEANUP(steering): inlining: the StrIdInline path constructor is inlined here (always_inline)
void fn_71004fbd00(UnkEmmyProtoAI_l4fbd00* self, f32 dt) {
    UnkEmmyProtoState_l4fbd00* state = &self->state;
    fn_710054d16c(reinterpret_cast<UnkEmmyAI_l54d16c*>(self), dt);
    UnkEmmyProtoActor_l4fbd00* target = TargetOf(self->owner);
    bool ahead = false;
    if (target) {
        Vector3 pos = self->owner->Position();
        Vector3 target_pos = target->Position();
        ahead = target_pos.x > pos.x;
    }
    UnkEmmyProtoGrab_l4fbd00* grab = &self->grab;
    if (state->sliding) {
        bool running = fn_710002fb70(self->slide_timer) || state->active;
        if (ahead || !running)
            state->sliding = false;
    }

    if (ahead && self->CanGrab() && state->tutorial) {
        UnkGameManager* gm = g_unk_7101d47310;
        const CStrId& section = *static_cast<const CStrId*>(fn_7100df6d84(gm));
        CBlackboard& blackboard = g_unk_7101d47310->field_0x968;
        CGameBBPropID& id = TutoLaunchedId();
        bool launched = true;
        if (CBlackboard::CSection* s = fn_71010472e0(&blackboard, section)) {
            if (!blackboard.field_0xe8) {
                UnkTypedValue v;
                v.type = base::reflection::ValueType<bool>();
                v.value = &launched;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&id), &v);
            }
        }
        if (grab->handle) {
            fn_71004fd510(static_cast<base::DeferredSet<void>*>(grab->handle), grab);
            grab->handle = nullptr;
        }
    }

    if (state->tutorial) {
        if (UnkEmmyProtoPart_l4fbd00* part = base::FindState(TargetOf(self->owner)->parts->parts, 3)) {
            if (!state->slomo && __builtin_fabsf(self->owner->X() - target->X()) < 220.0f) {
                fn_71004fb4ec(reinterpret_cast<UnkEmmyProtoAI_l4fb4ec*>(self), true);
                {
                    UnkGameManager* game = g_unk_7101d47310;
                    CRntString name("s");
                    fn_7100df6d3c(game, &name, 0.2f, 0.3f);
                }
                auto* manager = reinterpret_cast<UnkSlomoManager_l4fbd00*>(g_unk_7101d47310);
                manager->callback_owner = self;
                manager->callback = fn_71004fd8cc;

                // The slow-motion slide, played at the EMMI's position.
                static UnkSoundDesc s_desc;
                s_desc.kind.field_0x0 = 0;
                s_desc.path = CFilePathStrId(StrIdInline(), "actors/samus/slomoslide.wav", true);
                s_desc.field_0x6d = true;
                Vector3 pos = self->owner->Position();
                s_desc.position[0] = pos.x;
                s_desc.position[1] = pos.y;
                s_desc.position[2] = pos.z;
                s_desc.field_0x38 = 1.5f;
                s_desc.field_0x3c = 3001.0f;
                s_desc.field_0x40 = 3000.0f;
                s_desc.field_0x44 = 1.0f;
                fn_7100d7c2f0(reinterpret_cast<UnkEntityWithSound*>(self->owner),
                              reinterpret_cast<const u32*>(&s_desc), false, true, true);
                state->slomo = true;
            }
            bool hit = false;
            if (UnkEmmyProtoHit_l4fbd00* shape = target->parts->Hit()) {
                UnkEmmyProtoQuery_l4fbd00 query;
                hit = fn_7100864e34(self->owner->collision, 0x100000, shape->shape, shape->Transform(), &query, 0);
            }
            if (fn_710002fb70(part->timer)) {
                if (hit)
                    fn_710002ffb4(reinterpret_cast<UnkGuiKeyList*>(part->timer), &TutoLaunchedId().id);
            } else {
                Vector3 pos = self->owner->Position();
                Vector3 target_pos = TargetOf(self->owner)->Position();
                const Matrix44& facing = fn_710002614c(reinterpret_cast<const Matrix44*>(target->transform));
                if ((facing.m[2] < 0.0f && pos.x > target_pos.x) || (facing.m[2] > 0.0f && pos.x < target_pos.x)) {
                    if (__builtin_fabsf(pos.x - target_pos.x) > g_tunable_emmy_proto_ai_component.pass_distance) {
                        fn_71004fb4ec(reinterpret_cast<UnkEmmyProtoAI_l4fb4ec*>(self), false);
                        state->tutorial = false;
                        fn_7101178e08(TargetOf(self->owner)->animation, 0x10, false, false, -1.0f);
                    }
                }
            }
        }
    }

    if (grab->cooldown > 0.0f) {
        grab->cooldown -= dt;
        if (grab->cooldown < 0.0f) {
            grab->cooldown = 0.0f;
            return;
        }
        UnkEmmyProtoActor_l4fbd00* owner = self->owner;
        if (owner->pushable && owner->move) {
            UnkEmmyProtoPush_l4fbd00 push;
            push.field_0x1c = 0;
            push.field_0x20 = 0;
            push.field_0x28 = 0;
            push.field_0x30 = 0;
            push.vtable = g_unk_7101a25b10 + 2;
            push.kind = 5;
            push.field_0x39 = 0;
            push.field_0x3d = 0;
            push.field_0x3a = 1;
            push.field_0x3b = 1;
            push.dir[0] = owner->move->dir[0];
            push.dir[1] = owner->move->dir[1];
            push.dir[2] = owner->move->dir[2];
            push.field_0x14 = 1;
            fn_71006f4b0c(owner->pushable, &push, 1);
        }
    }
}

struct UnkMlogMessage_l4fc568 {
    u32 kind;
    base::global::CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_l4fc568(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
};

struct UnkTutorialHolder_l4fc568 {
    u8 pad_0x0[0x10];
    UnkTutorialComposition* composition;  // 0x10
};

struct UnkEmmyProto_l4fc568 {
    u8 pad_0x0[0x2a708];
    bool slideTutoShown;  // 0x2a708
};

// Shows the floor-slide tutorial and logs its message (kind 2) to the game manager's callback set at +0x2128.
// In this file because its static id and guard lie between s_desc and its guard in the unit's merged globals.
// CLEANUP(steering): offset-form: the game manager's callback set at +0x2128, a member not named there yet
void CEmmyProtoAIComponent_ShowFloorSlideTutorial(UnkEmmyProto_l4fc568* self, bool show) {
    if (!show)
        return;
    UnkTutorialHolder_l4fc568* holder = static_cast<UnkTutorialHolder_l4fc568*>(g_unk_7101d47310->field_0x2270);
    if (!holder)
        return;
    UnkTutorialComposition* composition = holder->composition;
    if (!composition)
        return;
    self->slideTutoShown = true;
    static CStrId s_tutorial("#CAVE_EMMY_PROTO_FLOOR_SLIDE_TUTO", true);
    fn_7100b88f10(composition, &s_tutorial);
    UnkMlogMessage_l4fc568 message(2, CStrId("#MLOG_TUTO_EMMY_SLIDE", true));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128,
                  reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    message.args.Free();
}
