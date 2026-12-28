// CDropterAIComponent unit: sets the dropter's state (+0x14864) and runs the state's entry: animation, timeline
// ids, effects and render item of the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCollisionComponent.h"
#include "game/CDropterAIComponent.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU252.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkDropterSelf_l4ec714;
void fn_71004eddc8(UnkDropterSelf_l4ec714* self);

extern const u64 g_unk_7101649cc0;
extern const u64 g_unk_7101649cd0;
extern const u64 g_unk_7101649cb8;

struct UnkDropterConfig_l4ec714 {
    u8 pad_0x0[0x518];
    u32 stateValue0;  // 0x518
    u32 stateValue3;  // 0x51c
    u32 stateValue1;  // 0x520
};

struct UnkDropterRenderLink_l4ec714 {
    u8 pad_0x0[8];
    u8 item[1];  // 0x8
};

struct UnkDropterEffectHolder_l4ec714 {
    u8 pad_0x0[0x130];
    UnkSceneObjectSub* object;  // 0x130
};

struct UnkDropterOwner_l4ec714 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    UnkFlagTarget* flagTarget;  // 0x228
    u8 pad_0x230[0x280 - 0x230];
    UnkWorld* effects;  // 0x280
    u8 pad_0x288[0x2a0 - 0x288];
    UnkStruct_7100861148* collision;  // 0x2a0
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkDropterBlock_l4ec714 {
    UnkDropterConfig_l4ec714* config;  // 0x0
    u8 pad_0x8[0x12c - 0x8];
    u32 state;  // 0x12c
    u32 value;  // 0x130
    u8 pad_0x134[4];
    UnkDropterEffectHolder_l4ec714* holder;  // 0x138
    UnkDropterRenderLink_l4ec714* renderLink;  // 0x140
    u8 pad_0x148[6];
    u8 busy;  // 0x14e
};

struct UnkDropterSelf_l4ec714 {
    u8 pad_0x0[0x30];
    UnkDropterOwner_l4ec714* owner;  // 0x30
    u8 pad_0x38[0x14738 - 0x38];
    UnkDropterBlock_l4ec714 block;  // 0x14738
};

void fn_71004ec714(UnkDropterSelf_l4ec714* self, u32 state) {
    UnkDropterBlock_l4ec714* block = &self->block;
    block->state = state;
    switch (state) {
    case 0: {
        if (block->busy)
            return;
        block->value = block->config->stateValue0;
        base::reflection::UnkReflTypeIdArg tmask;
        base::reflection::UnkReflTypeIdArg mode;
        base::reflection::UnkReflTypeIdArg mask;
        void* animation = self->owner->animation;
        mode.id = 2;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xedd258757f06a48dull, 0xf4061ff25a2163d6ull,
                                              &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        UnkTimelineComponent* timeline = self->owner->timeline;
        tmask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649cc8, &tmask.id, false, -1.0f);
        fn_710114fe8c(self->owner->effects, 0x1865cf2096e1d55dull, 1, 0);
        break;
    }
    case 3:
        block->value = 0;
        fn_710114fe8c(self->owner->effects, 0x1865cf2096e1d55dull, 0, 0);
        break;
    case 1: {
        UnkWorld* effects = self->owner->effects;
        fn_710114fe8c(effects, 0x1865cf2096e1d55dull, 0, 0);
        fn_710114fe8c(effects, 0xb1fd954dc1d337abull, 0, 0);
        fn_71004eddc8(self);
        block->value = block->config->stateValue3;
        UnkTimelineComponent* timeline = self->owner->timeline;
        base::reflection::UnkReflTypeIdArg tmask;
        tmask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101649cd0, &tmask.id, false, -1.0f);
        fn_7100a2b7b8(timeline, &g_unk_7101649cc8);
        if (UnkFlagTarget* target = self->owner->flagTarget) {
            fn_7101172780(target, reinterpret_cast<const char*>(&g_unk_7101649cc0));
            fn_7101172780(target, reinterpret_cast<const char*>(&g_unk_7101649cb8));
        }
        fn_7100861148(self->owner->collision);
        break;
    }
    case 2:
        block->value = block->config->stateValue1;
        fn_71001be020(block->holder->object, g_unk_71726db108);
        if (UnkDropterRenderLink_l4ec714* link = block->renderLink) {
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(link->item), 0);
            block->renderLink = nullptr;
        }
        return;
    }
}
