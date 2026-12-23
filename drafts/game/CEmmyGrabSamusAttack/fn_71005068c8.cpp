// CEmmyGrabSamusAttack's unit (tools/tu_map.py): starts the grab. Reads the grab parameters from the
// character class, places the E.M.M.I. at the grab frame, plays the grab animation on both actors and
// hands the grab to the player's grabber. Names and layouts are placeholders.
#include <stdlib.h>

#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrId_71005077f8.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkTU811.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "base/global/timeline/CEvent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkStruct_71005077f8;
struct UnkGrabParams_l5068c8;

UnkGrabParams_l5068c8 fn_710050747c(UnkEmmyGrabAttack_A3_b67* self, f32 a, f32 b, f32 c, bool d);
void fn_710023307c(UnkActor* actor, const void* params, bool flag);
void fn_71010e4a78(void* camera, const void* data, f32 time);
u32 fn_7100510fc0(char* p0, char* p1);
void fn_7101156fe8(void* parts);
struct UnkGrabTunable_l5068c8 {
    u8 pad_0x0[0x5c];
    f32 field_0x5c;
};
extern UnkGrabTunable_l5068c8 g_tunable_emmy_ai_component;
extern char g_unk_71726de5c0[];
extern char g_unk_71726de700[];

struct UnkKindSource_l5068c8 {
    u8 pad_0x0[0x10];
    u32 kind;
};

// Where the grab stands: flags, then the grab point's position and two direction vectors.
struct UnkGrabParams_l5068c8 {
    u8 active;  // 0x0
    u8 snap;    // 0x1
    u8 camera;  // 0x2
    u8 pad_0x3[0x49];
    f32 pos[3];    // 0x4c
    f32 right[3];  // 0x58
    f32 up[3];     // 0x64
    f32 pad_0x70[7];
};

struct UnkWeakLink_l5068c8 {
    void* owner;  // 0x0
    void* fn;     // 0x8
    void* cb;     // 0x10
    WeakHandle* grabber;  // 0x18
};

struct UnkGrabAttack_l5068c8 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x28];
    UnkKindSource_l5068c8* kind_source;  // 0x38
    u8 pad_0x40[0xa0];
    u8 link_head[8];  // 0xe0
    UnkGrabAttack_l5068c8* link_self;  // 0xe8
    void* link_fn;                     // 0xf0
    WeakHandle* grabber;               // 0xf8
    u8 pad_0x100[0x5b0];
    u8 field_0x6b0;
    u8 pad_0x6b1[0x4f];
    UnkGrabParams_l5068c8 params;  // 0x700
    u8 pad_0x790[0x20];
    u8 field_0x7b0;
};

struct UnkHolder10_l5068c8 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;
};

struct UnkCharClass_l5068c8 {
    u8 pad_0x0[0x68];
    void* field_0x68;
    u8 pad_0x70[0x18];
    void* field_0x88;
};

// The owner's transform as written here: the three angles, scale and the flag word.
struct UnkOwnerView_l5068c8 {
    void** vtable;
    u8 pad_0x8[0x30];
    u8 xform[0x40];  // 0x38
    f32 angle[3];    // 0x78
    f32 scale[3];    // 0x84
    u32 flags;       // 0x90
};

struct UnkEffectBlock_l5068c8 {
    base::math::Matrix44 frame;
    u64 zero[3];
    u32 mode;
};

struct UnkPlayerView_l5068c8 {
    u8 pad_0x0[0x220];
    void* field_0x220;
    u8 pad_0x228[0x38];
    void* field_0x260;
    u8 pad_0x268[0x18];
    void* field_0x280;
};

struct UnkAnimSlot_l5068c8 {
    void** vtable;
    void* Query() { return reinterpret_cast<void* (*)(UnkAnimSlot_l5068c8*)>(vtable[0x2a8 / 8])(this); }
    void Apply(void* x) { reinterpret_cast<void (*)(UnkAnimSlot_l5068c8*, void*)>(vtable[0x2b0 / 8])(this, x); }
};

struct UnkOwnerParts_l5068c8 {
    u8 pad_0x0[0x1f8];
    UnkAnimSlot_l5068c8* field_0x1f8;
};

