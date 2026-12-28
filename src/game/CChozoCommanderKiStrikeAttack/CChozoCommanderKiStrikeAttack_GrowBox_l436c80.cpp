// CChozoCommanderKiStrikeAttack's unit (tools/tu_map.py unit 653): grows a bounding box by the point the strike
// is at: the Chozo Commander AI component's spot for the side the owner faces, eased in from the start point
// over the attack's first 1.2 seconds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU53.h"
#include "game/UnkVec2.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

// The Chozo Commander AI component: where the strike goes, with another x when the owner faces right.
struct UnkKiStrikeAI_l436c80 : ReflectedObject {
    u8 pad_0x8[0x15d14];
    UnkVec2 spot;      // 0x15d1c
    f32 spot_right_x;  // 0x15d24
};
static_assert(__builtin_offsetof(UnkKiStrikeAI_l436c80, spot) == 0x15d1c, "layout");

struct UnkKiStrikeOwner_l436c80 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1c8];
    UnkKiStrikeAI_l436c80* ai;  // 0x240, when it is the Chozo Commander's
};
static_assert(__builtin_offsetof(UnkKiStrikeOwner_l436c80, ai) == 0x240, "layout");

struct UnkKiStrikeBox_l436c80 {
    Vector3 min;
    Vector3 max;

    void Add(const Vector3& point) {
        min = Vector3(min.x < point.x ? min.x : point.x, min.y < point.y ? min.y : point.y,
                      min.z < point.z ? min.z : point.z);
        max = Vector3(max.x > point.x ? max.x : point.x, max.y > point.y ? max.y : point.y,
                      max.z > point.z ? max.z : point.z);
    }
};

struct UnkKiStrike_l436c80 {
    void* vtable;
    UnkKiStrikeOwner_l436c80* owner;  // 0x8
    f32 time;                         // 0x10
    u8 pad_0x14[0x44];
    u32 state;  // 0x58
    u8 pad_0x5c[0x10];
    Vector3 start;  // 0x6c
};

static inline f32 Clamp01(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

// The point at `x` and the height of `spot`, in the plane the fight is in.
static inline Vector3 AtX(const UnkVec2& spot, f32 x) {
    return Vector3(x, spot.y, 0.0f);
}

static inline Vector3 Scaled(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline Vector3 Sum(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vector3 Lerp(const Vector3& from, const Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    return Sum(Scaled(to, t), Scaled(from, 1.0f - t));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100436c80(UnkKiStrike_l436c80* self, UnkKiStrikeBox_l436c80* box) {
    if (self->state == 5)
        return;
    UnkKiStrikeAI_l436c80* ai = self->owner->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708()))
        return;

    UnkVec2 spot(ai->spot);
    f32 x = spot.x;
    if (fn_710002614c(&self->owner->transform).m[2] > 0.0f)
        x = ai->spot_right_x;
    f32 t = fn_7100076020(Clamp01(self->time / 1.2f), "22");
    box->Add(Lerp(self->start, AtX(spot, x), t));
}
