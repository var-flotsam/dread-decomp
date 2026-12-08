// CAreaFXComponent unit (tools/tu_map.py unit 1263): places the component's models at a list of
// positions, each with the definition's rotation plus an offset and a random turn, and a random scale.
// Names and layouts are placeholders.
#include <stdlib.h>
#include "base/math/Matrix44.h"
#include "base/global/CFilePathStrId.h"
#include "base/reflection/CClass.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU127.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkModel;
struct UnkModel_ovb0032;

char* fn_71001435b4(char* p0, char* p1);

struct UnkAreaFXSet_ovb0081 {
    u8 pad_0x0[0x10];
    ReflectedObject* def;  // 0x10
    u8 pad_0x18[0x2d];
    bool shared;  // 0x45
    u8 pad_0x46[0x2];
    u64 entries[400];  // 0x48
    CFilePathStrId path;  // 0xcc8
    UnkModel* field_0xcd0;
    u32 model_count;        // 0xcd8
    u8 models_raw[50 * 8];  // 0xcdc, 50 UnkModel*
    u8 pad_0xe6c[0x4];
    UnkModel* model;  // 0xe70

    // A model slot; an index past the end first extends the list with empty slots.
    UnkModel*& Model(u32 i) {
        UnkModel** models = reinterpret_cast<UnkModel**>(models_raw);
        u32 n = i + 1;
        if (i >= model_count) {
            __builtin_memset(&models[model_count], 0, (u64)(n - model_count) * sizeof(UnkModel*));
            model_count = n;
        }
        return models[i];
    }
};
static_assert(__builtin_offsetof(UnkAreaFXSet_ovb0081, model) == 0xe70, "UnkAreaFXSet_ovb0081 layout");

struct UnkAreaFXPlacement_l803044 : ReflectedObject {
    u8 pad_0x8[0x58];
    f32 scale;            // 0x60
    f32 scale_variation;  // 0x64
    Vector3 rotation;     // 0x68
    f32 turn_x;           // 0x74
    f32 turn_y;           // 0x78
    f32 turn_z;           // 0x7c
};
static_assert(__builtin_offsetof(UnkAreaFXPlacement_l803044, turn_z) == 0x7c, "UnkAreaFXPlacement_l803044 layout");

struct UnkVector3List_l803044 {
    u32 count;
    Vector3 items[1];

    const Vector3& At(u64 i) const { return *(i < count ? &items[i] : items); }
};

static inline f32 RandomUnit() {
    return (f32)((f64)(rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    return lo + (hi - lo) * RandomUnit();
}

void fn_7100803044(UnkAreaFXSet_ovb0081* self, const UnkVector3List_l803044* positions,
                   const UnkVector3List_l803044* offsets, f32 size) {
    const u32 cap = self->shared ? 400 : 50;
    UnkAreaFXPlacement_l803044* def = static_cast<UnkAreaFXPlacement_l803044*>(self->def);
    u32 count = positions->count < cap ? positions->count : cap;
    Vector3 angle = def->rotation;
    if (count == 0)
        return;
    const f32 base_scale = def->scale * size;
    const f32 turn_x = def->turn_x * 6.2831855f;
    const f32 turn_y = def->turn_y * 6.2831855f;
    const f32 turn_z = def->turn_z * 6.2831855f;
    const f32 min_scale = 1.0f - def->scale_variation;
    const f32 max_scale = def->scale_variation + 1.0f;
    for (u32 i = 0; i < count; ++i) {
        const Vector3& offset = offsets->At(i);
        angle.x = offset.x + def->rotation.x;
        angle.y = offset.y + def->rotation.y;
        angle.z = offset.z + def->rotation.z;
        angle.x += RandomRange(0.0f, turn_x);
        angle.y += RandomRange(0.0f, turn_y);
        angle.z += RandomRange(0.0f, turn_z);
        f32 s = base_scale * RandomRange(min_scale, max_scale);
        Vector3 scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        const Vector3& position = positions->items[i];
        base::math::Matrix44 m = fn_71000791a8(position, angle, scale);
        if (self->shared) {
            fn_7100219e64(g_unk_7101d47300, self->entries[i], &m);
            fn_7100219e58(g_unk_7101d47300, self->entries[i], true);
        } else {
            fn_7100143578(reinterpret_cast<UnkModel_ovb0032*>(self->Model(i)), &position);
            fn_71001435b4(reinterpret_cast<char*>(self->Model(i)), reinterpret_cast<char*>(&angle));
            fn_71001435f0(self->Model(i), &scale);
            fn_710014364c(self->Model(i), 1);
            fn_71001436a0(self->Model(i), 1);
        }
    }
}
