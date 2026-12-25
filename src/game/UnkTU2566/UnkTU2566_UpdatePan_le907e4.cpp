// UnkTU2566 (CMinimapManager): moves the point at 0xd63d50 by the stick or eases it to zero, eases the view and sets
// the frame's two colours.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "types.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapMenuController.h"
#include "game/UnkPlayer.h"
#include "game/UnkSoundHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU39.h"
#include "game/nn/time.h"

struct UnkMinimapFrame_le907e4 {
    u8 pad_0x0[0x158];
    s32 mode;                           // 0x158
    base::math::CVector4D fill_color;   // 0x15c
    base::math::CVector4D edge_color;   // 0x16c
};

struct UnkMinimapGuiInner_le907e4 {
    u8 pad_0x0[0x78];
    UnkMinimapFrame_le907e4* frame;  // 0x78
};

struct UnkMinimapGui_le907e4 {
    u8 pad_0x0[0x178];
    UnkMinimapGuiInner_le907e4* inner;  // 0x178
};

struct UnkMapMenuHolder_le907e4 {
    u8 pad_0x0[0x10];
    UnkMapMenuController* controller;  // 0x10
};

struct UnkMinimapPan_le907e4 {
    base::math::CVector2D field_0x0;
    u8 pad_0x8[0x40 - 0x8];
    u8 zoom_timer[0xf0 - 0x40];         // 0x40
    u8 open_timer[0x1f0 - 0xf0];        // 0xf0
    UnkMapMenuHolder_le907e4* map_menu;  // 0x1f0
    u8 pad_0x1f8[0x200 - 0x1f8];
    UnkMinimapGui_le907e4* gui;  // 0x200
    u8 pad_0x208[0x470 - 0x208];
    f32 zoom_scale;   // 0x470
    bool field_0x474;
    bool field_0x475;
    bool field_0x476;
    f32 field_0x478;
    f32 field_0x47c;

    UnkMinimapFrame_le907e4* Frame() { return gui->inner->frame; }
    f32 OffsetScale() const { return field_0x476 ? 2.0f : 1.0f; }
};

struct UnkMinimapManager_le907e4 {
    u8 pad_0x0[0xa4];
    base::math::CVector4D view;  // 0xa4
    u8 pad_0xb4[0xb8 - 0xb4];
    f32 zoom;         // 0xb8
    f32 field_0xbc;
    u8 pad_0xc0[0xcc - 0xc0];
    bool use_zoom_scale;  // 0xcc
    u8 pad_0xcd[0xd63d50 - 0xcd];
    UnkMinimapPan_le907e4 pan;  // 0xd63d50
};

struct UnkMotion_le907e4 {
    u8 pad_0x0[0xfa];
    bool field_0xfa;
    u8 pad_0xfb[0x110 - 0xfb];
    f32 field_0x110;
    u8 pad_0x114[0x118 - 0x114];
    f32 field_0x118;
};

struct UnkMinimapTunableView_le907e4 {
    u8 pad_0x0[0x2a4];
    f32 field_0x2a4;
};

struct UnkInputAxes_le907e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual f32 GetAxis(u32 axis, u32 mask);
};

