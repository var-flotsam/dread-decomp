// Unit 259: uploads the two texture-coordinate transforms (scale, rotation, offset) of a draw item's
// material when they differ from the ones last uploaded, or resets and uploads the identity ones.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkTU180.h"
#include "types.h"

using base::math::CVector2D;

struct UnkGraphicsSystem;
struct UnkDrawItem_l1d010c;
struct UnkMaterialEntry_0x60;
struct UnkMaterialEntryOwner;

UnkMaterialEntry_0x60* fn_71001a87f8(UnkMaterialEntryOwner* self, u32 id);

struct UnkUvMatrix_l1d2fc0 {
    f32 m[8];
};

void fn_710015c020(UnkUvMatrix_l1d2fc0* out, f32 rotation, const CVector2D* offset, const CVector2D* scale);

struct UnkUvLayer_l1d2fc0 {
    u8 pad_0x0[0x60];
    CVector2D scale;   // 0x60
    f32 rotation;      // 0x68
    CVector2D offset;  // 0x6c
    u8 pad_0x74[0x14];
};
static_assert(sizeof(UnkUvLayer_l1d2fc0) == 0x88, "layout");

struct UnkUvMaterial_l1d2fc0 {
    u8 pad_0x0[0x38];
    UnkUvLayer_l1d2fc0* layers;  // 0x38
    u32 layerCount;              // 0x40
};

struct UnkUvState_l1d2fc0 {
    CVector2D offsets[2];  // 0x0
    CVector2D scales[2];   // 0x10
    f32 rotations[2];      // 0x20
};

struct UnkUvSystem_l1d2fc0 {
    u8 pad_0x0[0x317ae08];
    u64 locations[2];  // 0x317ae08
    u8 pad_0x317ae18[0x150];
    UnkUniformTables* tables;  // 0x317af68
    u8 pad_0x317af70[0x8764];
    UnkUvState_l1d2fc0 uv;  // 0x31836d4
};
static_assert(__builtin_offsetof(UnkUvSystem_l1d2fc0, tables) == 0x317af68, "layout");
static_assert(__builtin_offsetof(UnkUvSystem_l1d2fc0, uv) == 0x31836d4, "layout");

// True when `value` lies outside `current` plus or minus the tolerance.
inline bool UvOutside_l1d2fc0(f32 current, f32 value, f32 eps) {
    return current - eps > value || current + eps < value;
}

inline void UvUpload_l1d2fc0(UnkUvSystem_l1d2fc0* self, u32 index, f32 rotation, const CVector2D* offset,
                             const CVector2D* scale) {
    UnkUvMatrix_l1d2fc0 matrix;
    fn_710015c020(&matrix, rotation, offset, scale);
    fn_710015e2d0(self->tables, 0, self->locations[index], 4, 2, &matrix);
}

inline UnkUvMaterial_l1d2fc0* UvFindMaterial_l1d2fc0(UnkDrawItem_l1d010c* item) {
    return reinterpret_cast<UnkUvMaterial_l1d2fc0*>(
        fn_71001a87f8(reinterpret_cast<UnkMaterialEntryOwner*>(item), 1));
}

// True when the layer's transform differs from the one last uploaded for this index.
inline bool UvChanged_l1d2fc0(const UnkUvState_l1d2fc0& uv, u32 index, const UnkUvLayer_l1d2fc0* layer) {
    f32 eps = g_unk_7101647774;
    return !(!UvOutside_l1d2fc0(uv.scales[index].x, layer->scale.x, eps) &&
             !UvOutside_l1d2fc0(uv.scales[index].y, layer->scale.y, eps) &&
             uv.rotations[index] + 0.001f >= layer->rotation && uv.rotations[index] - 0.001f <= layer->rotation &&
             !UvOutside_l1d2fc0(uv.offsets[index].x, layer->offset.x, eps) &&
             !UvOutside_l1d2fc0(uv.offsets[index].y, layer->offset.y, eps));
}

inline void UvStore_l1d2fc0(UnkUvState_l1d2fc0& uv, u32 index, const UnkUvLayer_l1d2fc0* layer) {
    uv.scales[index].x = layer->scale.x;
    uv.scales[index].y = layer->scale.y;
    uv.rotations[index] = layer->rotation;
    uv.offsets[index].x = layer->offset.x;
    uv.offsets[index].y = layer->offset.y;
}

void fn_71001d2fc0(UnkGraphicsSystem* system, UnkDrawItem_l1d010c* item) {
    UnkUvSystem_l1d2fc0* self = reinterpret_cast<UnkUvSystem_l1d2fc0*>(system);
    if (item == nullptr) {
        UnkUvState_l1d2fc0& uv = self->uv;
        uv.scales[0].x = 1.0f;
        uv.scales[0].y = 1.0f;
        uv.rotations[0] = 0.0f;
        uv.rotations[1] = 0.0f;
        uv.scales[1].x = 1.0f;
        uv.scales[1].y = 1.0f;
        uv.offsets[0].x = 0.0f;
        uv.offsets[0].y = 0.0f;
        uv.offsets[1].x = 0.0f;
        uv.offsets[1].y = 0.0f;
        for (u32 i = 0; i < 2; ++i) {
            if (self->locations[i] != 0)
                UvUpload_l1d2fc0(self, i, uv.rotations[i], &uv.offsets[i], &uv.scales[i]);
        }
        return;
    }
    UnkUvState_l1d2fc0& uv = self->uv;
    UnkUvMatrix_l1d2fc0 matrix;
    if (self->locations[0] != 0) {
        UnkUvMaterial_l1d2fc0* material = UvFindMaterial_l1d2fc0(item);
        if (material != nullptr && material->layerCount != 0) {
            const UnkUvLayer_l1d2fc0* layer = &material->layers[0];
            if (UvChanged_l1d2fc0(uv, 0, layer)) {
                fn_710015c020(&matrix, layer->rotation, &layer->offset, &layer->scale);
                fn_710015e2d0(self->tables, 0, self->locations[0], 4, 2, &matrix);
                UvStore_l1d2fc0(uv, 0, layer);
            }
        }
    }
    if (self->locations[1] != 0) {
        UnkUvMaterial_l1d2fc0* material = UvFindMaterial_l1d2fc0(item);
        if (material != nullptr && material->layerCount >= 2) {
            const UnkUvLayer_l1d2fc0* layer = &material->layers[1];
            if (UvChanged_l1d2fc0(uv, 1, layer)) {
                fn_710015c020(&matrix, layer->rotation, &layer->offset, &layer->scale);
                fn_710015e2d0(self->tables, 0, self->locations[1], 4, 2, &matrix);
                UvStore_l1d2fc0(uv, 1, layer);
            }
        }
    }
}
