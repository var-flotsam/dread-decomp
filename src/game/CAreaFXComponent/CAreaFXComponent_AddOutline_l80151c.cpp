// CAreaFXComponent's unit: outlines a rectangle on the owner's collision layer, as one closed shape, or as
// a segment there and back when the rectangle is flat; a debug outline count caps the shapes at 20.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/IsNear.h"
#include "game/CAreaFXComponent.h"
#include "game/CCollisionComponent.h"
#include "game/CFrozenAsPlatformComponent.h"
#include "game/UnkAreaFXNames.h"
#include "game/UnkBox2D.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

using base::global::CStrId;

struct UnkRect_l80151c;
struct UnkTileOutlines;
struct UnkVec3_71003e6530;

struct UnkEntry_l80151c {
    u8 pad_0x0[0x158];
    UnkShape_ee29a0* field_0x158;  // the shape the entry draws; kind 16 is an outline list
};

struct UnkLayer_l80151c;
struct UnkLayerVtbl_l80151c {
    void* pad_0x0[0x168 / 8];
    UnkEntry_l80151c* (*vf_0x168)(UnkLayer_l80151c* self, const CStrId* name, const CStrId* group,
                                  const CStrId* tag, const CStrId* kind, u32 mask, bool a, bool b, void* p0,
                                  s32 i0, void* p1, s32 i1, void* p2, s32 i2, bool c, bool d, bool e);
};

struct UnkLayer_l80151c {
    UnkLayerVtbl_l80151c* vtbl;
};

struct UnkOwner_l80151c {
    u8 pad_0x0[0x2a0];
    UnkLayer_l80151c* field_0x2a0;
};

struct UnkAreaFX_l80151c {
    u8 pad_0x0[0x30];
    UnkOwner_l80151c* field_0x30;
    u8 pad_0x38[0x3c4 - 0x38];
    s32 field_0x3c4;  // outlines added so far
    bool field_0x3c8;
    u8 pad_0x3c9[0x3d0 - 0x3c9];
    u8 field_0x3d0[8];
};

// A corner of the outline, on the z = 0 plane.
struct UnkCorner_l80151c {
    f32 x, y, z;
    UnkCorner_l80151c(const f32& x_, const f32& y_) : x(x_), y(y_), z(0.0f) {}
};

static inline void AddCorner_l80151c(UnkTileOutline* outline, const UnkCorner_l80151c& point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(const_cast<UnkCorner_l80151c*>(&point)));
}

// Adds an entry named after the given id and returns its outline list, if it has one.
static inline UnkShape_ee29a0* AddShape_l80151c(UnkLayer_l80151c* layer, const u64* name, u32 mask) {
    UnkGameManagerIdTable& table = GameManagerIdTable();
    UnkEntry_l80151c* entry =
        layer->vtbl->vf_0x168(layer, reinterpret_cast<const CStrId*>(name), &g_unk_7172721530, &g_empty_str_id,
                              &table.field_0x1f98, mask, false, true,
                              nullptr, -1, nullptr, -1, nullptr, -1, false, false, true);
    UnkShape_ee29a0* shape = entry->field_0x158;
    if (shape != nullptr && shape->Kind() != 16)
        shape = nullptr;
    return shape;
}

static inline void Submit_l80151c(UnkShape_ee29a0* shape, UnkTileOutline* outline) {
    fn_7100119f98(outline, true);
    fn_7100d62e04(reinterpret_cast<UnkTileOutlines*>(shape), outline);
}

void fn_710080151c(UnkAreaFX_l80151c* self, const UnkRect_l80151c* area, bool flag) {
    const UnkBox2D* rect = reinterpret_cast<const UnkBox2D*>(area);
    UnkLayer_l80151c* layer = self->field_0x30->field_0x2a0;
    const f32 x0 = rect->x0;
    const f32 y0 = rect->y0;
    const f32 x1 = rect->x1;
    const f32 y1 = rect->y1;
    u32 mask = flag ? 0x10000 : 0x2200;
    bool flatX = IsNear(x0, x1);
    bool flatY = IsNear(y0, y1);
    if (flatX && flatY)
        return;

    if (flatX || flatY) {
        s32 index = self->field_0x3c4;
        if (index < 20) {
            self->field_0x3c4 = index + 1;
            UnkShape_ee29a0* shape = AddShape_l80151c(layer, &g_unk_7172721508.names[index], mask);
            UnkTileOutline outline;
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x0, y0));
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x1, y1));
            Submit_l80151c(shape, &outline);
        }
        index = self->field_0x3c4;
        if (index < 20) {
            self->field_0x3c4 = index + 1;
            UnkShape_ee29a0* shape = AddShape_l80151c(layer, &g_unk_7172721508.names[index], mask);
            UnkTileOutline outline;
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x1, y1));
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x0, y0));
            Submit_l80151c(shape, &outline);
        }
    } else {
        s32 index = self->field_0x3c4;
        if (index < 20) {
            self->field_0x3c4 = index + 1;
            UnkShape_ee29a0* shape = AddShape_l80151c(layer, &g_unk_7172721508.names[index], mask);
            UnkTileOutline outline;
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x0, y0));
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x1, y0));
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x1, y1));
            AddCorner_l80151c(&outline, UnkCorner_l80151c(x0, y1));
            Submit_l80151c(shape, &outline);
        }
    }

    if (!self->field_0x3c8 && flag) {
        self->field_0x3c8 = true;
        fn_71008656d8(layer, 0x10000, 0x10, self->field_0x3d0);
    }
}
