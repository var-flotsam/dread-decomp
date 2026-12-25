// GUI::CHUD (unit 2751): takes the size and position of the HUD's anchored display object in screen
// units and writes them to the world's active marker slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2755.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector2D;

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
    CVector2D position;  // 0xc
    CVector2D size;      // 0x14
    f32 alpha;           // 0x1c
    u8 pad_0x20[0x18];

    void SetSize(f32 x, f32 y) {
        size.x = x;
        size.y = y;
    }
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

f32 fn_71011cdf7c(char* p0);

extern CVector2D g_unk_7101cb6378 __attribute__((visibility("hidden")));  // the size last written; CHUD_Update_l1e1558.cpp reads it

// As its caller (src/game/GUI/CHUD/fn_71011dfeb0.cpp) declares it.
struct UnkPanel_71011dfeb0;

void fn_71011e1404(UnkPanel_71011dfeb0* panel) {
    UnkHud_l1e1404* self = reinterpret_cast<UnkHud_l1e1404*>(panel);
    if (!self->Target())
        return;
    UnkMarkerWorld_l1e1404* world = static_cast<UnkMarkerWorld_l1e1404*>(g_unk_7101d47310->field_0x2228);
    const u32 width = fn_7100132fc0();
    const u32 height = fn_7100132fd0();
    CVector2D screen;
    CVector2D margin;
    screen.x = width;
    margin.x = 0.0f / screen.x;
    screen.y = height;
    margin.y = 0.0f / screen.y;
    const CVector2D margins = {margin.x + margin.x, margin.y + margin.y};
    g_unk_7101cb6378.x = (self->Target()->field_0x78.width - margins.x) * screen.x;
    g_unk_7101cb6378.y = (self->Target()->field_0x78.height - margins.y) * screen.y;
    const f32 size_x = g_unk_7101cb6378.x;
    const f32 size_y = g_unk_7101cb6378.y;
    world->Slot()->SetSize(size_x, size_y);
    world->Slot()->alpha = 1.0f;

    UnkGuiDisplayObject* target = self->Target();
    const f32 x = fn_71011f6240(&target->field_0x78, 1, target->field_0x78.anchor.vertical).x;
    const f32 y = fn_71011cdf7c(reinterpret_cast<char*>(self->Target()));
    const CVector2D doubled = {x + x, y + y};
    CVector2D position;
    position.x = doubled.x - g_unk_7101647788.x;
    position.y = doubled.y - g_unk_7101647788.y;
    world->Slot()->position = position;
}
