// CAreaFXComponent unit (tools/tu_map.py unit 1263): places the component's models at a list of
// positions, each with the definition's rotation plus an offset and a random turn, and a random scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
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
    u8 storage[400 * sizeof(Vector3)];

    const Vector3* items() const { return reinterpret_cast<const Vector3*>(storage); }

    // The element at `i`, or the first one past the end of the list.
    const Vector3& At(u32 i) const { return i < count ? items()[i] : items()[0]; }
};

static inline Vector3 operator+(Vector3 a, Vector3 b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

constexpr f32 kFullTurn_l803044 = 6.2831855f;

static inline f32 RandomUnit() {
    return (f32)((f64)(rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    return lo + (hi - lo) * RandomUnit();
}

void fn_7100803044(UnkAreaFXSet_ovb0081* self, const UnkVector3List_l803044* positions,
                   const UnkVector3List_l803044* offsets, f32 size) {
    u32 limit = self->shared ? 400 : 50;
    UnkAreaFXPlacement_l803044* def = static_cast<UnkAreaFXPlacement_l803044*>(self->def);
    u32 count = positions->count < limit ? positions->count : limit;
    Vector3 angle = def->rotation;
    f32 base_scale = def->scale;
    f32 variation = def->scale_variation;
    f32 turn_x = def->turn_x;
    f32 turn_y = def->turn_y;
    f32 turn_z = def->turn_z;
    for (u32 i = 0; i < count; ++i) {
        angle = offsets->At(i) + def->rotation;
        angle.x += RandomRange(0.0f, turn_x * kFullTurn_l803044);
        angle.y += RandomRange(0.0f, turn_y * kFullTurn_l803044);
        angle.z += RandomRange(0.0f, turn_z * kFullTurn_l803044);
        f32 s = base_scale * size * RandomRange(1.0f - variation, variation + 1.0f);
        Vector3 scale(s, s, s);
        const Vector3& position = positions->items()[i];
        base::math::Matrix44 m = fn_71000791a8(position, angle, scale);
        if (self->shared) {
            fn_7100219e64(g_unk_7101d47300, self->entries[i], &m);
            fn_7100219e58(g_unk_7101d47300, self->entries[i], true);
        } else {
            fn_7100143578(reinterpret_cast<UnkModel_ovb0032*>(self->Model(i)), &position);
            fn_71001435b4(reinterpret_cast<UnkModel_ovb0032*>(self->Model(i)), &angle);
            fn_71001435f0(self->Model(i), &scale);
            fn_710014364c(self->Model(i), 1);
            fn_71001436a0(self->Model(i), 1);
        }
    }
}