struct UnkEmmyAIView_l5068c8 {
    u8 pad_0x0[0x29ef0];
    u32 field_0x29ef0;
};

struct UnkRegistry_l5068c8 {
    void** entries;
    u32 count;
};

struct UnkEntry_l5068c8 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;
};

struct UnkOwnerEffects_l5068c8 {
    u8 pad_0x0[0x3b0];
    u8 field_0x3b0;
    u8 pad_0x3b1[0xf];
    u8 field_0x3c0;
};

static inline bool IsClass(base::reflection::ReflectedObject* o, const base::reflection::CClass* cls) {
    return fn_710009d50c(o->refl_GetDynamicClass(), cls);
}

static inline void SendMode(void* target, u64 hash, u64 kind, u32 value) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = value;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

static inline void PlayCharAnim(UnkActor* owner, u32 anim) {
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(owner->field_0x220), anim, 1000, false, false, -1.0f);
    fn_710117662c(reinterpret_cast<UnkActorTarget*>(fn_7100d7c990(owner)->field_0x220), anim, 1000, false, false, -1.0f);
}

void fn_71005068c8(UnkEmmyGrabAttack_A3_b67* attack, f32 a, f32 b, f32 c, bool d, bool e) {
    auto* self = reinterpret_cast<UnkGrabAttack_l5068c8*>(attack);
    self->field_0x6b0 = 0;
    auto* holder = static_cast<UnkHolder10_l5068c8*>(self->owner->field_0x260);
    auto* object = holder->object;
    UnkCharClass_l5068c8* grab = IsClass(object, fn_7100790104())
                                     ? reinterpret_cast<UnkCharClass_l5068c8*>(object)
                                     : nullptr;
    void* tunable = grab->field_0x68;
    if (self->kind_source && self->kind_source->kind == 3)
        tunable = static_cast<UnkCharClass_l5068c8*>(tunable)->field_0x88;
    self->params = fn_710050747c(attack, a, b, c, d);
    if (e)
        self->params.snap = 1;
    if (self->params.active) {
        fn_7100df31b8(g_unk_7101d47310, true, true, 1, base::global::CStrId::Empty(), true);
        if (self->params.camera) {
            if (void* camera = fn_7100defcec(g_unk_7101d47310))
                fn_71010e4a78(camera, g_unk_71726de5c0, 50.0f);
        } else if (auto* parts = reinterpret_cast<UnkOwnerParts_l5068c8*>(self->owner)->field_0x1f8) {
            if (void* x = parts->Query())
                reinterpret_cast<UnkOwnerParts_l5068c8*>(self->owner)->field_0x1f8->Apply(x);
        }
        base::math::Matrix44 frame;
        f32 cross[3] = {self->params.up[1] * self->params.right[2] - self->params.up[2] * self->params.right[1],
                        self->params.up[2] * self->params.right[0] - self->params.right[2] * self->params.up[0],
                        self->params.right[1] * self->params.up[0] - self->params.up[1] * self->params.right[0]};
        fn_71000769f0(&frame, cross, self->params.up, self->params.right, self->params.pos);
        if (self->params.snap) {
            UnkActor* actor = self->owner;
            UnkEffectBlock_l5068c8 block;
            block.frame = frame;
            block.zero[0] = block.zero[1] = block.zero[2] = 0;
            block.mode = 8;
            fn_710023307c(actor, &block, true);
            reinterpret_cast<UnkOwnerEffects_l5068c8*>(actor)->field_0x3c0 = 1;
            reinterpret_cast<UnkOwnerEffects_l5068c8*>(actor)->field_0x3b0 = 1;
            if (self->owner->field_0x218) {
                UnkEffectParams_b0117 params{};
                params.vtable = &g_unk_7101a24db8[2];
                params.field_0x38 = 1;
                fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 0);
            }
        }
        auto* owner = reinterpret_cast<UnkOwnerView_l5068c8*>(self->owner);
        base::math::Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&frame));
        if ((owner->flags & 0xc) == 8) {
            base::math::Vector3 scale = fn_7100076cec(reinterpret_cast<Transform*>(owner->xform));
            owner->scale[0] = scale.x;
            owner->scale[1] = scale.y;
            owner->scale[2] = scale.z;
            owner->flags |= 4;
        }
        owner->angle[0] = angles.x;
        owner->angle[1] = angles.y;
        owner->angle[2] = angles.z;
        owner->flags = (owner->flags & ~8u) | 2;
        u32 mode = 2;
        reinterpret_cast<void (*)(void*, void*, u32*)>(owner->vtable[0x118 / 8])(owner, owner->xform, &mode);
        reinterpret_cast<UnkOwnerEffects_l5068c8*>(owner)->field_0x3c0 = 1;

        base::math::CVector2D flat;
        base::math::CVector3D at = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
        fn_710007b430(&flat, &at);
        bool played = false;
        auto* list = reinterpret_cast<UnkRegistry_l5068c8*>(fn_71009088a0(nullptr));
        for (u32 i = 0; i < list->count && !played; ++i) {
            auto* entry = static_cast<UnkEntry_l5068c8*>(list->entries[i]);
            if (!entry || !entry->component)
                continue;
            if (!IsClass(entry->component, fn_71008fe62c()))
                continue;
            if (fn_7100a47e00(reinterpret_cast<UnkMagmaArea_b50*>(entry->component), &flat)) {
                PlayCharAnim(self->owner, 0xf);
                played = true;
            }
        }
        if (!played && g_tunable_emmy_ai_component.field_0x5c != 0.0f) {
            bool play = self->field_0x7b0;
            if (!play) {
                auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
                play = ai && IsClass(ai, fn_71004fa488());
            }
            if (!play)
                play = (f32)(rand() & 0x7fff) * 3.0517578125e-05 <= g_tunable_emmy_ai_component.field_0x5c;
            if (play)
                PlayCharAnim(self->owner, 0xe);
        }

        auto* ai = static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
        char* emmy = ai && IsClass(ai, fn_710053b934()) ? reinterpret_cast<char*>(ai) : nullptr;
        fn_7100540dd0(emmy);
        void* anim = self->owner->field_0x220;
        u32 kind = self->kind_source ? self->kind_source->kind : 14;
        UnkStrId_71005077f8 id = CEmmyGrabSamusAttack_BuildAnimationIdForKind(reinterpret_cast<UnkStruct_71005077f8*>(self), kind);
        StringPoolEntry* data = id.data;
        SendMode(anim, data->Key(), 0xf4061ff25a2163d6, 10);
        u64 key;
        if (!emmy || reinterpret_cast<UnkEmmyAIView_l5068c8*>(emmy)->field_0x29ef0 != 0) {
            key = data->Key();
        } else {
            ++data->reads;
            base::global::CRntString joined = CRntString_Concat(&data->string, reinterpret_cast<const base::global::CRntString*>(g_unk_71726de700));
            fn_7100066630(&key, &joined);
            CRntString_Destroy(&joined);
        }
        SendMode(anim, key, 0x7c5476647f60cdaa, 0);
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self->owner->field_0x1f0), false);
        auto* player = reinterpret_cast<UnkPlayerView_l5068c8*>(fn_7100dec788(g_unk_7101d47310));
        if (player->field_0x220)
            SendMode(player->field_0x220, data->Key(), 0xf4061ff25a2163d6, 10);
        if (player->field_0x280)
            fn_7101156fe8(player->field_0x280);
        if (void* grabber = player->field_0x260) {
            fn_710113d940(grabber, reinterpret_cast<UnkKraidGrab_b57a4*>(tunable), self->owner);
            self->link_self = self;
            self->link_fn = reinterpret_cast<void*>(fn_7100510fc0);
            if (self->grabber) {
                if (self->grabber->target)
                    fn_710117b3f0(self->grabber->target, self->link_head);
                ResetRef(&self->grabber);
            }
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&self->grabber);
            fn_7100316018(static_cast<UnkWeakTarget*>(grabber), ref);
            fn_710117b3e8(self->grabber ? self->grabber->target : nullptr, self->link_head);
        }
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
    fn_7100daeb50(g_unk_71726af0a8, 0, reinterpret_cast<const UnkGrabVec_b58a3*>(self->params.pos),
                  reinterpret_cast<const UnkGrabVec_b58a3*>(self->params.right));
    self->field_0x7b0 = 0;
}
