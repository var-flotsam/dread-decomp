// CThermalRoomConnectionFX's unit (tools/tu_map.py unit 1334): while the component is active, plays the timelines
// that follow the state of the door and of the block its target link leads to, then shows or hides the owner's effect
// by the block of its hidder link.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <atomic>

#include "../../game_s2/UnkSpitSend.h"
#include "game/CActorComponent.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CLifeComponent.h"
#include "reflected/CThermalRoomConnectionFX.h"
#include "types.h"

extern const u64 g_unk_710164ae10;  // the timeline that starts the target's effect
extern const u64 g_unk_710164ae18;  // the one that ends it
extern const u64 g_unk_710164ae20;  // the one that starts the target block's effect
extern const u64 g_unk_710164ae28;  // the one that ends it

struct UnkDoorState_l87afcc {
    u8 pad_0x0[0x10];
    std::atomic<s32> state;  // 0x10
};

// The door's life component, which has no reflected class header.
struct UnkDoorLife_l87afcc {
    u8 pad_0x0[0x430];
    std::atomic<UnkDoorState_l87afcc*> state;  // 0x430

    bool IsInState(s32 wanted) const {
        const UnkDoorState_l87afcc* current = state.load(std::memory_order_relaxed);
        return current && current->state.load(std::memory_order_relaxed) == wanted;
    }
};
static_assert(__builtin_offsetof(UnkDoorLife_l87afcc, state) == 0x430, "layout");

// The block's entity: CEntity's header does not declare these members.
struct UnkBlockEntity_l87afcc {
    u8 pad_0x0[0x1a8];
    std::atomic<void*> field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[0x3];
    bool field_0x1b4;

    bool IsOn() const {
        return field_0x1b4 && (!field_0x1b0 || field_0x1a8.load(std::memory_order_relaxed) != nullptr);
    }
};
static_assert(__builtin_offsetof(UnkBlockEntity_l87afcc, field_0x1b4) == 0x1b4, "layout");

static inline UnkWeakTarget* Target_l87afcc(const WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline UnkDoorLife_l87afcc* Door_l87afcc(const CThermalRoomConnectionFX* self) {
    return reinterpret_cast<UnkDoorLife_l87afcc*>(Target_l87afcc(self->target_door));
}

static inline CLifeComponent* Block_l87afcc(const WeakHandle* handle) {
    return reinterpret_cast<CLifeComponent*>(Target_l87afcc(handle));
}

static inline const UnkBlockEntity_l87afcc* Entity_l87afcc(const CLifeComponent* block) {
    return reinterpret_cast<const UnkBlockEntity_l87afcc*>(block->entity);
}

// Plays the timeline `id` at once on every layer.
inline void Play_l87afcc(UnkWeakTarget* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg layers;
    layers.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(reinterpret_cast<UnkTimelineComponent*>(timeline), id, &layers.id, false, -1.0f);
}

static inline void SetEffectEnabled_l87afcc(CThermalRoomConnectionFX* self, bool enabled) {
    if (UnkStruct_710024fa0c* effect = fn_7100798eec(self->entity))
        fn_710024fa0c(effect, enabled);
}

void fn_710087afcc(CThermalRoomConnectionFX* self) {
    if (self->activation <= 1e-5f)
        return;
    if (Target_l87afcc(self->timeline)) {
        if (!self->target_fx_initialized && Door_l87afcc(self)) {
            self->target_fx_initialized = true;
            if (const UnkDoorState_l87afcc* door = Door_l87afcc(self)->state.load(std::memory_order_relaxed)) {
                if (door->state.load(std::memory_order_relaxed) == 1) {
                    Play_l87afcc(Target_l87afcc(self->timeline), &g_unk_710164ae10);
                    self->target_fx_on = true;
                } else if (door->state.load(std::memory_order_relaxed) == 2) {
                    Play_l87afcc(Target_l87afcc(self->timeline), &g_unk_710164ae18);
                    self->target_fx_on = false;
                }
            }
        }
        if (!Door_l87afcc(self) && !self->target_fx_on) {
            Play_l87afcc(Target_l87afcc(self->timeline), &g_unk_710164ae10);
        } else if (const UnkDoorLife_l87afcc* door = Door_l87afcc(self)) {
            if (door->IsInState(1) && !self->target_fx_on) {
                Play_l87afcc(Target_l87afcc(self->timeline), &g_unk_710164ae10);
                self->target_fx_on = true;
            } else if (door->IsInState(2) && self->target_fx_on) {
                Play_l87afcc(Target_l87afcc(self->timeline), &g_unk_710164ae18);
                self->target_fx_on = false;
            }
        }
        if (!self->target_block_fx_initialized && Block_l87afcc(self->target_block)) {
            self->target_block_fx_initialized = true;
            const u32 state = Block_l87afcc(self->target_block)->state;
            UnkWeakTarget* timeline = Target_l87afcc(self->timeline);
            if (state == 2) {
                Play_l87afcc(timeline, &g_unk_710164ae20);
                self->target_block_fx_on = true;
            } else {
                Play_l87afcc(timeline, &g_unk_710164ae28);
                self->target_block_fx_on = false;
            }
        }
    }
    if (const CLifeComponent* hidder = Block_l87afcc(self->hidder_block)) {
        if (hidder->state == 2 || !Entity_l87afcc(hidder)->IsOn()) {
            SetEffectEnabled_l87afcc(self, true);
            if (!Door_l87afcc(self) && !self->target_block_fx_initialized) {
                self->target_block_fx_on = true;
                self->target_block_fx_initialized = true;
                fn_7100d7c828(reinterpret_cast<UnkActor*>(self->entity), &g_unk_710164ae20, false);
            }
        } else if (Entity_l87afcc(hidder)->IsOn()) {
            SetEffectEnabled_l87afcc(self, false);
        }
    }
}
