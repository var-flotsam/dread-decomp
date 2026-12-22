// GUI::CHUD (unit 2751): takes the size and position of the HUD's anchored display object in screen
// units and writes them to the world's active marker slot. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2755.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkHudRef_l1e1404 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHud_l1e1404 {
    u8 pad_0x0[0x2c8];
    UnkHudRef_l1e1404* ref;  // 0x2c8

    UnkGuiDisplayObject* Target() const { return ref ? ref->target : nullptr; }
};

struct UnkMarkerSlot_l1e1404 {
    u8 pad_0x0[0xc];
    f32 pos_x;   // 0xc
    f32 pos_y;   // 0x10
    f32 size_x;  // 0x14
    f32 size_y;  // 0x18
    f32 alpha;   // 0x1c
    u8 pad_0x20[0x18];
};

struct UnkMarkerWorld_l1e1404 {
    u8 pad_0x0[0x98];
    UnkMarkerSlot_l1e1404 slot_a;  // 0x98
    UnkMarkerSlot_l1e1404 slot_b;  // 0xd0
    u8 pad_0x108[0xd63e40 - 0x108];
    u8 timer[0x10];  // 0xd63e40

    UnkMarkerSlot_l1e1404* Slot() { return fn_710002fb70(timer) ? &slot_b : &slot_a; }
};
static_assert(__builtin_offsetof(UnkMarkerWorld_l1e1404, timer) == 0xd63e40, "UnkMarkerWorld_l1e1404 layout");

f32 fn_71011cdf7c(UnkGuiDisplayObject* target);
__attribute__((visibility("hidden"))) extern f32 g_unk_7101cb6378[2];

// As its caller (src/game/GUI/CHUD/fn_71011dfeb0.cpp) declares it.
struct UnkPanel_71011dfeb0;

void fn_71011e1404(UnkPanel_71011dfeb0* panel) {
    UnkHud_l1e1404* self = reinterpret_cast<UnkHud_l1e1404*>(panel);
    if (!self->Target())
        return;
    UnkMarkerWorld_l1e1404* world = static_cast<UnkMarkerWorld_l1e1404*>(g_unk_7101d47310->field_0x2228);
    u32 width = fn_7100132fc0();
    u32 height = fn_7100132fd0();
    f32 screen_width = width;
    f32 screen_height = height;
    f32 margin_x = 0.0f / screen_width;
    f32 size_x = (self->Target()->field_0x78.width - (margin_x + margin_x)) * screen_width;
    f32 margin_y = 0.0f / screen_height;
    f32 size_y = (self->Target()->field_0x78.height - (margin_y + margin_y)) * screen_height;
    g_unk_7101cb6378[0] = size_x;
    g_unk_7101cb6378[1] = size_y;
    UnkMarkerSlot_l1e1404* slot = world->Slot();
    slot->size_x = size_x;
    slot->size_y = size_y;
    world->Slot()->alpha = 1.0f;
    UnkGuiDisplayObject* target = self->Target();
    f32 x = fn_71011f6240(&target->field_0x78, 1, target->field_0x78.anchor.vertical).x;
    f32 y = fn_71011cdf7c(self->Target());
    f32 pos_x = x * 2 - g_unk_7101647788.x;
    f32 pos_y = y * 2 - g_unk_7101647788.y;
    slot = world->Slot();
    slot->pos_x = pos_x;
    slot->pos_y = pos_y;
}
