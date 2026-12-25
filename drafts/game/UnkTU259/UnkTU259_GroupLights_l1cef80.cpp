// Unit 259 (the graphics system's unit): sorts the frame's lights into sixteen groups by kind and
// shadowing, filling each one's shader data (range, cone, linear colour tinted by the EMMY zone
// colour, ends, shadow parameters), then binds the first shadow map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkTU182.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

using base::math::Vector3;

struct UnkLight_l1cef80 {
    u8 pad_0x0[0x20];
    u32 kind;              // 0x20
    Vector3 position;      // 0x24
    Vector3 direction;     // 0x30
    Vector3 color;         // 0x3c
    u8 pad_0x48[0x7c - 0x48];
    f32 range_near;        // 0x7c
    f32 range_far;         // 0x80
    f32 angle_inner;       // 0x84
    f32 angle_outer;       // 0x88
    u8 pad_0x8c[0xe8 - 0x8c];
    f32 intensity;         // 0xe8
    f32 intensity_scale;   // 0xec
    f32 field_0xf0;
    f32 field_0xf4;
    u8 field_0xf8;
    u8 pad_0xf9[3];
    f32 field_0xfc[4];
    f32 field_0x10c;
    f32 field_0x110;
    f32 field_0x114;
    f32 field_0x118;
    u8 pad_0x11c[4];
    u32 field_0x120;
    u32 field_0x124;
    u8 pad_0x128[0x130 - 0x128];
    void* field_0x130;
    u8 pad_0x138[0x1ba - 0x138];
    u8 field_0x1ba;
    u8 field_0x1bb;
    u8 field_0x1bc;
    u8 field_0x1bd;
    u8 field_0x1be;
};
static_assert(__builtin_offsetof(UnkLight_l1cef80, field_0x1be) == 0x1be, "");

struct UnkLightEntry_l1cef80 {
    u8 pad_0x0[0x78];
    UnkLight_l1cef80* light;  // 0x78
};

struct UnkLightList_l1cef80 {
    UnkLightEntry_l1cef80** data;
    u32 count;

