// Unit 2661 (CCutscene::CTunableCutscene): starts a cutscene entry. Finds its target, stops or disables
// the target's parts, enables the actor and plays its cutscene action. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CActionSet.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkCutsceneEntry_b0181;
struct UnkSlotOwner_b0181;
void* fn_7101066438(UnkCutsceneEntry_b0181* entry);
void fn_71010661a0(UnkSlotOwner_b0181* self, u8* a, u8* b);
char* fn_7101173c48(char* p0, u32 p1);
bool CAnimationComponent_SendActionToTrackByHash(UnkAnimationComponent* self, void* r, s32 idx, u64 key, const u32& flags,
                                                 const ActionBlendTime& time, const AnimTimeRef& start, const u32& c);

__attribute__((visibility("hidden"))) extern char g_unk_7172a014b0[];
__attribute__((visibility("hidden"))) extern const u64 g_unk_710164c370;

struct UnkCutsceneNameHolder_l0665e8 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkCutsceneNode_l0665e8 {
    UnkCutsceneNameHolder_l0665e8* holder;  // 0x0
    u8 pad_0x8[0x10];
    base::global::CStrId name;  // 0x18
};

struct UnkCutsceneTarget_l0665e8 {
    u8 pad_0x0[0x1d8];
    void* input;  // 0x1d8
    u8 pad_0x1e0[0x10];
    void* component_a;  // 0x1f0
    u8 pad_0x1f8[0x48];
    void* component_b;  // 0x240
};

struct UnkCutsceneActor_l0665e8 {
    void** vtable;
    u8 pad_0x8[0x218];
    UnkAnimationComponent* animation;  // 0x220
    char* field_0x228;                 // 0x228
};

struct UnkCutsceneEntry_l0665e8 {
    u8 pad_0x0[0x10];
    UnkCutsceneNode_l0665e8* node;      // 0x10
    UnkCutsceneActor_l0665e8* actor;    // 0x18
    UnkCutsceneTarget_l0665e8* target;  // 0x20
    u8 disabled_b;                      // 0x28
    u8 disabled_a;                      // 0x29
};

struct UnkCutscenePlayer_l0665e8 {
    u8 pad_0x0[0x120];
    UnkActionSetMap* actions;  // 0x120
    u8 pad_0x128[0x4d0 - 0x128];
    u8 field_0x4d0[8];  // 0x4d0
};

// The name an action is looked up by, taken from the cutscene's node.
struct UnkCutsceneActionKey_l0665e8 {
    u64 hash;
    explicit UnkCutsceneActionKey_l0665e8(const UnkCutsceneNameHolder_l0665e8* holder) : hash(holder->hash) {}
};

// A flag set or layer mask made for one send; each has an 8-byte slot of its own.
struct alignas(8) UnkCutsceneSendBits_l0665e8 {
    u32 bits;
    explicit UnkCutsceneSendBits_l0665e8(u32 value) : bits(value) {}
};

// True when the cutscene is to be skipped.
static inline bool IsSkipping(UnkCutsceneEntry_l0665e8* self, u8& second) {
    alignas(8) u8 first;
    first = 0;
    second = 0;
    fn_71010661a0(reinterpret_cast<UnkSlotOwner_b0181*>(self), &first, &second);
    if (first)
        return true;
    return second & 1;
}

static inline void DisableParts(UnkCutsceneEntry_l0665e8* self) {
    if (!self->target)
        return;
    void* b = self->target->component_b;
    if (b && fn_710024fbc8(b)) {
        self->disabled_b = 1;
        fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(b), false);
    }
    void* a = self->target->component_a;
    if (a && fn_710024fbc8(a)) {
        self->disabled_a = 1;
        fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(a), false);
    }
}

static inline void StopInput(UnkCutsceneEntry_l0665e8* self) {
    void* input = self->target->input;
    if (input && fn_710024fbc8(input))
        fn_7100871d7c(static_cast<UnkInputComponentState*>(input));
}

static inline void* FindAction(UnkActionSetMap* actions, const UnkCutsceneActionKey_l0665e8& key) {
    return fn_7100b8c61c(actions, &key.hash, &g_unk_710164c370);
}

void fn_71010665e8(UnkCutsceneEntry_l0665e8* self, UnkCutscenePlayer_l0665e8* player) {
    alignas(4) u8 second;
    if (self->node->name.data != &g_string_pool->empty && !self->target)
        self->target = static_cast<UnkCutsceneTarget_l0665e8*>(
            fn_7101066438(reinterpret_cast<UnkCutsceneEntry_b0181*>(self)));
    if (self->target) {
        bool skipping = IsSkipping(self, second);
        fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(self->target), false);
        if (!skipping)
            DisableParts(self);
        else
            StopInput(self);
    }

    fn_7100232864(reinterpret_cast<UnkEntityState*>(self->actor), true);
    fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(self->actor), false);
    UnkCutsceneActor_l0665e8* actor = self->actor;
    reinterpret_cast<void (*)(UnkCutsceneActor_l0665e8*, void*, bool)>(actor->vtable[0xd0 / 8])(actor, player->field_0x4d0,
                                                                                               true);

    if (UnkAnimationComponent* animation = self->actor->animation) {
        fn_710117ab64(animation, true, g_unk_7172a014b0);
        CAnimationComponent_SendActionToTrackByHash(
            animation, FindAction(player->actions, UnkCutsceneActionKey_l0665e8(self->node->holder)), -1,
            0xf4061ff25a2163d6, UnkCutsceneSendBits_l0665e8(2).bits, g_action_blend_time_default, g_anim_time_ref_start,
            UnkCutsceneSendBits_l0665e8(base::global::timeline::AllLayers().bits).bits);
    }
    if (char* p = self->actor->field_0x228)
        fn_7101173c48(p, 0);
}
