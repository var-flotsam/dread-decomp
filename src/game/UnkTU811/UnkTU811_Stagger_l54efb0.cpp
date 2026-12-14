// CEmmyAIComponent's unit: starts the stagger animation track of the owner's class (+0x220) for a stagger kind
// (0..4), or records the request while the owner is blocked. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkEmmyMsgAI_A3_b64.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CStrId;

struct UnkSides_l54efb0 {
    u32 value;
    UnkSides_l54efb0(const UnkSides_l54efb0& other) : value(other.value) {}
};

struct UnkStaggerOwner_l54efb0 {
    u8 pad_0x0[0x1f8];
    void* field_0x1f8;
    u8 pad_0x200[0x218 - 0x200];
    void* field_0x218;
    void* field_0x220;
    u8 pad_0x228[0x260 - 0x228];
    void* field_0x260;
    u8 pad_0x268[0x280 - 0x268];
    void* field_0x280;
};

// The stagger request state at +0x294e0.
struct UnkStaggerState_l54efb0 {
    u32 sides;  // 0x0
    u8 pad_0x4[0xa14 - 0x4];
    bool field_0xa14;
    u8 pad_0xa15[0xa46 - 0xa15];
    bool blocked;  // 0xa46
    u8 pad_0xa47;
    f32 blocked_time;  // 0xa48
    s32 blocked_kind;  // 0xa4c
};

struct UnkStaggerAI_l54efb0 {
    u8 pad_0x0[0x30];
    UnkStaggerOwner_l54efb0* owner;
    u8 pad_0x38[0x29350 - 0x38];
    UnkGuiKeyList field_0x29350;
    u8 pad_0x29350b[0x29418 - 0x29350 - sizeof(UnkGuiKeyList)];
    UnkGuiKeyList field_0x29418;
    u8 pad_0x29418b[0x294e0 - 0x29418 - sizeof(UnkGuiKeyList)];
    UnkStaggerState_l54efb0 stagger;  // 0x294e0
};

void fn_710002fe64(UnkGuiKeyList* list, CStrId* key, f32 value);
f32 fn_710003013c(char* p0);
UnkSides_l54efb0 fn_7100550f34(UnkStaggerAI_l54efb0* self);

void fn_710054efb0(UnkEmmyMsgAI_A3_b64* ai, u32 kind, f32 dt) {
    UnkStaggerAI_l54efb0* self = reinterpret_cast<UnkStaggerAI_l54efb0*>(ai);
    UnkStaggerState_l54efb0* state = &self->stagger;
    UnkStaggerOwner_l54efb0* owner = self->owner;
    void* movement = owner->field_0x218;
    void* fx = owner->field_0x280;
    bool blocked = fn_71010cc3a4(movement) != 1 || fn_71010cab0c(movement) || !self->owner->field_0x260 ||
                   fn_710113d83c(self->owner->field_0x260);
    if (!blocked && self->owner->field_0x1f8) {
        void* tracked = (*reinterpret_cast<void* (***)(void*)>(self->owner->field_0x1f8))[0x2d0 / 8](self->owner->field_0x1f8);
        if (tracked && fn_71002b005c(static_cast<UnkNavMeshCell*>(tracked)))
            blocked = true;
    }
    if (blocked) {
        state->blocked = true;
        state->blocked_time = dt;
        state->blocked_kind = kind;
        if (kind != 2)
            return;
        state->field_0xa14 = true;
        fn_710114fe8c(static_cast<UnkWorld*>(fx), 0xe83eac0c8c30776c, 1, 0);
        return;
    }
    if (!(dt > 0.0f))
        return;
    if (fn_710002fb70(&self->field_0x29418))
        return;
    state->blocked = false;
    fn_710002fe64(&self->field_0x29418, &g_unk_71726e1fc0, dt);
    if (self->owner->field_0x218 && fn_71010cc3a4(self->owner->field_0x218) == 4) {
        UnkGuiKeyList* list = &self->field_0x29350;
        f32 value = fn_710003013c(reinterpret_cast<char*>(&self->field_0x29418));
        fn_710002fe64(list, &g_unk_71726e1fc0, value);
        return;
    }
    state->sides = fn_7100550f34(self).value;

    void* cls;
    u64 hash;
    switch (kind) {
        base::reflection::UnkReflTypeIdArg mode0, mask0, mode1, mask1, mode2, mask2, mode3, mask3;
        base::reflection::UnkReflTypeIdArg mode4, mask4, mode5, mask5, mode6, mask6, mode7, mask7;
    case 0:
        if (self->owner->field_0x218 && fn_71010cc38c(self->owner->field_0x218) == 2) {
            cls = self->owner->field_0x220;
            hash = StringCrc64("spr_groundprotectortriggerinit", 30);
            mode0.id = 0;
            mask0.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode0, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask0);
        } else {
            cls = self->owner->field_0x220;
            hash = StringCrc64("spr_ceilingprotectortriggerinit", 31);
            mode1.id = 0;
            mask1.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode1, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask1);
        }
        return;
    case 1:
        if (self->owner->field_0x218 && fn_71010cc38c(self->owner->field_0x218) == 2) {
            cls = self->owner->field_0x220;
            hash = StringCrc64("spr_groundstaggerinit", 21);
            mode2.id = 0;
            mask2.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode2, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask2);
        } else {
            cls = self->owner->field_0x220;
            hash = StringCrc64("spr_ceilingstaggerinit", 22);
            mode3.id = 0;
            mask3.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode3, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask3);
        }
        return;
    case 2:
        state->field_0xa14 = true;
        fn_710114fe8c(static_cast<UnkWorld*>(fx), 0xe83eac0c8c30776c, 1, 0);
        if (self->owner->field_0x218 && fn_71010cc38c(self->owner->field_0x218) == 2) {
            cls = self->owner->field_0x220;
            hash = StringCrc64("groundstaggerheadprocthotinit", 29);
            mode4.id = 0;
            mask4.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode4, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask4);
        } else {
            cls = self->owner->field_0x220;
            hash = StringCrc64("ceilingstaggerhotinit", 21);
            mode5.id = 0;
            mask5.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode5, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask5);
        }
        return;
    case 3:
        cls = self->owner->field_0x220;
        hash = StringCrc64("grabemmysamus-stagger_loop", 26);
        mode6.id = 1;
        mask6.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode6, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask6);
        return;
    case 4:
        cls = self->owner->field_0x220;
        hash = StringCrc64("grabemmysamustunnel-stagger_loop", 32);
        mode7.id = 1;
        mask7.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(cls, hash, 0xf4061ff25a2163d6, &mode7, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask7);
        return;
    }
}
