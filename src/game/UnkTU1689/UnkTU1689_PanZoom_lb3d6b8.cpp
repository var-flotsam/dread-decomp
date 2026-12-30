// build-flags: debug-info
// GUI::CMapMenuController's unit (1689): the map menu's per-frame input: the jump to the player's area, the
// pan from the stick and the zoom from the two triggers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkInputHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/nn/time.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkEnumType;
extern UnkEnumType g_unk_71729f0210;
extern UnkEnumType g_unk_71729f0218;

struct UnkMapMenu_lb3d404;
struct UnkMapMenuController_ovb0203;
struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void fn_7100b3dbe0(UnkMapMenuController_ovb0203* controller, const base::math::CVector2D* stick);
void fn_7100b444ec(UnkMapMenuController_ovb0203* controller, f32* __attribute__((noescape)) stick_x,
                   f32* __attribute__((noescape)) stick_y);
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
void fn_7100e9867c(void* world, const CStrId& area);

// The device the menu reads its buttons and sticks from.
struct UnkMenuInput_lb3d6b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool IsDown(u32 button, u32 mask);
    virtual bool IsPressed(u32 button, u32 mask);
    virtual void vf_0x40();
    virtual f32 Axis(u32 axis, u32 mask);
};

// Where the map is looked at from.
struct UnkMapView_lb3d6b8 {
    CVector2D offset;  // 0x0
    u8 pad_0x8[0x478];
    CStrId shown_id;    // 0x480
    u32 field_0x488;
};
static_assert(__builtin_offsetof(UnkMapView_lb3d6b8, shown_id) == 0x480, "UnkMapView_lb3d6b8 layout");

// The map the menu moves over: its zoom range and its view.
struct UnkMapWorld_lb3d6b8 {
    u8 pad_0x0[0xbc];
    f32 zoom;       // 0xbc
    f32 min_zoom;   // 0xc0
    f32 max_zoom;   // 0xc4
    f32 zoom_rate;  // 0xc8
    u8 pad_0xcc[0xd63d50 - 0xcc];
    UnkMapView_lb3d6b8 view;  // 0xd63d50
};
static_assert(__builtin_offsetof(UnkMapWorld_lb3d6b8, view) == 0xd63d50, "UnkMapWorld_lb3d6b8 layout");

struct UnkRecordBox_lb3d6b8 {
    u8 pad_0x0[0x10];
    CVector2D min;  // 0x10
    CVector2D max;  // 0x18
};

struct UnkPanTunables_lb3d6b8 {
    u8 pad_0x0[0x2a0];
    f32 pan_speed;       // 0x2a0
    f32 pan_speed_held;  // 0x2a4
    u8 pad_0x2a8[0x8];
    f32 jump_zoom;  // 0x2b0
};

struct UnkMapMenuPan_lb3d6b8 {
    u8 pad_0x0[0x231];
    bool held;  // 0x231
    u8 pad_0x232[0x276];
    CStrId id;  // 0x4a8
    u8 pad_0x4b0[0x10];
    CVector2D target;   // 0x4c0
    f32 stick_length;   // 0x4c8
    f32 pan_length;     // 0x4cc
    u8 pad_0x4d0[0x8c0 - 0x4d0];
    u32 id_count;  // 0x8c0
};
static_assert(__builtin_offsetof(UnkMapMenuPan_lb3d6b8, id) == 0x4a8, "UnkMapMenuPan_lb3d6b8 layout");
static_assert(__builtin_offsetof(UnkMapMenuPan_lb3d6b8, id_count) == 0x8c0, "UnkMapMenuPan_lb3d6b8 layout");

inline UnkMenuInput_lb3d6b8* MenuInput_lb3d6b8() {
    if (!g_unk_7101d47340) {
        auto* h = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(h);
        g_unk_7101d47340 = h;
    }
    return reinterpret_cast<UnkMenuInput_lb3d6b8*>(g_unk_7101d47340->input);
}

inline const UnkPanTunables_lb3d6b8& Tunables_lb3d6b8() {
    return reinterpret_cast<const UnkPanTunables_lb3d6b8&>(g_tunable_minimap_manager);
}

static inline CVector2D Scaled_lb3d6b8(const CVector2D& v, f32 s) {
    CVector2D out;
    out.x = v.x * s;
    out.y = v.y * s;
    return out;
}

static inline bool IsAtRest_lb3d6b8(CVector2D stick) {
    return stick.y == 0.0f && stick.x == 0.0f;
}

inline void PlaySound_lb3d6b8(UnkMapMenuPan_lb3d6b8* self, UnkEnumType* event) {
    fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(event), self);
}