    UnkLightEntry_l1cef80* operator[](u32 i) const {
        if (!(i < count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return data[i];
    }
};

// One light's shader data: eight rows of four floats.
struct UnkLightData_l1cef80 {
    f32 kind;                // 0x0
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 range_near;          // 0x10
    f32 range_far;           // 0x14
    f32 cone_inner;          // 0x18: half-angles, in radians
    f32 cone_outer;          // 0x1c
    Vector3 color;           // 0x20
    f32 field_0x2c;
    Vector3 start;           // 0x30
    f32 start_w;             // 0x3c
    Vector3 end;             // 0x40
    f32 end_w;               // 0x4c
    f32 shadow_bias;         // 0x50
    f32 shadow_texel_x;      // 0x54
    f32 shadow_texel_y;      // 0x58
    f32 shadow_strength;     // 0x5c
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70[4];
};
static_assert(sizeof(UnkLightData_l1cef80) == 0x80, "layout");

struct UnkTintEntry_l1cef80 {
    u64 key;
    base::math::CVector4D value;
};

struct UnkShadowMap_l1cef80 {
    u8 pad_0x0[0xa8];
    void* texture;  // 0xa8
};

struct UnkGfx_l1cef80 {
    u8 pad_0x0[0x8];
    UnkTintEntry_l1cef80* tints;  // 0x8
    u64* tint_keys;               // 0x10
    u32 tint_count;               // 0x18
    u8 pad_0x1c[0xd8 - 0x1c];
    UnkShadowMap_l1cef80* maps[4];  // 0xd8
    u32 map_count;                  // 0xf8
    u8 pad_0xfc[0x3183654 - 0xfc];
    f32 field_0x3183654;

    UnkTintEntry_l1cef80* FindTint(u64 key) {
        for (u32 i = 0; i < tint_count; i++) {
            if (tint_keys[i] == key)
                return &tints[i];
        }
        return &tints[tint_count];
    }
};
static_assert(__builtin_offsetof(UnkGfx_l1cef80, field_0x3183654) == 0x3183654, "");

extern u32 g_unk_716e5548d0[16];
__attribute__((visibility("hidden"))) extern UnkLightEntry_l1cef80* g_unk_716e586940[16][100];
__attribute__((visibility("hidden"))) extern UnkLightData_l1cef80 g_unk_716e55493c[16][100];

static inline f32 ToRadians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

void fn_71001cef80(UnkGfx_l1cef80* self, const UnkLightList_l1cef80* lights) {
    __builtin_memset(g_unk_716e5548d0, 0, sizeof(g_unk_716e5548d0));
    u32 n = lights->count;
    for (u32 i = 0; i < n; i++) {
        UnkLightEntry_l1cef80* entry = (*lights)[i];
        UnkLight_l1cef80* light = entry->light;
        bool shadowed = light->field_0x1ba ? light->field_0x130 != nullptr : false;
        u32 group;
        switch (light->kind) {
        case 1:
            group = shadowed ? 0 : 9;
            break;
        case 2:
            if (light->field_0xf8) {
                if (light->field_0x1bb)
                    group = shadowed ? 2 : 11;
                else
                    group = shadowed ? 4 : 13;
            } else {
                if (light->field_0x1bb)
                    group = shadowed ? 1 : 10;
                else
                    group = shadowed ? 3 : 12;
            }
            break;
        case 3:
            if (!light->field_0x1bb)
                group = shadowed ? 7 : 15;
            else if (light->field_0x1bc)
                group = 8;
            else
                group = shadowed ? 5 : 14;
            break;
        case 5:
            group = 6;
            break;
        default:
            continue;
        }

        u32 slot = g_unk_716e5548d0[group]++;
        g_unk_716e586940[group][slot] = entry;
        f32 intensity = light->intensity * light->intensity_scale;
        intensity = !(intensity < 0.0f) ? intensity : 0.0f;
        u32 kind = light->kind;
        UnkLightData_l1cef80& data = g_unk_716e55493c[group][slot];
        data.kind = kind;
        data.field_0x4 = 0.0f;
        data.field_0x8 = light->field_0xf4 * 0.005f;
        data.field_0xc = light->field_0xf0 * 20.0f;
        data.range_near = light->range_near < light->range_far ? light->range_near : light->range_far;
        data.range_far =
            light->range_near < light->range_far ? light->range_far : light->range_near + 0.001f;
        data.cone_inner =
            ToRadians((light->angle_inner < light->angle_outer ? light->angle_inner : light->angle_outer) * 0.5f);
        data.cone_outer = ToRadians(
            (light->angle_inner < light->angle_outer ? light->angle_outer : light->angle_inner + 0.001f) * 0.5f);
        data.field_0x70[0] = light->field_0xfc[0];
        data.field_0x70[1] = light->field_0xfc[1];
        data.field_0x70[2] = light->field_0xfc[2];
        data.field_0x70[3] = light->field_0xfc[3];

        // The colour in linear space, scaled by the intensity.
        const f32 color_r = light->color.x;
        const f32 color_g = light->color.y;
        const f32 color_b = light->color.z;
        f32 r = powf(color_r, 2.2f);
        f32 g = powf(color_g, 2.2f);
        f32 b = powf(color_b, 2.2f);
        base::math::UnkVector4D tint;
        UnkTintEntry_l1cef80* found = self->FindTint(StringCrc64("EMMY_ZONE_LGT", 13));
        r = intensity * r;
        g = intensity * g;
        b = intensity * b;
        if (found) {
            // Blends towards the zone colour at the colour's brightness, by the zone colour's alpha.
            fn_710007b518(&tint, &found->value);
            const f32 luminance = (r + g + b) * 0.333f;
            r = tint.w * (luminance * tint.x) + (1.0f - tint.w) * r;
            g = tint.w * (luminance * tint.y) + (1.0f - tint.w) * g;
            b = tint.w * (luminance * tint.z) + (1.0f - tint.w) * b;
        }
        data.color.x = r;
        data.color.y = g;
        data.color.z = b;
        data.field_0x2c = light->field_0x1bb ? 1.0f : 0.0f;
        if (kind == 5) {
            data.start.x = light->position.x - light->direction.x;
            data.start.y = light->position.y - light->direction.y;
            data.start.z = light->position.z - light->direction.z;
            data.start_w = 1.0f;
            data.end.x = light->position.x + light->direction.x;
            data.end.y = light->position.y + light->direction.y;
            data.end.z = light->position.z + light->direction.z;
        } else {
            data.start = light->position;
            data.start_w = 1.0f;
            data.end = light->direction;
        }
        data.end_w = 1.0f;
        f32 shadow_strength;
        if (shadowed) {
            data.shadow_bias = light->field_0x114;
            data.shadow_texel_x = 1.0f / light->field_0x120;
            data.shadow_texel_y = 1.0f / light->field_0x124;
            shadow_strength = light->field_0x118;
        } else {
            data.shadow_bias = 0.0f;
            data.shadow_texel_x = 0.0f;
            data.shadow_texel_y = 0.0f;
            shadow_strength = 0.0f;
        }
        data.shadow_strength = shadow_strength;
        f32 v = light->field_0x110;
        if (!light->field_0x1be)
            v *= self->field_0x3183654;
        data.field_0x60 = v;
        data.field_0x64 = light->field_0x1bc ? 1.0f : 0.0f;
        data.field_0x68 = light->field_0x1bd ? 1.0f : 0.0f;
        data.field_0x6c = light->field_0x10c;
    }

    if (self->map_count) {
        fn_71001606f0(0xc, true, 1);
        SetGraphicsSlotPointer(0xc, self->maps[0]->texture, 1);
        fn_7100160810(0xc, 0, 1);
        fn_7100160890(0xc, 0, 1);
        fn_7100160910(0xc, 0, 1);
        fn_7100160990(0xc, 2, 1);
        fn_7100160ab0(0xc, 2, 1);
        fn_7100160d50(0xc, 2, 1);
    } else {
        fn_71001606f0(0xc, false, 1);
    }
}
