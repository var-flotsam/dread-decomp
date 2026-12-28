// Unit 227: sets a light up from its entry in a source's list: its values, and a curve for each value that the
// entry has keys for; then moves it to time 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU227.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Vector3;

// The keys of a vector's components; a component without keys keeps its value.
struct UnkLightKeys3 {
    UnkLightKeys* x;
    UnkLightKeys* y;
    UnkLightKeys* z;
};

struct UnkLightKeys4 {
    UnkLightKeys* x;
    UnkLightKeys* y;
    UnkLightKeys* z;
    UnkLightKeys* w;
};

// A light's description.
struct UnkLightEntry {
    const char* name;
    u32 field_0x8;
    f32 near_distance;           // 0xc
    f32 far_distance;            // 0x10
    f32 inner_angle;             // 0x14
    f32 outer_angle;             // 0x18
    u32 field_0x1c;
    Vector3 position;            // 0x20
    CVector4D color1;            // 0x2c
    CVector4D color0;            // 0x3c
    CVector4D color2;            // 0x4c
    CVector4D color3;            // 0x5c
    CVector3D direction;         // 0x6c
    CVector4D field_0x78;
    s32 end_mode;                // 0x88
    f32 length;                  // 0x8c
    UnkLightKeys* near_keys;     // 0x90
    UnkLightKeys* far_keys;      // 0x98
    UnkLightKeys3* position_keys;   // 0xa0
    UnkLightKeys4* color1_keys;     // 0xa8
    UnkLightKeys4* color0_keys;     // 0xb0
    UnkLightKeys4* color2_keys;     // 0xb8
    UnkLightKeys4* color3_keys;     // 0xc0
    UnkLightKeys3* direction_keys;  // 0xc8
};
static_assert(__builtin_offsetof(UnkLightEntry, end_mode) == 0x88, "UnkLightEntry layout");
static_assert(__builtin_offsetof(UnkLightEntry, direction_keys) == 0xc8, "UnkLightEntry layout");

template <class Curve>
static inline Curve* NewCurve() {
    return new (AllocateObject(sizeof(Curve), 0x27)) Curve;
}

// The values that components without keys keep.
static inline void SetDefaults(UnkLightCurve3* const& curve, const Vector3& value) {
    curve->x.default_value = value.x;
    curve->y.default_value = value.y;
    curve->z.default_value = value.z;
}

static inline void SetDefaults(UnkLightCurve4* const& curve, const CVector4D& value) {
    curve->x.default_value = value.x;
    curve->y.default_value = value.y;
    curve->z.default_value = value.z;
    curve->w.default_value = value.w;
}

static inline void Copy(const CVector4D& from, CVector4D& to) { fn_710007b518(&to, &from); }

template <class T>
static inline void Swap(T& a, T& b) {
    T held = a;
    a = b;
    b = held;
}

