// The CSamusMagnetGloveMovementState::CParams unit: the angles from the actor to both ends of the magnet surface
// (+0x198, +0x19c), mirrored and swapped when facing the other way, and snapped to the axes when close enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <utility>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkMagnetSnapTunables_l9ac780 {
    u8 pad_0x0[0x22];
    bool snap_floor;         // 0x22
    f32 snap_floor_degrees;  // 0x24
    bool snap_wall;          // 0x28
    f32 snap_wall_degrees;   // 0x2c
};
static_assert(__builtin_offsetof(UnkMagnetSnapTunables_l9ac780, snap_wall_degrees) == 0x2c, "layout");

struct UnkMagnetActor_l9ac780 {
    u8 pad_0x0[0x38];
    Matrix44 matrix;  // 0x38
};

struct UnkMagnetMovement_l9ac780 {
    u8 pad_0x0[0x58];
    Vector3 facing;  // 0x58
};

struct UnkMagnetAngles_l9ac780 {
    u8 pad_0x0[0x30];
    UnkMagnetActor_l9ac780* actor;        // 0x30
    UnkMagnetMovement_l9ac780* movement;  // 0x38
    u8 pad_0x40[0x158];
    f32 start_angle;  // 0x198
    f32 end_angle;    // 0x19c
    bool field_0x1a0;
    u8 pad_0x1a1[0x1f];
    u32 kind;  // 0x1c0: 0 for a wall, 1 for a ceiling, 2 for a 45-degree ceiling
    u8 pad_0x1c4[0xc];
    UnkSegment2D surface;  // 0x1d0
};
static_assert(__builtin_offsetof(UnkMagnetAngles_l9ac780, surface) == 0x1d0, "layout");

static constexpr f32 kPi = 3.14159265f;
static constexpr f32 kTwoPi = 6.28318531f;
static constexpr f32 kHalfPi = 1.57079633f;
static constexpr f32 kThreeHalfPi = 4.71238898f;
static constexpr f32 kDegToRad = 0.0174532925f;

static inline const UnkMagnetSnapTunables_l9ac780& SnapTunables() {
    return reinterpret_cast<const UnkMagnetSnapTunables_l9ac780&>(g_tunable_samus_magnet_glove_movement_state);
}

inline bool IsNear(f32 angle, f32 target, f32 tolerance) {
    return angle - tolerance <= target && angle + tolerance >= target;
}

inline f32 Snapped(f32 angle, f32 target, f32 tolerance) {
    return IsNear(angle, target, tolerance) ? target : angle;
}

static inline void Flatten(CVector2D* out, const Vector3& position) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&position));
}

inline void AimAtEnds(UnkMagnetAngles_l9ac780* self, const CVector2D& center) {
    const UnkSegment2D& surface = self->surface;
    CVector2D to_start = {surface.start.x - center.x, surface.start.y - center.y};
    CVector2D to_end = {surface.end.x - center.x, surface.end.y - center.y};
    self->start_angle = atan2f(to_start.y, to_start.x);
    self->end_angle = atan2f(to_end.y, to_end.x);
}

void fn_71009ac780(UnkMagnetAngles_l9ac780* self) {
    CVector2D center;
    {
        const Matrix44& matrix = self->actor->matrix;
        Flatten(&center, Vector3(matrix.m[3], matrix.m[7], 0.0f));
    }

    if (self->kind == 1 || self->kind == 2) {
        AimAtEnds(self, center);
        const Vector3& facing = self->movement->facing;
        if (facing.x * 1.0f + facing.y * 0.0f + facing.z * 0.0f != 1.0f) {
            // Both angles turn to the other side, and the ends trade places.
            self->start_angle = kPi - self->start_angle;
            self->end_angle = kPi - self->end_angle;
            std::swap(self->start_angle, self->end_angle);
        }
        if (SnapTunables().snap_floor) {
            f32 start = self->start_angle;
            f32 tolerance = SnapTunables().snap_floor_degrees * kDegToRad;
            self->start_angle = Snapped(start, 0.0f, tolerance);
            self->end_angle = Snapped(self->end_angle, kPi, tolerance);
        }
    } else if (self->kind == 0) {
        UnkVec2Result normal = fn_7100125e78(&self->surface);
        f32 side = normal.x * 1.0f + normal.y * 0.0f;
        AimAtEnds(self, center);
        if (side == 1.0f) {
            self->end_angle += kTwoPi;
        } else {
            self->start_angle += kTwoPi;
            self->start_angle = kPi - self->start_angle;
            self->end_angle = kPi - self->end_angle;
            std::swap(self->start_angle, self->end_angle);
            self->end_angle += kTwoPi;
        }
        if (SnapTunables().snap_wall) {
            f32 start = self->start_angle;
            f32 tolerance = SnapTunables().snap_wall_degrees * kDegToRad;
            self->start_angle = Snapped(start, kHalfPi, tolerance);
            self->end_angle = Snapped(self->end_angle, kThreeHalfPi, tolerance);
        }
    }
    self->field_0x1a0 = false;
}
