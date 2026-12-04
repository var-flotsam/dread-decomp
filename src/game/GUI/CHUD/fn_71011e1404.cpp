// GUI::CHUD (unit 2751): from the HUD's anchored display object, works out its size and position in
// screen units and writes them to the world's active marker slot (chosen by a timer). Names and layouts
// are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiItemState.h"
#include "game/UnkTU2755.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkHudTarget_l1e1404 {
    u8 pad_0x0[0x78];
    UnkGuiItemState state;  // 0x78
};

struct UnkHudRef_l1e1404 {
    u8 pad_0x0[0x10];
    UnkHudTarget_l1e1404* target;  // 0x10
};

struct UnkHud_l1e1404 {
    u8 pad_0x0[0x2c8];
    UnkHudRef_l1e1404* ref;  // 0x2c8
};

struct UnkMarkerSlot_l1e1404 {
    u8 pad_0x0[0xc];
    f32 pos_x;   // 0xc
    f32 pos_y;   // 0x10
    f32 size_x;  // 0x14
    f32 size_y;  // 0x18
    f32 alpha;   // 0x1c
};

struct UnkMarkerWorld_l1e1404 {
    u8 pad_0x0[0x98];
    UnkMarkerSlot_l1e1404 slot_a;  // 0x98 (0x38 bytes)
    u8 pad_0xb8[0x18];
    UnkMarkerSlot_l1e1404 slot_b;  // 0xd0
};

f32 fn_71011cdf7c(UnkHudTarget_l1e1404* target);
__attribute__((visibility("hidden"))) extern f32 g_unk_7101cb6378[2];

static inline f32 ToScreenUnits(f32 extent, u32 pixels) {
    f32 margin = 0.0f / (f32)pixels;
    return (extent - (margin + margin)) * (f32)pixels;
}

// As its caller (src/game/GUI/CHUD/fn_71011dfeb0.cpp) declares it.
struct UnkPanel_71011dfeb0;

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71011e1404(UnkPanel_71011dfeb0* panel) {
    UnkHud_l1e1404* self = reinterpret_cast<UnkHud_l1e1404*>(panel);
    if (!self->ref || !self->ref->target)
        return;
    char* world_base = static_cast<char*>(g_unk_7101d47310->field_0x2228);
    UnkMarkerWorld_l1e1404* world = reinterpret_cast<UnkMarkerWorld_l1e1404*>(world_base);
    u32 width = fn_7100132fc0();
    u32 height = fn_7100132fd0();
    UnkHudTarget_l1e1404* target = self->ref->target;
    f32 size_x = ToScreenUnits(target->state.width, width);
    f32 size_y = ToScreenUnits(target->state.height, height);
    void* timer = world_base + 0xd63e40;
    g_unk_7101cb6378[0] = size_x;
    g_unk_7101cb6378[1] = size_y;
    UnkMarkerSlot_l1e1404* slot = fn_710002fb70(timer) ? &world->slot_b : &world->slot_a;
    slot->size_x = size_x;
    slot->size_y = size_y;
    slot = fn_710002fb70(timer) ? &world->slot_b : &world->slot_a;
    slot->alpha = 1.0f;
    UnkHudTarget_l1e1404* anchored = self->ref ? self->ref->target : nullptr;
    UnkGuiPos pos = fn_71011f6240(&anchored->state, 1, anchored->state.anchor.vertical);
    f32 y = fn_71011cdf7c(self->ref ? self->ref->target : nullptr);
    f32 pos_x = pos.x * 2 - g_unk_7101647788.x;
    f32 pos_y = y * 2 - g_unk_7101647788.y;
    slot = fn_710002fb70(timer) ? &world->slot_b : &world->slot_a;
    slot->pos_x = pos_x;
    slot->pos_y = pos_y;
}
