// CBossCameraCtrl's unit (1164): moves and zooms the boss camera to frame its targets while keeping the
// player on screen.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossCameraCtrl.h"
#include "game/UnkBox3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::math::CVector3D;

struct UnkDropCameraVec3 {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkCameraSettings_l75012c {
    u8 pad_0x0[0xe4];
    f32 fov;  // 0xe4, degrees
};

struct UnkBossCameraSettings_l75012c {
    u8 pad_0x0[0x40];
    f32 min_distance;  // 0x40
    f32 max_distance;  // 0x44
};

template <class T>
struct UnkSettingsRef_l75012c {
    u8 pad_0x0[0x10];
    T* settings;  // 0x10
};

struct UnkBossCameraView_l75012c {
    u8 pad_0x0[0x8c];
    f32 field_0x8c;
    u8 pad_0x90[0x20];
    UnkSettingsRef_l75012c<UnkCameraSettings_l75012c>* camera;    // 0xb0
    UnkSettingsRef_l75012c<UnkBossCameraSettings_l75012c>* boss;  // 0xb8
    u8 pad_0xc0[0x184];
    base::math::CVector3D position;  // 0x244
    u8 pad_0x250[0x4];
    f32 distance;         // 0x254
    f32 target_distance;  // 0x258
    f32 distance_speed;   // 0x25c
    u8 pad_0x260[0x48];
    u32 target_count;  // 0x2a8
    u8 pad_0x2ac[0x1c];
    base::math::CVector3D view_max;  // 0x2c8
    base::math::CVector3D field_0x2d4;
    base::math::CVector3D field_0x2e0;
    base::math::CVector3D view_min;      // 0x2ec
    base::math::CVector3D prev_box_max;  // 0x2f8
    u8 pad_0x304[0x18];
    base::math::CVector3D prev_box_min;  // 0x31c
    base::math::CVector3D box_max;       // 0x328
    base::math::CVector3D box_min;       // 0x334
};
static_assert(__builtin_offsetof(UnkBossCameraView_l75012c, box_min) == 0x334, "");

struct UnkMovement_l75012c {
    virtual const base::reflection::CType* refl_GetDynamicClass();
};

struct UnkPlayerView_l75012c {
    u8 pad_0x0[0x1f0];
    UnkMovement_l75012c* movement;  // 0x1f0
    u8 pad_0x1f8[0x190];
    base::math::Vector3 size;  // 0x388
    f32 extra_height;          // 0x394
};
static_assert(__builtin_offsetof(UnkPlayerView_l75012c, extra_height) == 0x394, "");

struct UnkBox2_l74f2f0 {
    base::math::CVector2D min;
    base::math::CVector2D max;

