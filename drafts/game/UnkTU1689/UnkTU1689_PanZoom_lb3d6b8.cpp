// GUI::CMapMenuController's unit (1689): the map menu's per-frame input: the area jump, the pan from
// the stick and the zoom from the two triggers. Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSoundHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/nn/time.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuController_ovb0203;
struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void fn_7100b3dbe0(UnkMapMenuController_ovb0203* self, const base::math::CVector2D* __attribute__((noescape)) pos);
void fn_7100b444ec(UnkMapMenuController_ovb0203* self, f32* x, f32* y);
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
void fn_7100e9867c(void* world, const CStrId& area);
void fn_7100e90e6c(UnkMinimapOwner* self);
void fn_7100e910fc(UnkMapData* map, const void* name);
void fn_7100e9405c(UnkMinimapOwner* self, const void* v);
extern UnkStateKey g_unk_71729f0210;
extern UnkStateKey g_unk_71729f0218;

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

// The map the menu moves over: its zoom range and the view's offset.
struct UnkMapWorld_lb3d6b8 {
    u8 pad_0x0[0xbc];
    f32 zoom;  // 0xbc
    f32 min_zoom;
    f32 max_zoom;
    f32 zoom_rate;  // 0xc8
    u8 pad_0xcc[0xd63d50 - 0xcc];
    base::math::CVector2D offset;  // 0xd63d50
    u8 pad_0xd63d58[0xd641d0 - 0xd63d58];
    CStrId shown_id;  // 0xd641d0
    u32 field_0xd641d8;
};

struct UnkRecordBox_lb3d6b8 {
    u8 pad_0x0[0x10];
    base::math::CVector2D min;  // 0x10
    base::math::CVector2D max;  // 0x18
};

struct UnkPanTunables_lb3d6b8 {
    u8 pad_0x0[0x2a0];
    f32 pan_speed;  // 0x2a0
    f32 pan_speed_held;  // 0x2a4
    u8 pad_0x2a8[0x8];
    f32 field_0x2b0;
};

struct UnkMapMenuPan_lb3d6b8 {
    u8 pad_0x0[0x231];
    bool held;  // 0x231
    u8 pad_0x232[0x276];
    f32 stick_length;  // 0x4c8
    f32 stick_length_final;  // 0x4cc
    u8 pad_0x4d0[0x8c0 - 0x4d0];
    u32 field_0x8c0;
};

struct UnkMapMenuId_lb3d6b8 {
    u8 pad_0x0[0x4a8];
    CStrId id;  // 0x4a8
    u8 pad_0x4b0[0x10];
    base::math::CVector2D target;  // 0x4c0
};

static inline UnkSoundHolder* SoundHolder_lb3d6b8() {
    if (!g_unk_7101d47340) {
        auto* h = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(h);
        g_unk_7101d47340 = h;
    }
    return g_unk_7101d47340;
}

void fn_7100b3d6b8(UnkMapMenuController_ovb0203* controller, f32 dt) {
    UnkMapMenuPan_lb3d6b8* self = reinterpret_cast<UnkMapMenuPan_lb3d6b8*>(controller);
    UnkMapMenuId_lb3d6b8* self_id = reinterpret_cast<UnkMapMenuId_lb3d6b8*>(controller);
    UnkMapWorld_lb3d6b8* world = static_cast<UnkMapWorld_lb3d6b8*>(g_unk_7101d47310->field_0x2228);
    UnkMenuInput_lb3d6b8* input = *reinterpret_cast<UnkMenuInput_lb3d6b8**>(SoundHolder_lb3d6b8());
    if (!input)
        return;
    const UnkPanTunables_lb3d6b8& tunables = reinterpret_cast<const UnkPanTunables_lb3d6b8&>(g_unk_71727ca410);
    if (input->IsPressed(0x2000, 0xfd)) {
        fn_7100e9867c(world, *fn_7100de9bf8(g_unk_7101d47310));
        // the record's box sits at its +0x10
        const UnkRecordBox_lb3d6b8* rect = static_cast<const UnkRecordBox_lb3d6b8*>(
            fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(world),
                          reinterpret_cast<UnkKeyHolder_le91018**>(&GameManagerIdTable().field_0x1f00), 0));
        if (rect) {
            base::math::CVector2D centre;
            centre.y = (rect->min.y + rect->max.y) * 0.5f;
            centre.x = (rect->min.x + rect->max.x) * 0.5f;
            fn_7100e910fc(reinterpret_cast<UnkMapData*>(world), &centre);
            fn_7100e94054(reinterpret_cast<UnkMapTimersView_b43a3*>(world), tunables.field_0x2b0);
        } else {
            world->shown_id = GameManagerIdTable().field_0x1f00;
            world->field_0xd641d8 = 0;
        }
        fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0210, controller);
    }
    bool was_held = self->held;
    self->held = input->IsDown(0x1000, 0xfd);
    if (!was_held && self->held)
        fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0218, controller);
    f32 x = input->Axis(0x400000, 0xfd);
    f32 y = input->Axis(0x800000, 0xfd);
    self->stick_length = sqrtf(x * x + y * y);
    base::math::CVector2D stick = {x, y};
    fn_7100b3dbe0(controller, &stick);
    if (!self->held && !self->field_0x8c0)
        fn_7100b444ec(controller, &x, &y);
    f32 length = sqrtf(x * x + y * y);
    self->stick_length_final = length;
    f32 dir_x = x;
    f32 dir_y = y;
    if (length != 0.0f) {
        dir_x = x / length;
        dir_y = y / length;
    }
    f32 ease = self->stick_length_final;
    ease = ease * ease * (2.0f - ease);
    f32 headroom = (world->max_zoom * 0.5f - world->zoom) / world->max_zoom;
    headroom = headroom > 0.0f ? headroom : 0.0f;
    f32 speed = (self->held ? tunables.pan_speed : tunables.pan_speed_held) * (world->zoom + headroom);
    base::math::CVector2D pan;
    pan.x = world->offset.x + dir_x * ease * speed;
    pan.y = world->offset.y + dir_y * ease * speed;
    fn_7100e9405c(reinterpret_cast<UnkMinimapOwner*>(world), &pan);
    bool zoom_in = input->IsPressed(0x100000, 0xfd);
    bool zoom_out = input->IsPressed(0x200000, 0xfd);
    if (zoom_in || zoom_out) {
        f32 amount = (static_cast<f32>(zoom_out) - static_cast<f32>(zoom_in)) * dt * world->zoom_rate * world->zoom;
        f32 zoom = world->zoom + amount;
        f32 clamped = !(zoom >= world->max_zoom) ? zoom : world->max_zoom;
        zoom = zoom > world->min_zoom ? clamped : world->min_zoom;
        fn_7100e94054(reinterpret_cast<UnkMapTimersView_b43a3*>(world), zoom);
    }
    if (y == 0.0f && x == 0.0f && self_id->id.data != &g_string_pool->empty) {
        fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(world));
        fn_7100e910fc(reinterpret_cast<UnkMapData*>(world), &self_id->target);
    }
}