struct UnkTU227Selector;
struct UnkTU227Entry;
void fn_710019ebb4(UnkTU227Selector* self, UnkTU227Entry* source) {
    UnkAnimatedLight* light = reinterpret_cast<UnkAnimatedLight*>(self);
    const UnkLightEntry* entry = reinterpret_cast<const UnkLightEntry*>(source);

    light->field_0x20 = entry->field_0x8;
    light->position = entry->position;
    CVector3D direction = Normalized(entry->direction);
    light->direction.x = direction.x;
    light->direction.y = direction.y;
    light->direction.z = direction.z;
    Copy(entry->color0, light->color0);
    Copy(entry->color2, light->color2);
    Copy(entry->color3, light->color3);
    Copy(entry->color1, light->color1);
    light->field_0x94 = entry->field_0x1c;
    light->near_distance = entry->near_distance;
    light->far_distance = entry->far_distance;
    light->inner_angle = entry->inner_angle;
    light->outer_angle = entry->outer_angle;
    light->field_0xf0 = 0;
    Copy(entry->field_0x78, light->field_0xfc);
    light->field_0x1ba = false;
    light->end_mode = entry->end_mode;
    light->length = entry->length;

    if (entry->near_keys) {
        light->near_curve = NewCurve<UnkLightCurve1>();
        light->near_curve->channel.SetKeys(*entry->near_keys);
    }
    if (entry->far_keys) {
        light->far_curve = NewCurve<UnkLightCurve1>();
        light->far_curve->channel.SetKeys(*entry->far_keys);
    }
    if (entry->position_keys) {
        light->position_curve = NewCurve<UnkLightCurve3>();
        SetDefaults(light->position_curve, light->position);
        if (entry->position_keys->x)
            light->position_curve->x.SetKeys(*entry->position_keys->x);
        if (entry->position_keys->y)
            light->position_curve->y.SetKeys(*entry->position_keys->y);
        if (entry->position_keys->z)
            light->position_curve->z.SetKeys(*entry->position_keys->z);
    }
    if (entry->color0_keys) {
        light->color0_curve = NewCurve<UnkLightCurve4>();
        SetDefaults(light->color0_curve, light->color0);
        if (entry->color0_keys->x)
            light->color0_curve->x.SetKeys(*entry->color0_keys->x);
        if (entry->color0_keys->y)
            light->color0_curve->y.SetKeys(*entry->color0_keys->y);
        if (entry->color0_keys->z)
            light->color0_curve->z.SetKeys(*entry->color0_keys->z);
        if (entry->color0_keys->w)
            light->color0_curve->w.SetKeys(*entry->color0_keys->w);
    }
    if (entry->color1_keys) {
        light->color1_curve = NewCurve<UnkLightCurve4>();
        SetDefaults(light->color1_curve, light->color1);
        if (entry->color1_keys->x)
            light->color1_curve->x.SetKeys(*entry->color1_keys->x);
        if (entry->color1_keys->y)
            light->color1_curve->y.SetKeys(*entry->color1_keys->y);
        if (entry->color1_keys->z)
            light->color1_curve->z.SetKeys(*entry->color1_keys->z);
        if (entry->color1_keys->w)
            light->color1_curve->w.SetKeys(*entry->color1_keys->w);
    }
    if (entry->color2_keys) {
        light->color2_curve = NewCurve<UnkLightCurve4>();
        SetDefaults(light->color2_curve, light->color2);
        if (entry->color2_keys->x)
            light->color2_curve->x.SetKeys(*entry->color2_keys->x);
        if (entry->color2_keys->y)
            light->color2_curve->y.SetKeys(*entry->color2_keys->y);
        if (entry->color2_keys->z)
            light->color2_curve->z.SetKeys(*entry->color2_keys->z);
        if (entry->color2_keys->w)
            light->color2_curve->w.SetKeys(*entry->color2_keys->w);
    }
    if (entry->color3_keys) {
        light->color3_curve = NewCurve<UnkLightCurve4>();
        SetDefaults(light->color3_curve, light->color3);
        if (entry->color3_keys->x)
            light->color3_curve->x.SetKeys(*entry->color3_keys->x);
        if (entry->color3_keys->y)
            light->color3_curve->y.SetKeys(*entry->color3_keys->y);
        if (entry->color3_keys->z)
            light->color3_curve->z.SetKeys(*entry->color3_keys->z);
        if (entry->color3_keys->w)
            light->color3_curve->w.SetKeys(*entry->color3_keys->w);
    }
    if (entry->direction_keys) {
        light->direction_curve = NewCurve<UnkLightCurve3>();
        SetDefaults(light->direction_curve, light->direction);
        if (entry->direction_keys->x)
            light->direction_curve->x.SetKeys(*entry->direction_keys->x);
        if (entry->direction_keys->y)
            light->direction_curve->y.SetKeys(*entry->direction_keys->y);
        if (entry->direction_keys->z)
            light->direction_curve->z.SetKeys(*entry->direction_keys->z);
    }

    if (light->far_distance < light->near_distance) {
        Swap(light->far_distance, light->near_distance);
        Swap(light->near_curve, light->far_curve);
    }
    if (light->inner_angle > light->outer_angle)
        Swap(light->inner_angle, light->outer_angle);
    fn_710019f4c4(light, 0.0f);
}
