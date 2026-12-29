// The CKraidSpinningNailsAttack unit's start: after the base restart (fn_71005f2018) hooks the callback
// fn_71005f7968 up to the object the owner tracks (as UnkAttackTrackLink_b54.cpp, link at +0x30, handle at
// +0x48), then picks the list index (+0x50: the tunable's value at +0x24 unless it is -1, else a random one
// below the pattern set's (+0x60) count at +0x120 or, when the owner's AI component, cast to
// CKraidAIComponent, has +0x1140 clear, at +0xf8) with slot 0 (+0x54), as fn_71005f2cf0
// (CKraidBouncingCreaturesAttack_Start_b62a4.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CKraidAttack.h"
#include "game/CKraidSpinningNailsDef.h"
#include "game/UnkActor.h"
#include "game/UnkKraidAI_l5f7058.h"
#include "game/UnkTU2772.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassKraidSpinningNailsAttack/CTunableCharClassKraidSpinningNailsAttack.h"
#include "types.h"

using base::reflection::ReflectedObject;

void fn_71005f7968();

struct UnkTunable;

struct UnkKraidNailsLink_A3_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkKraidNailsAttack_A3_b73 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    UnkKraidNailsLink_A3_b73 link;  // 0x30
    UnkWeakRef handle;          // 0x48
    u32 index;
    u32 slot;
    u8 pad_0x58[0x8];
    char* set;  // 0x60
};

void CKraidSpinningNailsAttack_StartAndSelectPattern(UnkKraidNailsAttack_A3_b73* self) {
    fn_71005f2018(reinterpret_cast<char*>(self));
    UnkKraidNailsLink_A3_b73* link = &self->link;
    link->context = self;
    link->callback = fn_71005f7968;
    UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
    if (WeakHandle* handle = self->handle.handle) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, link);
        if (WeakHandle* p = self->handle.handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
            self->handle.handle = nullptr;
        }
    }
    if (track) {
        // &self->handle is computed at the call, not carried in a register from the release above
        asm("" : "+r"(self));
        fn_7100316018(track, &self->handle);
        fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
    }
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* kraid = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()) ? ai : nullptr;
    s32 index =
        reinterpret_cast<CCharClassKraidSpinningNailsAttack::CTunableCharClassKraidSpinningNailsAttack&>(
            g_tunable_char_class_kraid_spinning_nails_attack)
            .iPattern;
    if (index == -1) {
        bool alt = static_cast<UnkKraidAI_l5f7058*>(kraid)->phase != 0;
        u32 count = *reinterpret_cast<u32*>(self->set + (alt ? 0x120 : 0xf8));
        index = count != 0 ? (fn_71012395a0() & 0x7fff) % count : 0;
    }
    self->index = index;
    self->slot = 0;
}