static UnkSoundHolder* GetHolder() {
    UnkSoundHolder* holder = g_unk_7101d47340;
    if (holder == nullptr) {
        holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return holder;
}

static inline f32 Blend(f32 current, f32 target) {
    const f32 keep = 0.6f;
    return current * keep + target * (1.0f - keep);
}

static inline bool CanPan(UnkMinimapManager_le907e4* self) {
    UnkMinimapPan_le907e4* pan = &self->pan;
    if (!fn_710002fb70(pan->open_timer) && fn_710002fb70(pan->zoom_timer))
        return false;
    if (pan->map_menu && pan->map_menu->controller && fn_7100b41e5c(pan->map_menu->controller))
        return false;
    f32 zoom = self->zoom;
    if (self->use_zoom_scale && !fn_710002fb70(pan->open_timer))
        zoom *= pan->zoom_scale;
    return zoom > 0.0f && !fn_7101196fd8(g_unk_7101d47330);
}

// While the flag at 0x476 is set, moves the point by the stick; the flag is cleared by the motion's values. False when
// the point stays.
static inline bool MoveByStick(UnkMinimapManager_le907e4* self, UnkPlayer* player) {
    UnkMinimapPan_le907e4* pan = &self->pan;
    if (!pan->field_0x476)
        return false;
    UnkMotion_le907e4* motion = static_cast<UnkMotion_le907e4*>(player->field_0x1f0);
    if ((motion->field_0x118 > 1.0f && !motion->field_0xfa) || motion->field_0x110 > 0.0f) {
        pan->field_0x476 = false;
        return false;
    }
    if (!pan->field_0x475)
        return false;
    UnkInputAxes_le907e4* axes = reinterpret_cast<UnkInputAxes_le907e4*>(GetHolder()->group);
    base::math::CVector2D dir;
    dir.x = axes->GetAxis(0x1000000, 0xfd);
    dir.y = axes->GetAxis(0x2000000, 0xfd);
    const f32 len = base::math::Length(dir);
    base::math::Normalize(dir);
    if (!(len > 0.1f))
        return false;
    const f32 ease = len * len * (2.0f - len);
    const UnkMinimapTunableView_le907e4& tunable =
        reinterpret_cast<const UnkMinimapTunableView_le907e4&>(g_tunable_minimap_manager);
    const f32 scale = tunable.field_0x2a4 * self->field_0xbc;
    dir.y = dir.y * ease * scale;
    dir.x = dir.x * ease * scale;
    const base::math::CVector2D target = dir + pan->field_0x0;
    fn_7100e9405c(reinterpret_cast<UnkMinimapOwner_le9405c*>(self), &target);
    return true;
}

// Scales the point down, and sets it to zero once it is short enough.
static inline void Shrink(UnkMinimapManager_le907e4* self, f32 dt) {
    base::math::CVector2D& point = self->pan.field_0x0;
    if (base::math::LengthSq(point) > 1.0f) {
        const f32 decay = powf(0.3f, dt * 10.0f);
        const base::math::CVector2D target = point * decay;
        fn_7100e9405c(reinterpret_cast<UnkMinimapOwner_le9405c*>(self), &target);
    } else {
        point.x = g_unk_7101647780.x;
        point.y = g_unk_7101647780.y;
    }
}

static inline void SetFrameColors(UnkMinimapPan_le907e4* pan) {
    base::math::UnkVector4D fill(0.0f, 0.0f, 1.0f, 1.0f);
    base::math::UnkVector4D edge(0.7f, 0.0f, 0.0f, 0.0f);
    if (pan->field_0x476) {
        fill.x = 0.408f;
        fill.y = 0.4f;
        fill.z = 0.593f;
        fill.w = 0.6f;
    }
    fn_710007b518(&pan->Frame()->fill_color, &fill);
    fn_710007b518(&pan->Frame()->edge_color, &edge);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e907e4(UnkMinimapManager_le907e4* self, f32 dt) {
    UnkMinimapPan_le907e4* pan = &self->pan;
    if (!fn_7100decc5c(g_unk_7101d47310) && !fn_7100deabe4(g_unk_7101d47310) && pan->field_0x474) {
        pan->Frame()->mode = 3;

        if (CanPan(self)) {
            UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
            if (player) {
                if (!MoveByStick(self, player))
                    Shrink(self, dt);
                g_unk_71727cc998 = pan->field_0x476;
            }
        } else {
            g_unk_71727cc998 = false;
            pan->field_0x476 = false;
        }

        const bool active = pan->field_0x476;
        const f32 offset_scale = pan->OffsetScale();
        self->view.z = Blend(self->view.z, pan->field_0x478 * offset_scale);
        self->view.w = Blend(self->view.w, pan->field_0x47c * offset_scale);
        self->view.x = Blend(self->view.x, active ? 0.7f : 0.83f);
        self->view.y = Blend(self->view.y, active ? -0.62f : -0.761f);

        SetFrameColors(pan);
    } else {
        g_unk_71727cc998 = false;
        pan->field_0x476 = false;
        pan->Frame()->mode = 0;
    }
}
