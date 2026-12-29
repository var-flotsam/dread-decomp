// CHydrogigaAIComponent unit: fn_71005c1a64 checks the level of the two linked parts; above 0.75 it clears the
// flag at +0x149c0 (taking a value off the owner's timeline) and sends the owner's animation two requests when
// a name's key matches. Once the delay at +0x149bc runs out (and the owner's attack object allows it) it asks
// the state machine at +0x14ca8 for state 2, then nudges a tentacle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/CTentacle.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkHydrogigaAI_b0166.h"
#include "game/UnkTU883.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkWaterTriggerChange_la68480.h"
#include "types.h"

struct UnkHydrogigaKey_b62a3;
struct UnkHydrogigaOwner_b62a3;
struct UnkHydrogigaTarget_b62a3;
extern UnkHydrogigaKey_b62a3 g_unk_710164a0d0 __attribute__((visibility("hidden")));
UnkHydrogigaTarget_b62a3* CCharClassHydrogigaAIComponent_FindTentacleById(void* part, const u64* key);
extern const u64 g_unk_710164a0d8;

struct UnkUpdState_l5c1a64 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);

    void* machine;
    u32 id;
};

struct UnkUpdMachine_l5c1a64 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkUpdState_l5c1a64* previous, UnkUpdState_l5c1a64* next);
    virtual void OnExited(UnkUpdState_l5c1a64* current, UnkUpdState_l5c1a64* next);

    void* owner;
    UnkUpdState_l5c1a64* current;
    UnkUpdState_l5c1a64* previous;
    base::UnkCountedArray<UnkUpdState_l5c1a64*, 16> states;
    u32 pending;
    bool busy;

    bool Find(u32 id, UnkUpdState_l5c1a64*& out) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's.
        asm("" : "+r"(storage));
        UnkUpdState_l5c1a64** slot;
        out = base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkUpdState_l5c1a64* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 7);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 7;
    }
};

struct UnkUpdOwner_l5c1a64 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    void* field_0x228;
    u8 pad_0x230[0x28];
    void* field_0x258;
    u8 pad_0x260[0x40];
    void* field_0x2a0;
    u8 pad_0x2a8[0x40];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkUpdOwner_l5c1a64, timeline) == 0x2e8, "layout");

struct UnkUpdAI_l5c1a64 {
    u8 pad_0x0[0x30];
    UnkUpdOwner_l5c1a64* owner;  // 0x30
    u8 pad_0x38[0x149a0 - 0x38];
    void* field_0x149a0;
    UnkHydrogigaPart_b0166* parts[2];  // 0x149a8
    u8 pad_0x149b8[4];
    f32 delay;  // 0x149bc
    bool pending;  // 0x149c0
    u8 pad_0x149c1[0x14ca8 - 0x149c1];
    UnkUpdMachine_l5c1a64 machine;  // 0x14ca8
};
static_assert(__builtin_offsetof(UnkUpdAI_l5c1a64, machine) == 0x14ca8, "layout");
static_assert(__builtin_offsetof(UnkUpdMachine_l5c1a64, pending) == 0xa4, "layout");

// A held reference to a pooled name.
struct UnkUpdName_l5c1a64 {
    base::global::StringPoolEntry* data;

    explicit UnkUpdName_l5c1a64(const base::global::CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkUpdName_l5c1a64() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data != &pool->empty) {
                if (--data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
        }
    }
    u64 Key() const { return data->string.key; }
};

// CLEANUP(steering): barrier: the states' address comes from the component's base (self + 0x14ccc), not from the
// machine's; it sits in UnkUpdMachine_l5c1a64::Find
void fn_71005c1a64(UnkUpdAI_l5c1a64* self) {
    auto* a = reinterpret_cast<UnkWaterTriggerChange_la68480*>(fn_71005c1008(self->parts[0]->object->id));
    auto* b = reinterpret_cast<UnkWaterTriggerChange_la68480*>(fn_71005c1008(self->parts[1]->object->id));
    f32 level;
    if (a->active | b->active)
        level = fn_7100a68874(reinterpret_cast<char*>(a->active ? a : b));
    else
        level = a->startLevel;

    if (level > 0.75f) {
        if (self->pending) {
            self->pending = false;
            if (UnkTimelineComponent* timeline = self->owner->timeline) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_710164a0d8, &mask.id, false, -1.0f);
            }
        }
        if (UnkAnimationComponent* animation = self->owner->animation) {
            const u64 track = 0xf4061ff25a2163d6;
            const u64 name_hash = 0xbd794f4bf6d1d598;
            const u64 kind = 0x455ffe40f48e5f6d;
            UnkUpdName_l5c1a64 name(*fn_7101177ae8(animation, name_hash));
            if (name.Key() == 0x3954ef6c55b6cdf5) {
                UnkSendAction(animation, kind, track, 0, base::global::timeline::NoLayers().bits);
                UnkSendAction(animation, kind, name_hash, 0, base::global::timeline::NoLayers().bits);
            }
        }
    }

    if (self->delay <= 0.0f && (!self->owner->field_0x258 || !fn_7101136308(self->owner->field_0x258)))
        self->machine.Request(2);

    void* model_updater = self->owner->field_0x228;
    void* collision = self->owner->field_0x2a0;
    if (model_updater && collision) {
        if (UnkHydrogigaTarget_b62a3* target = CCharClassHydrogigaAIComponent_FindTentacleById(
                self->field_0x149a0, reinterpret_cast<const u64*>(&g_unk_71726eb450)))
            fn_7100709f20(target, reinterpret_cast<UnkHydrogigaOwner_b62a3*>(self->owner), &g_unk_710164a0d0, 100.0f);
    }
}
