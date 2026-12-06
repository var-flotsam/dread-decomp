// CHydrogigaAIComponent's unit: turns off the colliders the owner's container has under one id, stores a
// tunable and a flag, sends the owner's sub-object a start request and hooks a weak listener on it, switches
// the music manager's two slots and updates the parts. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CCollisionComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU883.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "types.h"

extern void* const g_unk_71726eb438 __attribute__((visibility("hidden")));
void fn_71005c49b8();

struct UnkHydrogigaAI_b0166;
struct UnkActorWith_b0166;
void fn_71005c18dc(UnkHydrogigaAI_b0166* self, UnkActorWith_b0166* actor);
f32 fn_7100a68874(char*);

static inline void* MusicManager_l5c14cc() {
    if (!g_unk_71726bc560) {
        void* m = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(m);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(m);
    }
    return g_unk_71726bc560;
}

struct UnkTunable_l5c14cc {
    u8 pad_0x0[0x13c];
    u32 field_0x13c;
};

struct UnkHydrogigaOwner_l5c14cc {
    u8 pad_0x0[0x220];
    UnkWeakTarget* field_0x220;
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* field_0x2a0;
};

struct UnkHydrogigaPartRef_l5c14cc {
    u8 pad_0x0[0x18];
    u64 id;
};
struct UnkHydrogigaPartLink_l5c14cc {
    u8 pad_0x0[0x10];
    UnkHydrogigaPartRef_l5c14cc* ref;
};

struct UnkListener_l5c14cc {
    u8 pad_0x0[0x8];
    void* owner;
    void* callback;
    WeakHandle* handle;
};

struct UnkHydrogigaAI_l5c14cc {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5c14cc* owner;
    u8 pad_0x38[0x149a8 - 0x38];
    UnkHydrogigaPartLink_l5c14cc* parts[2];
    u8 pad_0x149b8[4];
    u32 field_0x149bc;
    bool field_0x149c0;
    u8 pad_0x149c1[0x15040 - 0x149c1];
    UnkListener_l5c14cc listener;
};

static inline char* PartAt(UnkHydrogigaAI_l5c14cc* self, int i) {
    return fn_71005c1008(self->parts[i]->ref->id);
}

void fn_71005c14cc(UnkHydrogigaAI_l5c14cc* self) {
    UnkCollisionContainer* container = self->owner->field_0x2a0;
    if (container) {
        UnkOut_71008651c8 found(0xf);
        CCollisionComponent_CollectRecordsBySecondaryId(reinterpret_cast<UnkStruct_71008651c8*>(container), &g_unk_71726eb438, &found);
        for (UnkStruct_71008651c8_Entry **it = found.data, **end = found.data + found.count; it != end; ++it)
            fn_7100d35a98(*reinterpret_cast<UnkEntry**>(reinterpret_cast<char*>(*it) + 0x28), true);
        found.Free();
    }
    self->field_0x149bc = reinterpret_cast<UnkTunable_l5c14cc*>(&g_unk_717272fd38)->field_0x13c;
    self->field_0x149c0 = true;
    UnkWeakTarget* target = self->owner->field_0x220;
    // The goto skips the declarations below, so they get no lifetime markers and keep slots of their own.
    if (!target)
        goto music;
    base::reflection::UnkReflTypeIdArg mode1;
    base::reflection::UnkReflTypeIdArg mask1;
    base::reflection::UnkReflTypeIdArg mode2;
    base::reflection::UnkReflTypeIdArg mask2;
    {
        mode1.id = 0;
        mask1.id = base::reflection::refl_GetEnumZero<0x7101d57cc8>();
        CAnimationComponent_SendActionToTrack(target, 0x455ffe40f48e5f6d, 0x853f6fad912026e1, &mode1, &g_action_blend_time_default, &g_anim_time_ref_start,
                                              &mask1);
        mode2.id = 0;
        mask2.id = base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>();
        if (CAnimationComponent_SendActionToTrack(target, 0x455ffe40f48e5f6d, 0x2b145cf4efb3d2c6, &mode2, &g_action_blend_time_default,
                                                  &g_anim_time_ref_start, &mask2)) {
            self->listener.owner = self;
            self->listener.callback = reinterpret_cast<void*>(&fn_71005c49b8);
            if (WeakHandle* old = self->listener.handle) {
                if (old->target)
                    fn_710117b3f0(old->target, &self->listener);
            }
            ResetRef(&self->listener.handle);
            fn_7100316018(target, reinterpret_cast<UnkWeakRef*>(&self->listener.handle));
            fn_710117b3e8(self->listener.handle ? self->listener.handle->target : nullptr, &self->listener);
        }
    }
music:
    fn_7100fdcf2c(MusicManager_l5c14cc(), 0, false, 0.2f);
    fn_7100fdcf2c(MusicManager_l5c14cc(), 1, true, 0.2f);
    char* a = PartAt(self, 0);
    char* b = PartAt(self, 1);
    if (a[0x44] | b[0x44])
        fn_7100a68874(a[0x44] ? a : b);
    a = PartAt(self, 0);
    b = PartAt(self, 1);
    f32 level;
    if (a[0x44] | b[0x44])
        level = fn_7100a68874(a[0x44] ? a : b);
    else
        level = *reinterpret_cast<f32*>(a + 0x178);
    fn_71010ff50c(reinterpret_cast<UnkLiquidPoolActorPart_ovb0075*>(self), level > 0.2f, 1);
    fn_71005c18dc(reinterpret_cast<UnkHydrogigaAI_b0166*>(self), reinterpret_cast<UnkActorWith_b0166*>(self->owner));
}
