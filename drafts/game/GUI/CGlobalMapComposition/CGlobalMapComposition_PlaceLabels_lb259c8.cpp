// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): nudges parts of the global map. The first call
// keeps where five area labels are; every call places them a little off that, moves Artaria's glow and highlight
// back to their origin and shifts two lines down.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiPos.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkMapComposition_ovb0109;
void CGlobalMapComposition_SetAreaPosition(UnkMapComposition_ovb0109* self, const CStrId& name, const base::math::CVector2D* position);
UnkVec2Result CGlobalMapComposition_GetAreaPosition(UnkMapComposition_ovb0109* self, const CStrId& name);

// Statics of this TU that aren't reconstructed: padding that puts the names at their original offsets in the TU's
// merged globals. There is no anchor: it would sort before the function's own flags, and the pieces keep each other.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
}  // namespace

// CLEANUP(steering): padding: the unit's unwritten header ids and transport names between the flags and the names
void refl_UnkStaticsUse_7100b259c8(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
}

struct UnkGlobalMapLayout_lb259c8 {
    u8 pad_0x0[0x5e0];
    UnkGuiDisplayObjectContainer* areas;  // 0x5e0: the "AreasComposition" container
};

static inline UnkGuiDisplayObjectContainer* AsContainer(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(fn_71011d7b84()))
               ? static_cast<UnkGuiDisplayObjectContainer*>(o)
               : nullptr;
}

static inline UnkGuiDisplayObject* AsSprite(UnkGuiDisplayObject* o) {
    return o && fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(o->GetClass()),
                              reinterpret_cast<const base::reflection::CType*>(fn_71011f6890()))
               ? o
               : nullptr;
}

static inline void Place(UnkGuiDisplayObject* object, const CVector2D& position) {
    fn_71011cde64(object, &position, 0, 0);
    fn_71011cd5a0(object);
}

// Where a label is now.
static inline void ReadLabel(UnkMapComposition_ovb0109* map, const CStrId& name, CVector2D& out) {
    UnkVec2Result position = CGlobalMapComposition_GetAreaPosition(map, name);
    out.x = position.x;
    out.y = position.y;
}

// Places a label off `origin` by (dx, dy).
static inline void PlaceLabel(UnkMapComposition_ovb0109* map, const CStrId& name, const CVector2D& origin, f32 dx,
                              f32 dy) {
    CVector2D position = origin;
    position.x += dx;
    position.y += dy;
    CGlobalMapComposition_SetAreaPosition(map, name, &position);
}

// Where a sprite is now.
static inline void ReadSprite(UnkGuiDisplayObject* sprite, CVector2D& out) {
    UnkGuiPos position = fn_71011f6240(&sprite->field_0x78, 0, 0);
    out.x = position.x;
    out.y = position.y;
}

// Places a sprite off `origin` by (dx, dy).
static inline void PlaceSprite(UnkGuiDisplayObject* sprite, const CVector2D& origin, f32 dx, f32 dy) {
    CVector2D position = {origin.x + dx, origin.y + dy};
    Place(sprite, position);
}

// CLEANUP(steering): padding: the unit's unwritten header ids and transport names between the flags and the names
void fn_7100b259c8(UnkGlobalMapLayout_lb259c8* self) {
    UnkMapComposition_ovb0109* map = reinterpret_cast<UnkMapComposition_ovb0109*>(self);

    static const CStrId s_cave("MAP_CAV", true);
    static const CStrId s_magma("MAP_MAG", true);
    static const CStrId s_forest("MAP_FOR", true);
    static const CStrId s_sanctuary("MAP_SANC", true);
    static const CStrId s_ship("MAP_SHIP", true);
    static bool s_labels_read = false;
    static CVector2D s_cave_origin;
    static CVector2D s_magma_origin;
    static CVector2D s_forest_origin;
    static CVector2D s_sanctuary_origin;
    static CVector2D s_ship_origin;
    if (!s_labels_read) {
        s_labels_read = true;
        ReadLabel(map, s_cave, s_cave_origin);
        ReadLabel(map, s_magma, s_magma_origin);
        ReadLabel(map, s_forest, s_forest_origin);
        ReadLabel(map, s_sanctuary, s_sanctuary_origin);
        ReadLabel(map, s_ship, s_ship_origin);
    }
    PlaceLabel(map, s_cave, s_cave_origin, 0.001875f, 0.001875f);
    PlaceLabel(map, s_magma, s_magma_origin, 0.005f, -0.001875f);
    PlaceLabel(map, s_forest, s_forest_origin, -0.001875f, -0.005f);
    PlaceLabel(map, s_sanctuary, s_sanctuary_origin, -0.003125f, 0.0f);
    PlaceLabel(map, s_ship, s_ship_origin, 0.001875f, 0.0f);

    static const CStrId s_glow("Glow", true);
    static const CStrId s_highlight("Highlight", true);
    if (UnkGuiDisplayObjectContainer* magma = AsContainer(fn_71011d94d4(self->areas, s_magma))) {
        CVector2D zero = {0.0f, 0.0f};
        if (UnkGuiDisplayObject* glow = AsSprite(fn_71011d94d4(magma, s_glow)))
            Place(glow, zero);
        if (UnkGuiDisplayObject* highlight = AsSprite(fn_71011d94d4(magma, s_highlight)))
            Place(highlight, zero);
    }

    static const CStrId s_aqua_area("C_CAV-AQUA-3", true);
    static const CStrId s_aqua_line("Line (1)", true);
    if (UnkGuiDisplayObjectContainer* area = AsContainer(fn_71011d94d4(self->areas, s_aqua_area))) {
        if (UnkGuiDisplayObject* line = AsSprite(fn_71011d94d4(area, s_aqua_line))) {
            static bool s_read = false;
            static CVector2D s_origin;
            if (!s_read) {
                s_read = true;
                ReadSprite(line, s_origin);
            }
            PlaceSprite(line, s_origin, 0.0f, 0.00125f);
        }
    }

    static const CStrId s_magma_area("C_CAV-MAG-1", true);
    static const CStrId s_magma_line("Line (1)", true);
    if (UnkGuiDisplayObjectContainer* area = AsContainer(fn_71011d94d4(self->areas, s_magma_area))) {
        if (UnkGuiDisplayObject* line = AsSprite(fn_71011d94d4(area, s_magma_line))) {
            static bool s_read = false;
            static CVector2D s_origin;
            if (!s_read) {
                s_read = true;
                ReadSprite(line, s_origin);
            }
            PlaceSprite(line, s_origin, 0.0f, 0.00125f);
        }
    }
}
