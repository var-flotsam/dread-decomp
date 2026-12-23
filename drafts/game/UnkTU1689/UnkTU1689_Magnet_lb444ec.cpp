// The map menu's unit (tools/tu_map.py unit 1689, hint GUI::CMapMenuController): while the stick is near
// rest, pulls the map view toward the nearest record (doors get a shifted box) or snaps onto it.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkXformNode.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

#include <math.h>

using base::global::CStrId;

struct UnkMapCamera_lb444ec {
    u8 pad_0x0[0x20];
    UnkXformNode xform;  // 0x20
};

// The world the game manager keeps at +0x2228: the visible rectangle, its camera and its zoom.
struct UnkMapView_lb444ec {
    u8 pad_0x0[0xd63d30];
    f32 view_x0;  // 0xd63d30
    f32 view_y0;  // 0xd63d34
    f32 view_x1;  // 0xd63d38
    f32 view_y1;  // 0xd63d3c
    u8 pad_0xd63d40[0xd63f48 - 0xd63d40];
    UnkMapCamera_lb444ec* camera;  // 0xd63f48
    u8 pad_0xd63f50[0xd643e4 - 0xd63f50];
    f32 zoom;  // 0xd643e4

    base::math::CVector2D Center() const { return {(view_x0 + view_x1) * 0.5f, (view_y0 + view_y1) * 0.5f}; }
};

// A record of the map (fn_7100e91018): its kind, its position and its box.
struct UnkMapRecord_lb444ec {
    CStrId* kind;
    f32 x;   // 0x8
    f32 y;   // 0xc
    f32 x0;  // 0x10
    f32 y0;  // 0x14
    f32 x1;  // 0x18
    f32 y1;  // 0x1c
};

struct UnkMapMenuController_lb444ec {
    u8 pad_0x0[0x4a8];
    CStrId id;  // 0x4a8
    u8 pad_0x4b0[0x8];
    CStrId target;  // 0x4b8
    f32 target_x;   // 0x4c0
    f32 target_y;   // 0x4c4
};

struct UnkMapTunable_lb444ec {
    u8 pad_0x0[0x29c];
    f32 pull;  // 0x29c
};

struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
struct UnkMmOwner_b0199;
void fn_7100e910fc(UnkMmOwner_b0199* self, const f32* pos);
void fn_7100b43414(UnkMapMenuController_lb444ec* self, const base::math::CVector2D* from, CStrId* found, u32* index,
                   f32 range);
struct UnkEnumType;
extern UnkEnumType g_unk_71729f0220;
__attribute__((visibility("hidden"))) extern bool g_unk_7172763d58;

static inline f32 ClampUnit_lb444ec(f32 v) {
    return v > -1.0f ? (!(v >= 1.0f) ? v : 1.0f) : -1.0f;
}

void fn_7100b444ec(UnkMapMenuController_lb444ec* self, f32* stick_x, f32* stick_y) {
    if (!(fabsf(*stick_x) < 0.2f))
        return;
    if (!(fabsf(*stick_y) < 0.2f))
        return;
    UnkMapView_lb444ec* map = static_cast<UnkMapView_lb444ec*>(g_unk_7101d47310->field_0x2228);
    if (self->target.data != &g_string_pool->empty) {
        base::math::Vector3 eye = fn_7100206154(&map->camera->xform);
        base::math::CVector2D pos;
        fn_710007b430(&pos, reinterpret_cast<const base::math::CVector3D*>(&eye));
        f32 dx = self->target_x - pos.x;
        f32 dy = self->target_y - pos.y;
        if (dx * dx + dy * dy < 0.01f)
            return;
    }
    f32 range = map->zoom * 250.0f;
    CStrId found;
    u32 index = 0;
    base::math::CVector2D center = map->Center();
    fn_7100b43414(self, &center, &found, &index, range);
    if (found.data == &g_string_pool->empty) {
        self->target.Reset();
        g_unk_7172763d58 = false;
        return;
    }
    UnkMapRecord_lb444ec* record = static_cast<UnkMapRecord_lb444ec*>(
        fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(map), reinterpret_cast<UnkKeyHolder_le91018**>(&found), index));
    f32 x0, y0, x1, y1;
    if (*record->kind == g_unk_71727c8198) {
        y0 = record->y + 0.0f;
        x0 = record->x + -100.0f;
        x1 = record->x + -50.0f;
        y1 = record->y + 300.0f;
    } else if (*record->kind == g_unk_71727c81a0) {
        y0 = record->y + 0.0f;
        x0 = record->x + 50.0f;
        x1 = record->x + 100.0f;
        y1 = record->y + 300.0f;
    } else {
        x1 = record->x1;
        y1 = record->y1;
        x0 = record->x0;
        y0 = record->y0;
    }
    f32 cx = (x0 + x1) * 0.5f;
    f32 cy = (y0 + y1) * 0.5f;
    base::math::CVector2D view = map->Center();
    f32 dy = cy - view.y;
    f32 dx = cx - view.x;
    f32 strength = sqrtf(dx * dx + dy * dy) / range;
    bool push = false;
    f32 clamped = 1.0f;
    if (strength > 0.0f) {
        if (strength >= 1.0f) {
            push = true;
        } else if (!(strength < 0.07f)) {
            clamped = strength;
            push = true;
        }
    }
    {
        if (push) {
            f32 u = 1.0f - clamped * 0.5f;
            f32 pull = reinterpret_cast<UnkMapTunable_lb444ec*>(&g_tunable_minimap_manager)->pull;
            f32 ease;
            if (u < 0.5f)
                ease = u * (u + u);
            else
                ease = u * 4.0f + u * (u * -2.0f) + -1.0f;
            f32 move_x = dx / range + static_cast<f32>((dx > 0.0f) - (dx < 0.0f)) * 0.1f;
            f32 move_y = dy / range + static_cast<f32>((dy > 0.0f) - (dy < 0.0f)) * 0.1f;
            f32 speed = pull * ease;
            *stick_x = ClampUnit_lb444ec(move_x) * (speed * (1.0f - fabsf(*stick_x)));
            *stick_y = ClampUnit_lb444ec(move_y) * (speed * (1.0f - fabsf(*stick_y)));
            if (!g_unk_7172763d58 && self->id.data == &g_string_pool->empty) {
                fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0220), self);
                g_unk_7172763d58 = true;
            }
            return;
        }
    }
    self->target = found;
    self->target_x = cx;
    self->target_y = cy;
    fn_7100e910fc(reinterpret_cast<UnkMmOwner_b0199*>(map), &self->target_x);
    g_unk_7172763d58 = false;
}