    explicit UnkBox2_l74f2f0(const UnkBox3& box) {
        fn_710007b430(&min, &box.min);
        fn_710007b430(&max, &box.max);
    }
};

extern base::math::CVector2D g_unk_710164aa70;  // The margin around the box.
__attribute__((visibility("hidden"))) extern const base::math::CVector3D g_unk_710164aa20;

UnkBox3 fn_710074fd08(UnkBossCameraCtrl_ovb0008* self);  // the box around the targets
// The margins to keep on the left and right of the player.
void fn_710074fa64(void* self, const CVector3D* pos, const f32* width, f32* out_left, f32* out_right);
void fn_71007654b0(const base::math::Vector3* pos, f32 fov, const base::math::Vector3* dir,
                   const base::math::Vector3* plane, base::math::Vector3* c0, base::math::Vector3* c1,
                   base::math::Vector3* c2, base::math::Vector3* c3, bool flat, bool inset);

// The same three floats as the type that is copied a component at a time.
inline base::math::Vector3& AsVector3(base::math::CVector3D& v) {
    return reinterpret_cast<base::math::Vector3&>(v);
}

inline const base::math::Vector3& AsVector3(const base::math::CVector3D& v) {
    return reinterpret_cast<const base::math::Vector3&>(v);
}

// The player's size, with the player it was read from.
static inline base::math::Vector3 PlayerSize(UnkPlayer** player) {
    base::math::Vector3 size(0.0f, 0.0f, 0.0f);
    *player = fn_7100dec788(g_unk_7101d47310);
    if (*player) {
        const UnkPlayerView_l75012c* view = reinterpret_cast<const UnkPlayerView_l75012c*>(*player);
        size = view->size;
        size.y += view->extra_height;
    }
    return size;
}

// A point of the plane z = 0, copied word by word.
static inline void SetOnPlane(base::math::CVector3D* out, const base::math::CVector2D& point) {
    *out = base::math::CVector3D{point.x, point.y, 0.0f};
}

// The greater of the two distances, and whether it is less than what is needed to fit the box.
inline bool IsNearer(f32 needed, const f32& target, const f32& distance, f32* zoom) {
    *zoom = target >= distance ? target : distance;
    return *zoom < needed + 0.001f;
}

// Whether both hold.
inline bool Both(bool a, bool b) {
    return a && b;
}

static inline void ResetSpeed(UnkBossCameraView_l75012c* self) {
    if (self->target_distance > self->distance)
        self->distance_speed = 10.0f;
    else if (self->target_distance < self->distance)
        self->distance_speed = 5.0f;
}

void fn_710075012c(UnkBossCameraCtrl_ovb0008* ctrl) {
    UnkBossCameraView_l75012c* self = reinterpret_cast<UnkBossCameraView_l75012c*>(ctrl);
    if (!(self->camera && self->camera->settings && self->boss && self->boss->settings)) {
        return;
    }
    fn_710074f550(ctrl);
    if (!fn_7100dec788(g_unk_7101d47310) || !self->target_count) {
        return;
    }

    base::math::Vector3 player_position(0.0f, 0.0f, 0.0f);
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (player) {
        UnkMovement_l75012c* movement = reinterpret_cast<UnkPlayerView_l75012c*>(player)->movement;
        bool morphed = movement && fn_710009d50c(movement->refl_GetDynamicClass(),
                                                 reinterpret_cast<const base::reflection::CType*>(fn_710093b204()));
        player_position = *reinterpret_cast<const base::math::Vector3*>(fn_7100d7c9f4(player));
        if (morphed) {
            player_position.y += 84.655952f;
        }
    }
    const f32 player_z = player_position.z;

    UnkPlayer* sized;
    base::math::Vector3 player_size = PlayerSize(&sized);
    f32 left_margin;
    f32 right_margin;
    fn_710074fa64(sized, reinterpret_cast<const base::math::CVector3D*>(&player_position), &player_size.x, &left_margin,
                  &right_margin);

    UnkBox2_l74f2f0 box(fn_710074fd08(ctrl));
    SetOnPlane(&self->box_max, box.max);
    SetOnPlane(&self->box_min, box.min);
    AsVector3(self->position) = base::math::Vector3((self->box_min.x + self->box_max.x) * 0.5f,
                                                    (self->box_min.y + self->box_max.y) * 0.5f, player_z);
    f32 half_width = (box.max.x - box.min.x) * 0.5f;
    const f32 old_target = self->target_distance;
    base::math::CVector2D margin = g_unk_710164aa70;
    f32 width = half_width + margin.x;
    f32 half_height = (box.max.y - box.min.y) * 0.5f;
    f32 height = (margin.y + half_height) * (5.0f / 3.0f);
    f32 extent = height > width ? height : width;
    const f32 max_distance = self->boss->settings->max_distance;
    f32 fit = extent / tanf(self->camera->settings->fov * 0.5f * 0.017453292f);
    const f32 min_distance = self->boss->settings->min_distance;
    const f32 target = fit <= min_distance ? min_distance : (fit >= max_distance ? max_distance : fit);
    const f32 distance = self->distance;
    self->target_distance = target;

    f32 zoom = target;
    if (IsNearer(fit, target, distance, &zoom)) {
        bool check_right = true;
        fn_71007654b0(&AsVector3(base::math::CVector3D{0.0f, 0.0f, 1.0f} * zoom + self->position), self->field_0x8c,
                      &AsVector3(g_unk_710164aa20), &AsVector3(self->position), &AsVector3(self->view_max),
                      &AsVector3(self->field_0x2d4), &AsVector3(self->field_0x2e0), &AsVector3(self->view_min), true,
                      true);

        const f32 player_left = player_position.x - player_size.x * 0.5f;
        const f32 view_left = self->view_min.x;
        const f32 left = player_left - left_margin;
        if (left < view_left) {
            self->position.x -= view_left - left;
            check_right = false;
        }
        const f32 view_right = self->view_max.x;
        const f32 right = player_position.x + player_size.x * 0.5f + right_margin;
        if (Both(check_right, right > view_right)) {
            self->position.x = right - view_right + self->position.x;
        }

        const f32 view_bottom = self->view_min.y;
        const f32 bottom = player_position.y - player_size.y * 0.5f - 200.0f;
        if (bottom < view_bottom) {
            self->position.y -= view_bottom - bottom;
        } else {
            const f32 player_top = player_position.y + player_size.y * 0.5f;
            const f32 view_top = self->view_max.y;
            const f32 top = player_top + 250.0f;
            if (top > view_top) {
                self->position.y = top - view_top + self->position.y;
            }
        }
    }

    AsVector3(self->prev_box_max) = AsVector3(self->box_max);
    AsVector3(self->prev_box_min) = AsVector3(self->box_min);
    const bool grows = self->target_distance >= old_target;
    if (grows) {
        if (old_target >= self->distance) {
            const f32 speed = self->distance_speed * (extent / 10000.0f + 1.025f);
            self->distance_speed = !(speed <= 1.0f) ? (!(speed >= 1000.0f) ? speed : 1000.0f) : 1.0f;
            return;
        }
    }
    if (self->target_distance <= old_target) {
        if (old_target < self->distance) {
            const f32 speed = self->distance_speed * 1.025f;
            self->distance_speed = !(speed <= 1.0f) ? (!(speed >= 1000.0f) ? speed : 1000.0f) : 1.0f;
            return;
        }
    }
    ResetSpeed(self);
}
