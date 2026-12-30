// build-flags: debug-info
// Unit 259 (the graphics system's unit): sorts the frame's lights into sixteen groups by kind and
// shadowing, filling each one's shader data (range, cone, linear colour tinted by the EMMY zone
// colour, ends, shadow parameters), then binds the first shadow map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkLightGroups_l1cef80.h"
#include "game/UnkTU182.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

using base::math::Vector3;

struct UnkLightList_l1cef80 {
    UnkLightEntry_l1d54e0** data;
    u32 count;

    UnkLightEntry_l1d54e0* operator[](u32 i) const {
        if (!(i < count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return data[i];
    }
};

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

void fn_71001cef80(UnkGfx_l1cef80* self, const UnkLightList_l1cef80* lights) {
    __builtin_memset(g_unk_716e5548d0, 0, sizeof(g_unk_716e5548d0));
    u32 n = lights->count;
    for (u32 i = 0; i < n; i++) {
        UnkLightEntry_l1d54e0* entry = (*lights)[i];
        UnkLight_l1d54e0* light = entry->light;
        bool shadowed = light->field_0x1ba ? light->shadow_map != nullptr : false;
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

        const Vector3 source = light->color;
        Vector3 color;
        color.x = powf(source.x, 2.2f);
        color.y = powf(source.y, 2.2f);
        color.z = powf(source.z, 2.2f);
        base::math::UnkVector4D tint;
        color.x *= intensity;
        color.y *= intensity;
        color.z *= intensity;
        UnkTintEntry_l1cef80* found = self->FindTint(StringCrc64("EMMY_ZONE_LGT", 13));
        if (found) {
            // Blends towards the zone colour at the colour's brightness, by the zone colour's alpha.
            fn_710007b518(&tint, &found->value);
            const f32 luminance = (color.x + color.y + color.z) * 0.333f;
            color.x = tint.w * (luminance * tint.x) + (1.0f - tint.w) * color.x;
            color.y = tint.w * (luminance * tint.y) + (1.0f - tint.w) * color.y;
            color.z = tint.w * (luminance * tint.z) + (1.0f - tint.w) * color.z;
        }
        data.color = color;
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
            const Vector3& position = light->position;
            const Vector3& direction = light->direction;
            data.start.x = position.x;
            data.start.y = position.y;
            data.start.z = position.z;
            data.start_w = 1.0f;
            data.end.x = direction.x;
            data.end.y = direction.y;
            data.end.z = direction.z;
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
