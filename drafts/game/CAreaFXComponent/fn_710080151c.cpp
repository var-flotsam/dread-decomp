// CAreaFXComponent's unit: outlines a rectangle on the owner's collision layer, as one closed shape, or as
// a segment there and back when the rectangle is flat; a debug outline count caps the shapes at 20.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "types.h"

using base::global::CStrId;

struct UnkTileOutlines;
struct UnkVec3_71003e6530;
void fn_7100d62e04(UnkTileOutlines* self, UnkTileOutline* outline);

extern CStrId g_unk_7172721530 __attribute__((visibility("hidden")));
// The outline names: twenty string ids after 0x30 bytes of other statics.
struct UnkOutlineIds_l80151c {
    u8 pad_0x0[0x30];
    CStrId ids[20];
};
extern UnkOutlineIds_l80151c g_unk_7172721508 __attribute__((visibility("hidden")));

// The shape a layer entry draws; kind 16 is an outline list.
struct UnkShape_l80151c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
};

struct UnkEntry_l80151c {
    u8 pad_0x0[0x158];
    UnkShape_l80151c* field_0x158;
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

struct UnkRect_l80151c {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
};

inline UnkGameManagerIdTable& IdTable_l80151c() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return s_table;
}

static inline bool Near(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline void AddCorner(UnkTileOutline* outline, const f32& x, const f32& y) {
    UnkTilePoint point = {x, y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// Adds an entry named after the given id and returns its outline list, if it has one.
static inline UnkShape_l80151c* AddShape(UnkLayer_l80151c* layer, const CStrId* name, u32 mask) {
    UnkGameManagerIdTable& table = IdTable_l80151c();
    UnkEntry_l80151c* entry =
        layer->vtbl->vf_0x168(layer, name, &g_unk_7172721530, &g_empty_str_id,
                              &(&table.field_0x1f00)[(0x1f98 - 0x1f00) / sizeof(CStrId)], mask, false, true,
                              nullptr, -1, nullptr, -1, nullptr, -1, false, false, true);
    UnkShape_l80151c* shape = entry->field_0x158;
    if (shape != nullptr && shape->vf_0x18() != 16)
        shape = nullptr;
    return shape;
}

static inline void Submit(UnkShape_l80151c* shape, UnkTileOutline* outline) {
    fn_7100119f98(outline, true);
    fn_7100d62e04(reinterpret_cast<UnkTileOutlines*>(shape), outline);
}

void fn_710080151c(UnkAreaFX_l80151c* self, const UnkRect_l80151c* rect, bool flag) {
    const UnkRect_l80151c r = *rect;
    const f32& x0 = r.x0;
    const f32& y0 = r.y0;
    const f32& x1 = r.x1;
    const f32& y1 = r.y1;
    UnkLayer_l80151c* layer = self->field_0x30->field_0x2a0;
    u32 mask = flag ? 0x10000 : 0x2200;
    bool flatX = Near(x0, x1);
    bool flatY = Near(y0, y1);
    if (flatX && flatY)
        return;

    s32 index = self->field_0x3c4;
    if (flatX || flatY) {
        if (index < 20) {
            self->field_0x3c4 = index + 1;
            UnkShape_l80151c* shape = AddShape(layer, &g_unk_7172721508.ids[index], mask);
            UnkTileOutline outline;
            AddCorner(&outline, x0, y0);
            AddCorner(&outline, x1, y1);
            Submit(shape, &outline);
        }
        index = self->field_0x3c4;
        if (index < 20) {
            self->field_0x3c4 = index + 1;
            UnkShape_l80151c* shape = AddShape(layer, &g_unk_7172721508.ids[index], mask);
            UnkTileOutline outline;
            AddCorner(&outline, x1, y1);
            AddCorner(&outline, x0, y0);
            Submit(shape, &outline);
        }
    } else if (index < 20) {
        self->field_0x3c4 = index + 1;
        UnkShape_l80151c* shape = AddShape(layer, &g_unk_7172721508.ids[index], mask);
        UnkTileOutline outline;
        AddCorner(&outline, x0, y0);
        AddCorner(&outline, x1, y0);
        AddCorner(&outline, x1, y1);
        AddCorner(&outline, x0, y1);
        Submit(shape, &outline);
    }

    if (!self->field_0x3c8 && flag) {
        self->field_0x3c8 = true;
        fn_71008656d8(layer, 0x10000, 0x10, self->field_0x3d0);
    }
}
