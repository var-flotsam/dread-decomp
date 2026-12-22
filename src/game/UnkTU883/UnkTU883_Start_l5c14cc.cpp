// CHydrogigaAIComponent's unit: turns on the colliders under one id, restarts a tunable and a flag, starts
// two animation actions and listens to the animation, switches the music slots and updates the parts.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU883.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* const g_unk_71726eb438 __attribute__((visibility("hidden")));
void fn_71005c49b8();

struct UnkHydrogigaAI_b0166;
struct UnkActorWith_b0166;
void fn_71005c18dc(UnkHydrogigaAI_b0166* self, UnkActorWith_b0166* actor);
f32 fn_7100a68874(char* object);

struct UnkRecord_l5c14cc {
    u8 pad_0x0[0x28];
    UnkEntry* entry;
};

struct UnkTunable_l5c14cc {
    u8 pad_0x0[0x13c];
    u32 field_0x13c;
};

struct UnkHydrogigaOwner_l5c14cc {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;
};

struct UnkHydrogigaPart_l5c14cc {
    u8 pad_0x0[0x44];
    u8 active;
    u8 pad_0x45[0x178 - 0x45];
    f32 level;
};

struct UnkHydrogigaPartRef_l5c14cc {
    u8 pad_0x0[0x18];
    u64 id;
};

struct UnkHydrogigaPartLink_l5c14cc {
    u8 pad_0x0[0x10];
    UnkHydrogigaPartRef_l5c14cc* ref;

    UnkHydrogigaPart_l5c14cc* Part() const {
        return reinterpret_cast<UnkHydrogigaPart_l5c14cc*>(fn_71005c1008(ref->id));
    }
};

// A listener on an animation: the callback with its context, and the weak handle of what it listens to.
struct UnkAnimLink_l5c14cc {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
    UnkWeakRef ref;

    void Detach() {
        if (WeakHandle* h = ref.handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

struct UnkHydrogigaState_l5c14cc {
    UnkHydrogigaPartLink_l5c14cc* parts[2];
    u8 pad_0x10[4];
    u32 field_0x14;
    bool field_0x18;
    u8 pad_0x19[0x698 - 0x19];
    UnkAnimLink_l5c14cc link;

    f32 Level() const {
        UnkHydrogigaPart_l5c14cc* first = parts[0]->Part();
        UnkHydrogigaPart_l5c14cc* second = parts[1]->Part();
        if (first->active | second->active)
            return fn_7100a68874(reinterpret_cast<char*>(first->active ? first : second));
        return first->level;
    }
};

struct UnkHydrogigaAI_l5c14cc {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5c14cc* owner;
    u8 pad_0x38[0x149a8 - 0x38];
    UnkHydrogigaState_l5c14cc state;
};

static inline void* MusicManager_l5c14cc() {
    if (!g_unk_71726bc560) {
        void* manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return g_unk_71726bc560;
}

void fn_71005c14cc(UnkHydrogigaAI_l5c14cc* self) {
    UnkHydrogigaState_l5c14cc& state = self->state;
    if (UnkCollisionContainer* container = self->owner->collision) {
        UnkOut_71008651c8 found(0xf);
        CCollisionComponent_CollectRecordsBySecondaryId(reinterpret_cast<UnkStruct_71008651c8*>(container), &g_unk_71726eb438,
                                                        &found);
        for (UnkStruct_71008651c8_Entry **it = found.data, **end = found.data + found.count; it != end; ++it)
            fn_7100d35a98(reinterpret_cast<UnkRecord_l5c14cc*>(*it)->entry, true);
        found.Free();
    }
    state.field_0x14 = reinterpret_cast<const UnkTunable_l5c14cc&>(g_unk_717272fd38).field_0x13c;
    state.field_0x18 = true;
    if (UnkWeakTarget* animation = self->owner->animation) {
        UnkSendAction(animation, 0x455ffe40f48e5f6d, 0x853f6fad912026e1, 0, base::global::timeline::NoLayers().bits);
        if (UnkSendAction(animation, 0x455ffe40f48e5f6d, 0x2b145cf4efb3d2c6, 0,
                          base::global::timeline::AllLayers().bits)) {
            state.link.context = self;
            state.link.callback = fn_71005c49b8;
            state.link.Attach(animation);
        }
    }
    fn_7100fdcf2c(MusicManager_l5c14cc(), 0, false, 0.2f);
    fn_7100fdcf2c(MusicManager_l5c14cc(), 1, true, 0.2f);
    state.Level();
    fn_71010ff50c(reinterpret_cast<UnkLiquidPoolActorPart_ovb0075*>(self), state.Level() > 0.2f, 1);
    fn_71005c18dc(reinterpret_cast<UnkHydrogigaAI_b0166*>(self), reinterpret_cast<UnkActorWith_b0166*>(self->owner));
}
