// CEmmyAIComponent's unit (tools/tu_map.py unit 811): the E.M.M.I. AI's reset. After the base reset it
// leaves state 1, sends the owner's character class a fixed request, registers itself with the managers,
// clears its targeting state, re-registers its two callbacks and creates its scene object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CEmmyOverrideDeathPositionDef.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/UnkTU39.h"
#include "game/UnkTU794.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::DeferredSet;

struct UnkHeatableShieldMap_A5_b66;
struct UnkSceneNode;
struct UnkSceneObjectSub;
struct UnkSlotList_ldac964;
struct UnkSlotActor_ldac964;

void fn_710086c7a8(UnkHeatableShieldMap_A5_b66* self, const u64* key, bool value);
void fn_7100dac964(UnkSlotList_ldac964* self, UnkSlotActor_ldac964* actor);
char* fn_7100287904(char* p0, char* p1);
void fn_7100148130(void* scene, u32 slot, u32 a, u32 b, u32 c);
void fn_71001bfd44(UnkSceneObjectSub* self, u32 index, u32 value);
extern char g_unk_71726e1f90[] __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726e1f60 __attribute__((visibility("hidden")));

// A navigation point (fn_7100287598 builds an empty one).
struct UnkNavPoint_l548120 {
    u32 raw[3];
    UnkNavPoint_l548120() { fn_7100287598(reinterpret_cast<UnkNavMeshHit*>(this)); }
    ~UnkNavPoint_l548120() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

// One side of a cell of the mesh.
struct UnkNavCell_l548120 {
    u16 id;
    u8 side;

    UnkNavCell_l548120() {}
};

// A navigation target: a cell and side and a position, built from a point.
struct UnkNavTarget_l548120 : UnkNavCell_l548120 {
    base::math::Vector3 position;
    explicit UnkNavTarget_l548120(const UnkNavPoint_l548120& point) {
        fn_7100287904(reinterpret_cast<char*>(this), const_cast<char*>(reinterpret_cast<const char*>(&point)));
    }
    ~UnkNavTarget_l548120() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};
static_assert(sizeof(UnkNavTarget_l548120) == 0x10, "UnkNavTarget_l548120 layout");

// Where the E.M.M.I. is heading on the navigation mesh.
struct UnkEmmyGoal_l548120 {
    u64 field_0x0;
    UnkNavTarget_l548120 target;  // 0x8

    // Points the goal at no place.
    void Clear() {
        field_0x0 = 0;
        target = UnkNavTarget_l548120(UnkNavPoint_l548120());
    }
};

// What the E.M.M.I. keeps about its target.
struct UnkEmmyTargeting_l548120 {
    bool field_0x0;
    f32 field_0x4[3];
    f32 field_0x10[3];
    u8 pad_0x1c[0x28 - 0x1c];
    u64 field_0x28;
    u32 field_0x30;
    UnkEmmyGoal_l548120 goal;  // 0x38

    void Reset() {
        field_0x0 = false;
        field_0x4[0] = 0.0f;
        field_0x4[1] = 0.0f;
        field_0x4[2] = 0.0f;
        field_0x10[0] = -3.40282347e+38f;
        field_0x10[1] = -3.40282347e+38f;
        field_0x10[2] = -3.40282347e+38f;
        field_0x28 = 0;
        field_0x30 = 0;
        goal.Clear();
    }
};
static_assert(__builtin_offsetof(UnkEmmyTargeting_l548120, goal) == 0x38, "layout");

struct UnkEmmyFlagged_l548120 {
    u8 pad_0x0[0x8];
    bool flag;
};

struct UnkEmmyState_l548120 {
    void** vtable;

    UnkEmmyFlagged_l548120* vf_0xd8() {
        return reinterpret_cast<UnkEmmyFlagged_l548120* (*)(UnkEmmyState_l548120*)>(vtable[0xd8 / 8])(this);
    }
};

// The charge tunable's word at +0x78.
struct UnkEmmyTunable_l548120 {
    u8 pad_0x0[0x78];
    u32 field_0x78;
};

using UnkSetCallback_l548120 = base::DeferredCallback<void*>;
static_assert(sizeof(UnkSetCallback_l548120) == 0x18, "DeferredCallback layout");

// An entry as a set sees it: the set it is in, null when it is in none.
struct UnkSetEntry_l548120 {
    DeferredSet<void>* owner;

