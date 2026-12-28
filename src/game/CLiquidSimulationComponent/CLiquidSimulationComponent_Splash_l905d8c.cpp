// CLiquidSimulationComponent's unit (tools/tu_map.py unit 1395): disturbs the liquid's surface at `value` (0 to 1
// across it): the column there takes half the preset's strength and the one before it and itself three tenths. A
// position within 0.001 of the last one is ignored unless `flag` is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLiquidSimulationComponent.h"
#include "types.h"

struct UnkLiquidSimulation_7100905d8c {
    u8 pad_0x0[0x50];
    s32 field_0x50;  // 0x50
    u8 pad_0x54[0x800];
    f32 field_0x854[0x200];  // 0x854
    u32 field_0x1054;  // 0x1054
    f32 field_0x1058;  // 0x1058
};

// The strength of each splash preset.
extern const f32 g_unk_7101647d68[8] __attribute__((visibility("hidden")));

// Raises column `i` of the surface by `amount`.
static inline void Raise_l905d8c(UnkLiquidSimulation_7100905d8c* self, s32 i, f32 amount) {
    self->field_0x854[i] += amount;
}

void fn_7100905d8c(void* obj, f32 value, u32 index, bool flag) {
    UnkLiquidSimulation_7100905d8c* self = static_cast<UnkLiquidSimulation_7100905d8c*>(obj);
    const f32 strength = g_unk_7101647d68[index];
    f32 scale = self->field_0x50 == 1 ? 0.5f : 1.0f;
    if (self->field_0x1054 == 0)
        return;
    if (!flag) {
        f32 last = self->field_0x1058;
        const f32 low = last - 0.001f;
        const f32 high = last + 0.001f;
        const bool changed = low >= value || high <= value;
        if (!changed)
            return;
    }
    if (value >= 0.0f && value <= 1.0f) {
        u32 idx = static_cast<u32>(static_cast<f32>(self->field_0x1054 - 1) * value);
        const f32 amount = strength * scale;
        self->field_0x854[idx] += amount * 0.5f;
        for (s32 i = idx - 1; i < static_cast<s32>(idx + 1); ++i) {
            const bool outside = i < 0 || i > static_cast<s32>(self->field_0x1054 - 1);
            if (!outside)
                Raise_l905d8c(self, i, amount * 0.3f);
        }
    }
    if (!flag)
        self->field_0x1058 = value;
}
