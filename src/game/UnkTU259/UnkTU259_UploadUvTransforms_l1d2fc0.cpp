// Unit 259: uploads the two texture-coordinate transforms (scale, rotation, offset) of a draw item's
// material when they differ from the ones last uploaded; without an item, resets both to the identity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkTU180.h"
#include "types.h"

struct UnkDrawItem_l1d010c;
struct UnkMaterialEntry_0x60;
struct UnkMaterialEntryOwner;
struct UnkTransform2D_710015c020;
struct UnkPair32_710015c020;
struct UnkScale2_710015c020;

UnkMaterialEntry_0x60* fn_71001a87f8(UnkMaterialEntryOwner* self, u32 id);
void fn_710015c020(UnkTransform2D_710015c020* out, f32 angle, const UnkPair32_710015c020* translation,
                   const UnkScale2_710015c020* scale);

struct UnkUvLayer_l1d2fc0 {
    u8 pad_0x0[0x60];
    f32 scale[2];   // 0x60
    f32 rotation;   // 0x68
    f32 offset[2];  // 0x6c
    u8 pad_0x74[0x14];
};
static_assert(sizeof(UnkUvLayer_l1d2fc0) == 0x88, "layout");

struct UnkUvMaterial_l1d2fc0 {
    u8 pad_0x0[0x38];
    UnkUvLayer_l1d2fc0* layers;  // 0x38
    u32 layerCount;              // 0x40
};

inline bool PairDiffers_l1d2fc0(const f32* a, const f32* b) {
    return a[0] - g_unk_7101647774 > b[0] || a[0] + g_unk_7101647774 < b[0] || a[1] - g_unk_7101647774 > b[1] ||
           a[1] + g_unk_7101647774 < b[1];
}

inline void SetPair_l1d2fc0(f32* pair, f32 x, f32 y) {
    pair[0] = x;
    pair[1] = y;
}

inline void CopyPair_l1d2fc0(f32* to, const f32* from) {
    to[0] = from[0];
    to[1] = from[1];
}

struct UnkUvMatrix_l1d2fc0 {
    f32 m[8];

    UnkUvMatrix_l1d2fc0(f32 rotation, const f32* offset, const f32* scale) {
        fn_710015c020(reinterpret_cast<UnkTransform2D_710015c020*>(this), rotation,
                      reinterpret_cast<const UnkPair32_710015c020*>(offset),
                      reinterpret_cast<const UnkScale2_710015c020*>(scale));
    }
};

struct UnkUvSystem_l1d2fc0 {
    u8 pad_0x0[0x317ae08];
    u64 locations[2];  // 0x317ae08
    u8 pad_0x317ae18[0x150];
    UnkUniformTables* tables;  // 0x317af68
    u8 pad_0x317af70[0x8764];
    f32 offsets[2][2];  // 0x31836d4
    f32 scales[2][2];   // 0x31836e4
    f32 rotations[2];   // 0x31836f4

    bool Differs(u32 index, const f32* scale, const f32& rotation, const f32* offset) const {
        return PairDiffers_l1d2fc0(scales[index], scale) || !(rotations[index] + 0.001f >= rotation) ||
               !(rotations[index] - 0.001f <= rotation) || PairDiffers_l1d2fc0(offsets[index], offset);
    }
    void Store(u32 index, const f32* scale, const f32& rotation, const f32* offset) {
        CopyPair_l1d2fc0(scales[index], scale);
        rotations[index] = rotation;
        CopyPair_l1d2fc0(offsets[index], offset);
    }
    void Reset() {
        SetPair_l1d2fc0(scales[0], 1.0f, 1.0f);
        rotations[0] = 0.0f;
        SetPair_l1d2fc0(scales[1], 1.0f, 1.0f);
        rotations[1] = 0.0f;
        SetPair_l1d2fc0(offsets[0], 0.0f, 0.0f);
        SetPair_l1d2fc0(offsets[1], 0.0f, 0.0f);
    }
    void Upload(u32 index, f32 rotation, const f32* offset, const f32* scale) {
        UnkUvMatrix_l1d2fc0 matrix(rotation, offset, scale);
        fn_710015e2d0(tables, 0, locations[index], 4, 2, &matrix);
    }
};
static_assert(__builtin_offsetof(UnkUvSystem_l1d2fc0, tables) == 0x317af68, "layout");
static_assert(__builtin_offsetof(UnkUvSystem_l1d2fc0, offsets) == 0x31836d4, "layout");

inline UnkUvMaterial_l1d2fc0* FindUvMaterial_l1d2fc0(UnkDrawItem_l1d010c* item) {
    return reinterpret_cast<UnkUvMaterial_l1d2fc0*>(
        fn_71001a87f8(reinterpret_cast<UnkMaterialEntryOwner*>(item), 1));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001d2fc0(UnkUvSystem_l1d2fc0* self, UnkDrawItem_l1d010c* item) {
    if (item != nullptr) {
        if (self->locations[0] != 0) {
            UnkUvMaterial_l1d2fc0* material = FindUvMaterial_l1d2fc0(item);
            if (material != nullptr && material->layerCount > 0) {
                const UnkUvLayer_l1d2fc0* layer = &material->layers[0];
                const f32* scale = layer->scale;
                const f32* offset = layer->offset;
                if (self->Differs(0, scale, layer->rotation, offset)) {
                    self->Upload(0, layer->rotation, offset, scale);
                    self->Store(0, scale, layer->rotation, offset);
                }
            }
        }
        if (self->locations[1] != 0) {
            UnkUvMaterial_l1d2fc0* material = FindUvMaterial_l1d2fc0(item);
            if (material != nullptr && material->layerCount > 1) {
                const UnkUvLayer_l1d2fc0* layer = &material->layers[1];
                const f32* scale = layer->scale;
                const f32* offset = layer->offset;
                if (self->Differs(1, scale, layer->rotation, offset)) {
                    self->Upload(1, layer->rotation, offset, scale);
                    self->Store(1, scale, layer->rotation, offset);
                }
            }
        }
    } else {
        self->Reset();
        if (self->locations[0] != 0)
            self->Upload(0, self->rotations[0], self->offsets[0], self->scales[0]);
        if (self->locations[1] != 0)
            self->Upload(1, self->rotations[1], self->offsets[1], self->scales[1]);
    }
}
