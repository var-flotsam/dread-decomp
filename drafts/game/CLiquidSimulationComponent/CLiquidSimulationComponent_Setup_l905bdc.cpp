// CLiquidSimulationComponent (unit 1395): sets up a liquid simulation for a preset: fills its parameters,
// clears its columns, then registers its weak handle with the shared manager. Names and layouts are
// placeholders.
#include "game/UnkWaterPoolPlatform_b0086.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkPresetParams_b48a3;
struct UnkRefPtrArray;

void fn_7100da201c(void* self);
void fn_7100da28a4(void* self, UnkPresetParams_b48a3* out, s32 preset);
void fn_7100da27f4(UnkRefPtrArray* self, UnkRefObject* const* value);

extern void* g_unk_71727344a8;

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

// The header declares `preset` as bool; the original takes it as a full int (no masking before its use).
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
    WeakHandle* handle = GetWeakHandle(platform);
    UnkRefPtr ref = {nullptr};
    if (handle) {
        ++handle->ref_count;
        ref.field_0x0 = handle;
    }
    fn_7100da27f4(manager, &ref.field_0x0);
}
