#include "types.h"
#include "base/global/CRntVector.h"
#include "game/CLiquidSimulationComponent.h"
#include "game_s2/UnkWeakHandle.h"

struct UnkLiquidSimulation_7100905d8c {
    u8 pad_0x0[0x50];
    s32 field_0x50;  // 0x50
    u8 pad_0x54[0x800];
    f32 field_0x854[0x200];  // 0x854
    u32 field_0x1054;  // 0x1054
    f32 field_0x1058;  // 0x1058
};

extern f32 g_unk_7101647d68[] __attribute__((visibility("hidden")));

// Adds `amount` to the entry `i` of the buffer when `i` is a valid index.
static inline void AddAtIndexIfInRange(UnkLiquidSimulation_7100905d8c* self, s32 i, f32 amount) {
    if (i >= 0 && i <= static_cast<s32>(self->field_0x1054 - 1))
        self->field_0x854[i] += amount;
}

void fn_7100905d8c(void* obj, f32 value, u32 index, bool flag) {
    UnkLiquidSimulation_7100905d8c* self = static_cast<UnkLiquidSimulation_7100905d8c*>(obj);
    f32 scale = self->field_0x50 == 1 ? 0.5f : 1.0f;
    if (self->field_0x1054 == 0)
        return;
    if (!flag) {
        f32 last = self->field_0x1058;
        if (!(last + 0.001f <= value || last - 0.001f >= value))
            return;
    }
    if (value >= 0.0f && value <= 1.0f) {
        u32 idx = static_cast<u32>(static_cast<f32>(self->field_0x1054 - 1) * value);
        f32 amount = g_unk_7101647d68[index] * scale;
        self->field_0x854[idx] += amount * 0.5f;
        for (s32 i = idx - 1; i < static_cast<s32>(idx + 1); ++i)
            AddAtIndexIfInRange(self, i, amount * 0.3f);
    }
    if (!flag)
        self->field_0x1058 = value;
}