void fn_7100b3d6b8(UnkMapMenu_lb3d404* menu, f32 dt) {
    UnkMapMenuPan_lb3d6b8* self = reinterpret_cast<UnkMapMenuPan_lb3d6b8*>(menu);
    UnkMapMenuController_ovb0203* controller = reinterpret_cast<UnkMapMenuController_ovb0203*>(menu);
    UnkMapWorld_lb3d6b8* world = static_cast<UnkMapWorld_lb3d6b8*>(g_unk_7101d47310->field_0x2228);
    UnkMenuInput_lb3d6b8* input = MenuInput_lb3d6b8();
    if (!input)
        return;
    UnkMapView_lb3d6b8& view = world->view;
    CVector2D position;
    if (input->IsPressed(0x2000, 0xfd)) {
        fn_7100e9867c(world, *fn_7100de9bf8(g_unk_7101d47310));
        const UnkRecordBox_lb3d6b8* box = static_cast<const UnkRecordBox_lb3d6b8*>(
            fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(world),
                          reinterpret_cast<UnkKeyHolder_le91018**>(&GameManagerIdTable().field_0x1f00), 0));
        if (box) {
            position = (box->min + box->max) * 0.5f;
            fn_7100e910fc(reinterpret_cast<UnkMapData*>(world), &position);
            fn_7100e94054(reinterpret_cast<UnkMapTimersView_b43a3*>(world), Tunables_lb3d6b8().jump_zoom);
        } else {
            view.shown_id = GameManagerIdTable().field_0x1f00;
            view.field_0x488 = 0;
        }
        PlaySound_lb3d6b8(self, &g_unk_71729f0210);
    }

    const bool was_held = self->held;
    self->held = input->IsDown(0x1000, 0xfd);
    if (self->held && self->held != was_held)
        PlaySound_lb3d6b8(self, &g_unk_71729f0218);

    const f32 stick_x = input->Axis(0x400000, 0xfd);
    f32 x = stick_x;
    const f32 stick_y = input->Axis(0x800000, 0xfd);
    f32 y = stick_y;
    self->stick_length = Length(CVector2D{stick_x, stick_y});
    const CVector2D stick{stick_x, stick_y};
    fn_7100b3dbe0(controller, &stick);
    if (!self->held && self->id_count == 0)
        fn_7100b444ec(controller, &x, &y);

    self->pan_length = Length(CVector2D{x, y});
    f32 pan_y = y;
    f32 pan_x = x;
    const f32 norm = Length(CVector2D{x, y});
    if (norm != 0.0f) {
        pan_x /= norm;
        pan_y /= norm;
    }
    const f32 length = self->pan_length;
    const f32 ease = length * length * (2.0f - length);
    const f32 zoom_now = world->zoom;
    const f32 max_zoom = world->max_zoom;
    const f32 half_zoom = max_zoom * 0.5f;
    const CVector2D eased = Scaled_lb3d6b8(CVector2D{pan_x, pan_y}, ease);
    const f32 pan_speed = !self->held ? Tunables_lb3d6b8().pan_speed : Tunables_lb3d6b8().pan_speed_held;
    const f32 headroom = (half_zoom - zoom_now) / max_zoom;
    const f32 extra_zoom = headroom > 0.0f ? headroom : 0.0f;
    const f32 step = zoom_now + extra_zoom;
    position = view.offset + Scaled_lb3d6b8(eased, pan_speed * step);
    fn_7100e9405c(reinterpret_cast<UnkMinimapOwner_le9405c*>(world), &position);

    const bool zoom_in = input->IsDown(0x100000, 0xfd);
    const bool zoom_out = input->IsDown(0x200000, 0xfd);
    if (!zoom_in && !zoom_out)
        return;
    const f32 grow = zoom_out ? 1.0f : 0.0f;
    const f32 shrink = zoom_in ? 1.0f : 0.0f;
    const f32 zoom_rate = world->zoom_rate;
    const f32 old_zoom = world->zoom;
    const f32 min_zoom = world->min_zoom;
    const f32 zoom = old_zoom + (grow - shrink) * dt * zoom_rate * old_zoom;
    fn_7100e94054(reinterpret_cast<UnkMapTimersView_b43a3*>(world),
                  zoom <= min_zoom ? min_zoom : zoom >= max_zoom ? max_zoom : zoom);
    if (IsAtRest_lb3d6b8(CVector2D{x, y}) && self->id.data != &g_string_pool->empty) {
        fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(world));
        fn_7100e910fc(reinterpret_cast<UnkMapData*>(world), &self->target);
    }
}
