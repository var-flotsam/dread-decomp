// The CKraidBouncingCreaturesAttack unit's start (fn_71005f2cf0): after the base restart
// (fn_71005f2018) it hooks the callback fn_71005f3e4c up to the object the owner tracks (as
// UnkAttackTrackLink_b54.cpp, link at +0x48), caches whether the owner's AI component (+0x240),
// cast to CKraidAIComponent, passes fn_7100600c90 (+0x44), picks the list index (+0x38: the tunable's
// value at +0x24 unless it is -1, else a random one below the pattern set's count at +0x100) with
// slot 0 (+0x3c), and, when that list's first entry has a non-zero time at +0x14, sends the owner's
// +0x220 sub-object 0xa5133ff8f4e5d6c8 with mode 2 (UnkSpitSend.h) before keeping the time at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBouncingCreaturesLaunchPattern.h"
#include "game/CKraidAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU2772.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassKraidBouncingCreaturesAttack/CTunableCharClassKraidBouncingCreaturesAttack.h"
#include "types.h"

using base::reflection::ReflectedObject;

void fn_71005f3e4c();
bool fn_7100600c90(ReflectedObject* ai);

struct UnkTunable;

struct UnkKraidBouncingList_b62a4 {
    u8 data[0x28];
};
struct UnkKraidBouncingEntry_b62a4 {
    u8 pad_0x0[0x14];
    f32 time;
};

struct UnkKraidBouncingSet_b62a4 {
    u8 pad_0x0[0xf8];
    UnkKraidBouncingList_b62a4* lists;
    u32 count;
};

// Typed as CKraidBouncingCreaturesAttack_Update_b57.cpp declares it (one signature per symbol).
struct UnkKraidBouncingList_b57a4;

struct UnkKraidBouncingLink_b62a4 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkKraidBouncingAttack_b62a4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x20];
    UnkKraidBouncingSet_b62a4* set;
    u32 index;
    u32 slot;
    f32 time;
    bool field_0x44;
    UnkKraidBouncingLink_b62a4 link;
    UnkWeakRef handle;
};

static inline void Send_b62a4(void* target, u64 hash, u64 kind, u32 m) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = m;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

void CKraidBouncingCreaturesAttack_StartAndPickPattern(UnkKraidBouncingAttack_b62a4* self) {
    fn_71005f2018(reinterpret_cast<char*>(self));
    UnkKraidBouncingLink_b62a4* link = &self->link;
    link->context = self;
    link->callback = fn_71005f3e4c;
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
    self->field_0x44 = fn_7100600c90(kraid);
    s32 index =
        reinterpret_cast<CCharClassKraidBouncingCreaturesAttack::CTunableCharClassKraidBouncingCreaturesAttack&>(
            g_tunable_char_class_kraid_bouncing_creatures_attack)
            .iPattern;
    if (index == -1) {
        u32 count = self->set->count;
        index = count != 0 ? (fn_71012395a0() & 0x7fff) % count : 0;
    }
    self->index = index;
    self->slot = 0;
    void* target = self->owner->field_0x220;
    UnkKraidBouncingEntry_b62a4* entry = *reinterpret_cast<UnkKraidBouncingEntry_b62a4**>(fn_71005e2c08(reinterpret_cast<UnkKraidBouncingList_b57a4*>(&self->set->lists[(u32)index]), 0));
    if (!entry)
        return;
    if (entry->time != 0.0f)
        Send_b62a4(target, 0xa5133ff8f4e5d6c8, 0xf4061ff25a2163d6, 2);
    self->time = entry->time;
}
