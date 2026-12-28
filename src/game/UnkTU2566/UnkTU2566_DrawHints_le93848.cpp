// Unit 2566 (minimap manager): redraws the two small-map passes: the current scenario's bounds, the areas of
// the breakable hints not shown yet, and, over the first pass, the frame around the view while the map is
// open.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CBreakableHintComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMinimapDraw.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU259.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;

// The parts of the minimap's tunable read here.
struct UnkMinimapColors_le93848 {
    u8 pad_0x0[0x3c];
    UnkMinimapVec3 frame;  // 0x3c
    u8 pad_0x48[0x3c];
    UnkMinimapVec3 bounds;  // 0x84
};

// A section's properties by id.
struct UnkSectionValues_le93848 {
    UnkReflValue* values;
    CStrId* ids;
    u32 count;

    UnkReflValue* Find(const CStrId& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};

// Whether each hint is shown, by the hint's id.
struct UnkHintFlags_le93848 {
    bool* values;
    CStrId* ids;
    u32 count;
};

struct UnkHintArea_le93848 {
    u8 pad_0x0[0x50];
    UnkMinimapRect box;
};

struct UnkHintAreas_le93848 {
    UnkHintArea_le93848* values;
    CStrId* ids;
    u32 count;

    UnkHintArea_le93848* Find(const CStrId& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};

struct UnkMinimapLayers_le93848 {
    u8 pad_0x0[0x6118];
    UnkHintAreas_le93848 hint_areas;  // 0x6118
};

struct UnkMinimapManager_le93848 {
    u8 pad_0x0[0x68];
    UnkMinimapLayers_le93848* map;  // 0x68
    u8 pad_0x70[0x4c];
    f32 zoom;  // 0xbc
    u8 pad_0xc0[0x50];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd63d30 - 0x118];
    UnkMinimapRect view;  // 0xd63d30
    u8 pad_0xd63d40[0x18];
    UnkMinimapRect bounds;  // 0xd63d58
    u8 pad_0xd63d68[0xd8];
    u8 timer[0x170];             // 0xd63e40
    UnkSceneObject* objects[2];  // 0xd63fb0
    u8 pad_0xd63fc0[0x10];
    u32 layer;  // 0xd63fd0
    u8 pad_0xd63fd4[0x1f2];
    bool always_bounds;  // 0xd641c6
    u8 pad_0xd641c7[0x129];
    CRntVector<CStrId> kinds;  // 0xd642f0
    u8 pad_0xd64318[0x228];
    f32 hint_alpha;  // 0xd64540
    u8 pad_0xd64544[0x12c];
    u8 text[0xd0];    // 0xd64670
    f32 frame_alpha;  // 0xd64740
};
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, bounds) == 0xd63d58, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, timer) == 0xd63e40, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, objects) == 0xd63fb0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, layer) == 0xd63fd0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, always_bounds) == 0xd641c6, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, kinds) == 0xd642f0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, hint_alpha) == 0xd64540, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le93848, frame_alpha) == 0xd64740, "layout");

// BREAKABLE_HINTS' qualified id, built on first use.
static inline const CGameBBPropID& HintsId() {
    CGameBBPropID& id = ItemQualifiedId(g_unk_7172711390);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(g_unk_7172711390), CStrId::Empty());
    return id;
}

static inline void ClearLists() {
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    lists[0].count = 0;
    lists[1].count = 0;
    lists[3].count = 0;
}


void fn_7100e93848(UnkMinimapManager_le93848* self) {
    if (!self->objects[0] || !self->objects[1])
        return;
    fn_71001be430(self->objects[0]->field_0x130, 0, false);
    fn_71001be430(self->objects[0]->field_0x130, 1, false);
    fn_71001be430(self->objects[1]->field_0x130, 0, false);
    fn_71001be430(self->objects[1]->field_0x130, 1, false);
    self->layer = self->layer == 0;
    ClearLists();

    const UnkMinimapColors_le93848& colors = reinterpret_cast<const UnkMinimapColors_le93848&>(g_tunable_minimap_manager);
    if (self->scenario == *fn_7100de9bf8(g_unk_7101d47310) && (fn_710002fb70(self->timer) || self->always_bounds)) {
        const UnkMinimapVec3 color = colors.bounds;
        UnkMinimapRect box = self->bounds;
        if (g_unk_710b372a98->pad_0x0[0x318367b])
            ScaleAboutCenter(box, 1.0f / fn_71001d7320(g_unk_710b372a98));
        fn_7100eb8cf0(&g_unk_71729cdaa0.lists[0], &g_unk_71729cdaa0.lists[3], &g_unk_71729cdaa0.lists[1], &box,
                      UnkMinimapColor(color, 1.0f), false, 600.0f);
    }

    {
        UnkGameManager* manager = g_unk_7101d47310;
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_7100dfbda4(manager, self->scenario);
        const CGameBBPropID& hints_id = HintsId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id)) {
            UnkSectionValues_le93848* values =
                reinterpret_cast<UnkSectionValues_le93848*>(&section->data.properties);
            UnkReflValue* value = values->Find(hints_id.id);
            if (value != &values->values[values->count] && value->type) {
                void* data = value->by_reference == 1 || value->type->m_size > 8 ? value->data : value;
                bool is_hints = fn_710009d50c(value->type, reinterpret_cast<const CType*>(&g_unk_7172735f58));
                if (data && is_hints) {
                    UnkHintFlags_le93848* hints = static_cast<UnkHintFlags_le93848*>(data);
                    const f32 alpha = self->hint_alpha;
                    const CStrId* id = hints->ids;
                    const bool* shown = hints->values;
                    for (; id != hints->ids + hints->count; ++id, ++shown) {
                        if (*shown)
                            continue;
                        UnkHintAreas_le93848& areas = self->map->hint_areas;
                        UnkHintArea_le93848* area = areas.Find(*id);
                        if (area != &areas.values[areas.count])
                            fn_7100eb8cf0(&g_unk_71729cdaa0.lists[0], &g_unk_71729cdaa0.lists[3],
                                          &g_unk_71729cdaa0.lists[1], &area->box,
                                          UnkMinimapColor(UnkMinimapVec3(1.0f, 1.0f, 1.0f), alpha), false, 600.0f);
                    }
                }
            }
        }
    }

    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    fn_7100148148(self->objects[0], self->layer, UnkMinimapListSpan(lists[0]), UnkMinimapListSpan(lists[1]));
    fn_7100148178(self->objects[0], self->layer, UnkMinimapListSpan(lists[3]), 4);
    fn_71001be430(self->objects[0]->field_0x130, self->layer, true);
    fn_7100149490(self->objects[0], true);
    ClearLists();
    if (fn_710002fb70(self->timer)) {
        fn_7100eb7358(self->text, self->kinds.count != 0, 0);
        UnkMinimapRect box = self->view;
        const f32 margin = self->zoom * 10.0f;
        box.min_x = box.min_x - margin;
        box.min_y = box.min_y - margin;
        box.max_x = margin + box.max_x;
        box.max_y = margin + box.max_y;
        fn_7100eb8cf0(&lists[0], &lists[3], &lists[1], &box,
                      UnkMinimapColor(colors.frame, self->frame_alpha), true, 600.0f);
    }
    fn_7100148148(self->objects[1], self->layer, UnkMinimapListSpan(lists[0]), UnkMinimapListSpan(lists[1]));
    fn_7100148178(self->objects[1], self->layer, UnkMinimapListSpan(lists[3]), 1);
    fn_71001be430(self->objects[1]->field_0x130, self->layer, true);
    fn_7100149490(self->objects[1], true);
}