    // Takes the entry out of the set it is in.
    void Leave() {
        if (owner) {
            fn_71004f3ea4(owner, this);
            owner = nullptr;
        }
    }
    void Join(DeferredSet<void>* set) {
        owner = set;
        fn_71004f3cf0(set, this);
    }
};

static inline UnkSetEntry_l548120* EntryOf(UnkSetCallback_l548120* callback) {
    return reinterpret_cast<UnkSetEntry_l548120*>(callback);
}

struct UnkEmmyAI_l548120 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14779 - 0x38];
    bool field_0x14779;
    u8 pad_0x1477a[0x14b80 - 0x1477a];
    UnkEmmyTargeting_l548120 targeting;  // 0x14b80
    u8 pad_0x14bd0[0x14bf0 - 0x14bd0];
    UnkSceneObject* scene;  // 0x14bf0
    f32 field_0x14bf8;
    u8 pad_0x14bfc[0x14c24 - 0x14bfc];
    f32 field_0x14c24;
    u8 pad_0x14c28[0x14c38 - 0x14c28];
    u64 field_0x14c38;
    u8 pad_0x14c40[0x14c48 - 0x14c40];
    u32 field_0x14c48;
    u32 field_0x14c4c;
    u32 field_0x14c50;
    u8 pad_0x14c54[0x14c58 - 0x14c54];
    u16 field_0x14c58;
    u8 pad_0x14c5a[0x14c60 - 0x14c5a];
    WeakHandle* handle;  // 0x14c60
    u8 pad_0x14c68[0x27720 - 0x14c68];
    bool barrier_up;  // 0x27720
    u8 pad_0x27721[0x29380 - 0x27721];
    DeferredSet<void> set_a;            // 0x29380
    UnkSetCallback_l548120 callback_a;  // 0x29400
    u8 pad_0x29418[0x29448 - 0x29418];
    DeferredSet<void> set_b;            // 0x29448
    UnkSetCallback_l548120 callback_b;  // 0x294c8
    u8 pad_0x294e0[0x29ee0 - 0x294e0];
    UnkEmmyState_l548120* state;  // 0x29ee0
    u8 pad_0x29ee8[0x29eec - 0x29ee8];
    u32 field_0x29eec;
    s32 field_0x29ef0;
    u8 pad_0x29ef4[0x2a250 - 0x29ef4];
    u32 field_0x2a250;
    u8 pad_0x2a254[0x2a258 - 0x2a254];
    bool field_0x2a258;
    u8 pad_0x2a259[0x2a368 - 0x2a259];
    u16 field_0x2a368;
    u8 pad_0x2a36a[0x2a36c - 0x2a36a];
    u32 field_0x2a36c;
    u8 pad_0x2a370[0x2a378 - 0x2a370];
    u8 field_0x2a378[0x2a6b4 - 0x2a378];
    u32 field_0x2a6b4;

    void vf_0x850() { reinterpret_cast<void (*)(UnkEmmyAI_l548120*)>(vtable[0x850 / 8])(this); }
    void vf_0x858() { reinterpret_cast<void (*)(UnkEmmyAI_l548120*)>(vtable[0x858 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l548120, targeting) == 0x14b80, "UnkEmmyAI_l548120 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l548120, handle) == 0x14c60, "UnkEmmyAI_l548120 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l548120, callback_a) == 0x29400, "UnkEmmyAI_l548120 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l548120, callback_b) == 0x294c8, "UnkEmmyAI_l548120 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l548120, field_0x2a6b4) == 0x2a6b4, "UnkEmmyAI_l548120 layout");

static inline UnkSceneNode* Node_l548120(UnkSceneObject* object) {
    return object ? reinterpret_cast<UnkSceneNode*>(reinterpret_cast<char*>(object) + 8) : nullptr;
}

void fn_7100548120(UnkEmmyAI_l548120* self) {
    fn_71003695b8(reinterpret_cast<UnkBehaviorTreeAI*>(self));
    fn_710002fa90(self->field_0x2a378);
    self->field_0x29eec = 0;
    if (self->field_0x29ef0) {
        self->field_0x29ef0 = 0;
        self->vf_0x850();
    }
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    if (void* track = self->owner->field_0x220) {
        mode.id = 0x80;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(track, 0xe27a4a9050c8ea64, 0x7c5476647f60cdaa, &mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_end, &mask);
    }
    if (UnkDoorLifePart_b56* part = fn_71005012bc(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->owner)))
        fn_710086c7a8(reinterpret_cast<UnkHeatableShieldMap_A5_b66*>(part),
                      reinterpret_cast<const u64*>(g_unk_71726e1f90), true);
    fn_7100dac964(reinterpret_cast<UnkSlotList_ldac964*>(g_unk_71726af0a8),
                  reinterpret_cast<UnkSlotActor_ldac964*>(self));
    fn_7100de9540(g_unk_7101d47310, g_unk_71726e1f60, reinterpret_cast<UnkWeakTarget*>(self));

    self->field_0x14bf8 = 3.40282347e+38f;
    self->targeting.Reset();
    self->field_0x14c24 = -3.40282347e+38f;
    self->field_0x14c48 = g_unk_71726e1ee8;
    self->field_0x14c4c = 0;
    self->field_0x14c50 = 0;
    self->field_0x14c58 = 0;
    AssignRef(&self->handle, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(self)));
    self->barrier_up = false;
    self->vf_0x858();
    self->field_0x2a250 = reinterpret_cast<const UnkEmmyTunable_l548120*>(&g_tunable_emmy_ai_component)->field_0x78;
    EntryOf(&self->callback_a)->Leave();
    EntryOf(&self->callback_a)->Join(&self->set_a);
    EntryOf(&self->callback_b)->Leave();
    EntryOf(&self->callback_b)->Join(&self->set_b);
    self->state->vf_0xd8()->flag = true;
    self->field_0x14779 = true;
    fn_71010ff50c(reinterpret_cast<UnkLiquidPoolActorPart_ovb0075*>(self), false, 0);
    self->field_0x14c38 = 0;
    self->field_0x2a258 = false;
    self->field_0x2a368 = 0;
    self->field_0x2a36c = 0;

    UnkRenderManager* render = g_unk_7101d47300;
    UnkSceneObject* scene = nullptr;
    fn_7100149930(render->field_0x218, nullptr, &scene, &g_empty_str_id);
    fn_7100219ae0(render, Node_l548120(scene), 0);
    self->scene = scene;
    fn_7100148130(self->scene, 0, 4, 6, 0x1c);
    fn_7100148130(self->scene, 1, 4, 6, 0x1c);
    fn_71001bfd44(self->scene->field_0x130, 0, 3);
    fn_71001bfd44(self->scene->field_0x130, 1, 3);
    fn_7100149490(self->scene, false);
    self->field_0x2a6b4 = 0;
}
