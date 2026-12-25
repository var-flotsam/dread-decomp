// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): shows the emitters' points at a size. Hands each
// used emitter's ends along x to its model's material, then places its shown points, each flatter the closer it
// is to an end, and hides the others.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/FixedVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkModel.h"
#include "game/UnkPlanktonEmitter_l808234.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/UnkPlanktonPoint_l808234.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Matrix44;
using base::math::UnkVector4D;
using base::math::Vector3;

// A model's materials, as reached from its data (+0x138).
struct UnkMaterialList_l80b460 {
    u8 pad_0x0[0x48];
    void** materials;
};

struct UnkMaterialOwner_l80b460 {
    u8 pad_0x0[0x78];
    UnkMaterialList_l80b460* list;
};

extern const u64 g_unk_7172722258 __attribute__((visibility("hidden")));  // the id of the parameter for the ends

// Sets a material's parameter by its id.
bool fn_71001a8ae4(void* target, const u64* name, const f32* value);

static inline void* FirstMaterial(UnkModel* model) {
    return reinterpret_cast<UnkMaterialOwner_l80b460*>(model->field_0x138)->list->materials[0];
}

// A point as this function reads it: UnkPlanktonPoint_l808234 with its field_0x8 as the place it stands at.
struct UnkPlacedPoint_l80b460 {
    u64 handle = 0;
    CVector2D place = {0.0f, 0.0f};
    bool active = false;

    UnkPlacedPoint_l80b460() {}
};
static_assert(sizeof(UnkPlacedPoint_l80b460) == sizeof(UnkPlanktonPoint_l808234), "the same point");

static inline base::FixedVector<UnkPlacedPoint_l80b460, 17>& Points(UnkPlanktonEmitter_l808234& emitter) {
    return reinterpret_cast<base::FixedVector<UnkPlacedPoint_l80b460, 17>&>(emitter.points);
}

// The share of a tile a distance covers, from 0 to 1.
static inline f32 TileShare(f32 distance) {
    return std::min(std::max(distance, 0.0f) / 100.0f, 1.0f);
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return to * t + from * (1.0f - t);
}

void fn_710080b460(UnkPlanktonFX_l808234* self, f32 size) {
    for (u32 i = 0; i < 10; ++i) {
        if (!self->emitters.At(i).field_0x1c8)
            continue;
        {
            UnkModel* model = self->emitters.At(i).model;
            UnkVector4D ends(self->emitters.At(i).segment.start.x, self->emitters.At(i).segment.end.x, 0.0f, 0.0f);
            void* material = FirstMaterial(model);
            if (material)
                fn_71001a8ae4(material, &g_unk_7172722258, &ends.x);
        }
        Vector3 angles = self->host->angles;
        for (u32 j = 0; j < 17; ++j) {
            if (Points(self->emitters.At(i)).At(j).active) {
                f32 left = TileShare(Points(self->emitters.At(i)).At(j).place.x - self->emitters.At(i).segment.start.x);
                f32 right = TileShare(self->emitters.At(i).segment.end.x - Points(self->emitters.At(i)).At(j).place.x);
                Vector3 scale(size, size, size);
                scale.y = Lerp(0.5f, 1.0f, left * right) * size;
                Matrix44 m = fn_71000791a8(Vector3(Points(self->emitters.At(i)).At(j).place.x,
                                                   Points(self->emitters.At(i)).At(j).place.y, 0.0f),
                                           angles, scale);
                fn_7100219e64(g_unk_7101d47300, Points(self->emitters.At(i)).At(j).handle, &m);
                fn_7100219e58(g_unk_7101d47300, Points(self->emitters.At(i)).At(j).handle, true);
            } else {
                fn_7100219e58(g_unk_7101d47300, Points(self->emitters.At(i)).At(j).handle, false);
            }
        }
    }
}
