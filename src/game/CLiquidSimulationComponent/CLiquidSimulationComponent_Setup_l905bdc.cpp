// CLiquidSimulationComponent (unit 1395): sets up the liquid simulation for a preset: reads its parameters,
// clears its columns and hands the platform's weak handle to the shared manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLiquidSimulationComponent.h"
#include "game/UnkTU2530.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkPresetParams_b48a3;
struct UnkRefPtrArray;

void fn_7100da28a4(void* self, UnkPresetParams_b48a3* out, s32 preset);
void fn_7100da27f4(UnkRefPtrArray* self, UnkRefObject* const* value);

struct UnkLiquidSimulation {
    u8 pad_0x0[0x40];
    f32 params[4];       // 0x40, params[0] is the column width
    s32 preset;          // 0x50
    u32 heights[0x200];  // 0x54
    u32 speeds[0x200];   // 0x854
    u32 column_count;    // 0x1054
    f32 field_0x1058;
    u32 field_0x105c;
    u32 field_0x1060;
};
static_assert(__builtin_offsetof(UnkLiquidSimulation, column_count) == 0x1054, "layout");
static_assert(__builtin_offsetof(UnkLiquidSimulation, field_0x1060) == 0x1060, "layout");

static inline void* Manager() {
    void* manager = g_unk_71727344a8;
    if (!manager) {
        manager = AllocateObject(0x830, 0x3f);
        fn_7100da201c(manager);
        g_unk_71727344a8 = manager;
    }
    return manager;
}

// A counted reference to `object` (empty when there is none).
static inline UnkRefPtr MakeRef(UnkRefObject* object) {
    UnkRefPtr ref;
    if (object) {
        ++object->ref_count;
        ref.ptr = object;
    }
    return ref;
}

// A counted reference to the weak handle of `target`, the handle being created on first use.
static inline UnkRefPtr WeakHandleRef(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return UnkRefPtr();
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->ref_count = 0;
        handle->target = target;
        AssignRef(slot, handle);
    }
    return MakeRef(handle);
}

void fn_7100905bdc(UnkWaterPoolPlatform_b0086* platform, f32 value, s32 preset) {
    UnkLiquidSimulation* self = reinterpret_cast<UnkLiquidSimulation*>(platform);
    fn_7100da28a4(Manager(), reinterpret_cast<UnkPresetParams_b48a3*>(self->params), preset);
    self->preset = preset;
    self->column_count = value / self->params[0];
    for (u64 i = 0; i < self->column_count; i++) {
        self->heights[i] = 0;
        self->speeds[i] = 0;
    }
    self->field_0x1058 = -1.0f;
    self->field_0x105c = 0;
    self->field_0x1060 = 0;

    UnkRefPtrArray* manager = static_cast<UnkRefPtrArray*>(Manager());
    UnkRefPtr ref = WeakHandleRef(reinterpret_cast<UnkWeakTarget*>(platform));
    fn_7100da27f4(manager, &ref.ptr);
}
