// CCooldownXBossLavaCarpetAttack's unit: steps through the carpet pattern's phases, toggling the side, sending the
// owner's animation the matching tracks and laying out or clearing the carpet segments.
// Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "../../../src/game_s7/PropertyBagS7.h"
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypeIdArg;

struct UnkClone_fn_71004a8064;
using UnkCarpetStepOwner_l4c4194 = UnkCloneOwner<UnkClone_fn_71004a8064>;
extern template UnkCarpetStepOwner_l4c4194& base::global::CRntVector<UnkCarpetStepOwner_l4c4194>::GrowAt(u32);

extern CStrId g_unk_71726d7b60 __attribute__((visibility("hidden")));
extern u64 g_unk_7101649a78;
extern u64 g_unk_7101649a80;
extern u64 g_unk_7101649a98;
extern u64 g_unk_7101649aa0;
extern u64 g_unk_7101649aa8;
extern u64 g_unk_7101649ab0;
extern u64 g_unk_7101649ab8;
extern u64 g_unk_7101649ac0;

struct UnkCarpetNode_l4c4194 {
    u8 pad_0x0[0x8];
    u32 next;  // 0x8
    u8 pad_0xc[0xc];
    bool terminal;  // 0x18
};

struct UnkCarpetDef_l4c4194 {
    u8 pad_0x0[0x100];
    base::global::CRntVector<base::global::CRntVector<UnkCarpetStepOwner_l4c4194>> patterns;  // 0x100
};

#pragma pack(push, 4)
struct UnkCarpetSegment_l4c4194 {
    bool active;       // 0x0
    u64 start;         // 0x4
    u64 field_0xc;     // 0xc
    u64 field_0x14;    // 0x14
    u64 field_0x1c;    // 0x1c
    bool field_0x24;   // 0x24
    u64 field_0x28;    // 0x28
};
#pragma pack(pop)

struct UnkCarpetOwner_l4c4194 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkCarpetTiming_l4c4194 {
    u64 zero;
    f32 value;
};

struct UnkCarpetSelf_l4c4194 {
    void** vtable;
    UnkActor* owner;
    u8 pad_0x10[0x58];
    UnkCarpetDef_l4c4194* def;  // 0x68
    u8 pad_0x70[0x28];
    u32 flip;  // 0x98
    u8 pad_0x9c[0x1c0 - 0x9c];
    u32 pattern;  // 0x1c0
    u32 step;     // 0x1c4
    u32 phase;    // 0x1c8
    u8 pad_0x1cc[4];
    UnkCarpetNode_l4c4194* node;  // 0x1d0
    u32 segment_count;            // 0x1d8
    UnkCarpetSegment_l4c4194 segments[30];
    u8 pad_0x77c[0x77c - 0x1dc - 0x30 * 30 + 0];
    f32 field_0x77c;
    u8 pad_0x780[4];
    bool field_0x784;
    u8 pad_0x785;
    bool field_0x786;

    void vf_0xf0() { reinterpret_cast<void (*)(UnkCarpetSelf_l4c4194*)>(vtable[0xf0 / 8])(this); }
};

f32 fn_7101177ea0(UnkAnimationComponent* self, u64 key);

static inline void PushSegment(UnkCarpetSelf_l4c4194* self, bool active) {
    UnkCarpetSegment_l4c4194& seg = self->segments[self->segment_count];
    seg.active = false;
    seg.start = 0;
    seg.field_0xc = 0;
    seg.field_0x24 = active;
    seg.field_0x14 = 0;
    seg.field_0x1c = 0;
    seg.field_0x28 = 0;
    self->segment_count++;
}

void fn_71004c4194(UnkCarpetSelf_l4c4194* self) {
    const u64 kind = 0xf4061ff25a2163d6;
    UnkReflTypeIdArg modeA, maskA, modeB, maskB, mode2, mask2, mode3, mask3, mode4, mask4, mode5, mask5;
    u32 old_phase = self->phase;
    if (old_phase == 0) {
        self->phase = 1;
        return;
    }
    auto& steps = self->def->patterns[self->pattern];
    if (self->step < steps.count) {
        self->node = reinterpret_cast<UnkCarpetNode_l4c4194*>(steps.GrowAt(self->step).ptr);
        self->phase = self->node->next;
        self->step++;
        if (self->node && self->node->terminal) {
            self->flip = self->flip == 0;
            self->field_0x786 = true;
            self->vf_0xf0();
            void* animation = self->owner->field_0x220;
            if (self->phase == 4) {
                u64 hash = self->flip ? g_unk_7101649ab0 : g_unk_7101649aa8;
                modeA.id = 0;
                maskA.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, hash, kind, &modeA, &g_action_blend_time_default, &g_anim_time_ref_start, &maskA);
            } else {
                u64 hash = self->flip ? g_unk_7101649a78 : g_unk_7101649a80;
                modeB.id = 0;
                maskB.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, hash, kind, &modeB, &g_action_blend_time_default, &g_anim_time_ref_start, &maskB);
            }
            self->field_0x784 = true;
        }
    } else {
        self->phase = 5;
        self->node = nullptr;
    }
    void* animation = self->owner->field_0x220;
    switch (self->phase) {
    case 2: {
        if (old_phase != 4) {
            PushSegment(self, true);
            return;
        }
        if (self->node->terminal)
            return;
        UnkCarpetTiming_l4c4194 timing;
        mode2.id = 0;
        u64 hash = self->flip ? g_unk_7101649aa0 : g_unk_7101649a98;
        timing.value = self->field_0x77c;
        timing.zero = 0;
        mask2.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode2, &g_action_blend_time_default, &timing, &mask2);
        return;
    }
    case 3: {
        PushSegment(self, true);
        if (old_phase != 4)
            return;
        if (self->node->terminal)
            return;
        UnkCarpetTiming_l4c4194 timing;
        mode3.id = 0;
        u64 hash = self->flip ? g_unk_7101649aa0 : g_unk_7101649a98;
        timing.value = self->field_0x77c;
        timing.zero = 0;
        mask3.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode3, &g_action_blend_time_default, &timing, &mask3);
        return;
    }
    case 4: {
        self->vf_0xf0();
        PushSegment(self, false);
        UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(animation);
        self->field_0x77c = fn_7101177ea0(anim, kind);
        fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80), g_unk_71726d7b60, 0.0f);
        mode4.id = 0;
        u64 hash = self->flip ? g_unk_7101649ab0 : g_unk_7101649aa8;
        mask4.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode4, &g_action_blend_time_default, &g_anim_time_ref_start, &mask4);
        return;
    }
    case 5: {
        self->vf_0xf0();
        mode5.id = 0;
        u64 hash = self->flip ? g_unk_7101649ac0 : g_unk_7101649ab8;
        mask5.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, hash, kind, &mode5, &g_action_blend_time_default, &g_anim_time_ref_start, &mask5);
        return;
    }
    }
}
