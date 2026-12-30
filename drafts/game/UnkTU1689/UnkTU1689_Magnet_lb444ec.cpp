// GUI::CMapMenuController's unit (1689): while the stick is near rest, pulls the map view toward the nearest
// record (doors get a shifted box) or snaps onto it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkXformNode.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkMapCamera_lb444ec {
    u8 pad_0x0[0x20];
    UnkXformNode xform;  // 0x20
};

// The visible part of the map: its rectangle, its camera and its zoom.
struct UnkMapView_lb444ec {
    CVector2D min;  // 0x0
    CVector2D max;  // 0x8
    u8 pad_0x10[0x208];
    UnkMapCamera_lb444ec* camera;  // 0x218
    u8 pad_0x220[0x494];
    f32 zoom;  // 0x6b4

    CVector2D Center() const { return (min + max) * 0.5f; }
};
static_assert(__builtin_offsetof(UnkMapView_lb444ec, zoom) == 0x6b4, "UnkMapView_lb444ec layout");

struct UnkMapWorld_lb444ec {
    u8 pad_0x0[0xd63d30];
    UnkMapView_lb444ec view;  // 0xd63d30
};

// A record of the map (fn_7100e91018): its kind, its position and its box.
struct UnkMapRecord_lb444ec {
    const CStrId* kind;
    CVector2D position;  // 0x8
    CVector2D min;       // 0x10
    CVector2D max;       // 0x18
};

struct UnkMapMenuMagnet_lb444ec {
    u8 pad_0x0[0x4a8];
    CStrId id;  // 0x4a8
    u8 pad_0x4b0[0x8];
    CStrId target;              // 0x4b8
    CVector2D target_position;  // 0x4c0
};

struct UnkMapTunable_lb444ec {
    u8 pad_0x0[0x29c];
    f32 pull;  // 0x29c
};

struct UnkMapMenuController_ovb0203;
struct UnkMapMenu_lb3d508;
struct UnkMapPoint_lb3d508;
struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
void fn_7100b43414(UnkMapMenu_lb3d508* self, const UnkMapPoint_lb3d508* point, CStrId* id, u32* mode, f32 scale);
struct UnkEnumType;
extern UnkEnumType g_unk_71729f0220;
extern u8 g_unk_7172763d58 __attribute__((visibility("hidden")));  // bit 0: no sound for the next change

inline f32 Clamp_lb444ec(f32 v, f32 low, f32 high) {
    return v <= low ? low : v >= high ? high : v;
}

inline f32 Sign_lb444ec(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// How far a record is, as a share of the range it pulls from: false when it is near enough to snap onto.
inline bool IsApart_lb444ec(f32 share, f32* apart) {
    if (share <= 0.0f)
        return false;
    if (share >= 1.0f) {
        *apart = 1.0f;
        return true;
    }
    if (share < 0.07f)
        return false;
    *apart = share;
    return true;
}

// Slow at both ends, fast in the middle.
inline f32 EaseInOut_lb444ec(f32 t) {
    return t < 0.5f ? t * (t + t) : t * 4.0f + t * (t * -2.0f) + -1.0f;
}

static inline CVector2D Divided_lb444ec(const CVector2D& v, f32 s) {
    return CVector2D{v.x / s, v.y / s};
}

void fn_7100b444ec(UnkMapMenuController_ovb0203* controller, f32* __attribute__((noescape)) stick_x,
                   f32* __attribute__((noescape)) stick_y) {
    UnkMapMenuMagnet_lb444ec* self = reinterpret_cast<UnkMapMenuMagnet_lb444ec*>(controller);
    if (!(fabsf(*stick_x) < 0.2f) || !(fabsf(*stick_y) < 0.2f))
        return;
    UnkMapWorld_lb444ec* world = static_cast<UnkMapWorld_lb444ec*>(g_unk_7101d47310->field_0x2228);
    UnkMapView_lb444ec& view = world->view;
    if (self->target.data != &g_string_pool->empty) {
        const base::math::Vector3 eye = fn_7100206154(&view.camera->xform);
        CVector2D position;
        fn_710007b430(&position, reinterpret_cast<const base::math::CVector3D*>(&eye));
        if (LengthSq(self->target_position - position) < 0.01f)
            return;
    }

    const f32 range = view.zoom * 250.0f;
    CStrId found;
    u32 index = 0;
    {
        const CVector2D center = view.Center();
        fn_7100b43414(reinterpret_cast<UnkMapMenu_lb3d508*>(self), reinterpret_cast<const UnkMapPoint_lb3d508*>(&center),
                      &found, &index, range);
    }
    if (found.data != &g_string_pool->empty) {
        const UnkMapRecord_lb444ec* record = static_cast<const UnkMapRecord_lb444ec*>(
            fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(world),
                          reinterpret_cast<UnkKeyHolder_le91018**>(&found), index));
        CVector2D max;
        CVector2D min;
        if (*record->kind == g_unk_71727c8198) {
            min = record->position + CVector2D{-100.0f, 0.0f};
            max = record->position + CVector2D{-50.0f, 300.0f};
        } else if (*record->kind == g_unk_71727c81a0) {
            min = record->position + CVector2D{50.0f, 0.0f};
            max = record->position + CVector2D{100.0f, 300.0f};
        } else {
            max = record->max;
            min = record->min;
        }
        const CVector2D center = (min + max) * 0.5f;
        const CVector2D at = view.Center();
        CVector2D offset;
        offset.y = center.y - at.y;
        offset.x = center.x - at.x;
        f32 distance;
        if (!IsApart_lb444ec(Length(offset) / range, &distance)) {
            self->target = found;
            self->target_position.x = center.x;
            self->target_position.y = center.y;
            fn_7100e910fc(reinterpret_cast<UnkMapData*>(world), &self->target_position);
            g_unk_7172763d58 = 0;
        } else {
            const f32 pull = reinterpret_cast<const UnkMapTunable_lb444ec&>(g_tunable_minimap_manager).pull;
            const f32 ease = EaseInOut_lb444ec(1.0f - distance * 0.5f);
            const CVector2D nudge{Sign_lb444ec(offset.x) * 0.1f, Sign_lb444ec(offset.y) * 0.1f};
            const f32 strength = ease * pull;
            const CVector2D part = Divided_lb444ec(offset, range);
            const CVector2D share = part + nudge;
            *stick_x = (1.0f - fabsf(*stick_x)) * strength * Clamp_lb444ec(share.x, -1.0f, 1.0f);
            *stick_y = (1.0f - fabsf(*stick_y)) * strength * Clamp_lb444ec(share.y, -1.0f, 1.0f);
            if (!(g_unk_7172763d58 & 1) && self->id.data == &g_string_pool->empty) {
                fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0220), self);
                g_unk_7172763d58 = 1;
            }
        }
    } else {
        self->target.Reset();
        g_unk_7172763d58 = 0;
    }
}
