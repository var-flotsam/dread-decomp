// Unit 2566 (minimap manager): draws the breakable tiles of the scenario's regions: hides those of a region out of
// view, places and draws the icon of every other one and, for a kind the map points out, hands the icons to the
// second pass with a marker over the whole group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkMinimapIconKinds.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapView_le98768;
struct UnkArea_le98768;
struct UnkGrid_le79e1c;
struct UnkRect_le79e1c;

extern CStrId g_unk_71729cdae0 __attribute__((visibility("hidden")));  // the state of a tile already broken

bool fn_7100e79c64(UnkMinimapView_le98768* self, const UnkArea_le98768* area, void* arg, f32 scale);
bool fn_7100e79e1c(UnkGrid_le79e1c* grid, const UnkRect_le79e1c* rect);

// A keyed list: values, their keys and the count.
template <class T>
struct UnkTileList_lea10f0 {
    T* values;
    void* keys;
    u32 count;
    u8 pad_0x14[0x14];

    T* begin() { return values; }
    T* end() { return values + count; }
};

// One tile: its id, its box and its state.
struct UnkTile_lea10f0 {
    CStrId id;
    UnkMinimapRect box;  // 0x8
    u32 state;           // 0x18
    u8 pad_0x1c[0x4];

    bool IsBroken() const { return state == 2; }
};
static_assert(sizeof(UnkTile_lea10f0) == 0x20, "layout");

// The tiles of one kind that stand together: their colour and the box around them all.
struct UnkTileGroup_lea10f0 {
    CStrId id;
    UnkTileList_lea10f0<UnkTile_lea10f0> tiles;  // 0x8
    u32 kind;                                    // 0x30
    UnkMinimapVec3 color;                        // 0x34
    UnkMinimapRect box;                          // 0x40
};
static_assert(sizeof(UnkTileGroup_lea10f0) == 0x50, "layout");

struct UnkTileRegion_lea10f0 {
    UnkTileList_lea10f0<UnkTileGroup_lea10f0> groups;
    UnkMinimapRect box;  // 0x28
    u8 pad_0x38[0x58];
};
static_assert(sizeof(UnkTileRegion_lea10f0) == 0x90, "layout");

// The icons of a tile, and the id of the state they are drawn in.
struct UnkTileIcons_lea10f0 {
    u8 icons[0x15f0];
    CStrId state;  // 0x15f0
};

// The map menu: the tile it points at.
struct UnkTileMenu_lea10f0 {
    u8 pad_0x0[0x4a8];
    CStrId pointed;  // 0x4a8
};

// The minimap tunable's colours for a group that is pointed out.
struct UnkTileColors_lea10f0 {
    u8 pad_0x0[0x90];
    UnkMinimapVec3 highlight;         // 0x90
    UnkMinimapVec3 highlight_broken;  // 0x9c
};

// The icons of the kinds of tile that have one, from kind 1 on, by what breaks them.
static const CStrId* const s_kind_icons_lea10f0[9] asm("g_unk_7101ca9f28") = {
    &g_unk_71727c80b0, &g_unk_71727c80b8, &g_unk_71727c80c0, &g_unk_71727c80c8, &g_unk_71727c80d0,
    &g_unk_71727c80d8, &g_unk_71727c80e0, &g_empty_str_id,   &g_unk_71727c80e8,
};

// The icon of a kind of tile: the empty id for a kind that has none.
static inline const CStrId& TileIconKind(u32 kind) {
    const s32 index = kind - 1;
    if (static_cast<u32>(index) <= 8)
        return *s_kind_icons_lea10f0[index];
    return g_empty_str_id;
}

inline bool Overlaps(const UnkMinimapRect& view, const UnkMinimapRect& box) {
    return box.max_x >= view.min_x && box.min_x <= view.max_x && box.max_y >= view.min_y && box.min_y <= view.max_y;
}

static inline UnkMinimapVec2 CentreOf(const UnkMinimapRect& box) {
    const f32 width_sum = box.min_x + box.max_x;
    const f32 height_sum = box.min_y + box.max_y;
    return UnkMinimapVec2(width_sum * 0.5f, height_sum * 0.5f);
}

static inline void MoveBy(UnkMinimapRect& box, f32 x, f32 y) {
    box.min_x += x;
    box.min_y += y;
    box.max_x += x;
    box.max_y += y;
}

// Shrinks or grows a box around its centre.
static inline void ScaleAroundCentre(UnkMinimapRect& box, f32 scale) {
    const f32 x = (box.min_x + box.max_x) * 0.5f;
    const f32 y = (box.max_y + box.min_y) * 0.5f;
    MoveBy(box, -x, -y);
    box.min_x *= scale;
    box.min_y *= scale;
    box.max_x *= scale;
    box.max_y *= scale;
    MoveBy(box, x, y);
}

// Whether half of the cells a box covers have been revealed.
static inline bool IsRevealed(UnkMinimapManager_e9336c* self, const UnkMinimapRect& box) {
    return fn_7100e79c64(reinterpret_cast<UnkMinimapView_le98768*>(self->field_0x118),
                         reinterpret_cast<const UnkArea_le98768*>(&box), nullptr, 0.5f);
}

static inline bool IsLocked(UnkMinimapManager_e9336c* self, const UnkMinimapRect& box) {
    return fn_7100e79e1c(reinterpret_cast<UnkGrid_le79e1c*>(self->field_0x118),
                         reinterpret_cast<const UnkRect_le79e1c*>(&box));
}

void fn_7100ea10f0(UnkMinimapManager_e9336c* self) {
    auto& regions = reinterpret_cast<UnkTileList_lea10f0<UnkTileRegion_lea10f0>&>(self->pad_0xd643b8);
    for (UnkTileRegion_lea10f0& region : regions) {
        const bool visible = Overlaps(self->view, region.box);
        for (UnkTileGroup_lea10f0& group : region.groups) {
            if (visible) {
                const CStrId& kind = TileIconKind(group.kind);
                const bool held = ContainsKind(self->held_kinds, kind);
                UnkMinimapNodeIcon* definition = self->data->icons.FindOrNull(kind);
                bool all_broken = true;
                for (UnkTile_lea10f0& tile : group.tiles) {
                    UnkMinimapIconNode* node = FindOrAddNode(&self->records, &tile.id);
                    UnkMinimapNodeItem* icon = node->Item(0);
                    icon->icon = definition;
                    const bool shown = Overlaps(self->view, tile.box) && IsRevealed(self, tile.box);
                    fn_7100eb7700(icon, shown, true, false);
                    if (!shown)
                        continue;

                    node->MoveAll(CentreOf(tile.box));
                    icon->box = tile.box;
                    ScaleAroundCentre(icon->box, 0.8f);
                    icon->color = group.color;
                    reinterpret_cast<UnkTileIcons_lea10f0*>(node)->state =
                        tile.IsBroken() ? g_unk_71729cdae0 : g_empty_str_id;
                    all_broken &= tile.IsBroken();

                    const bool pointed =
                        !held && reinterpret_cast<UnkTileMenu_lea10f0*>(self->menu->target)->pointed == tile.id;
                    if (pointed && IsLocked(self, tile.box))
                        icon->color = group.color * 0.5f;
                    if (held) {
                        fn_7100eb7ff0(icon, 7, tile.IsBroken(), true);
                        self->pass_items[1].PushBack(icon);
                    } else {
                        fn_7100eb7ff0(icon, 8, !pointed, true);
                        DrawNodeItem(self, icon);
                    }
                }

                if (held) {
                    UnkMinimapIconNode* node = FindOrAddNode(&self->records, &group.id);
                    UnkMinimapNodeItem* marker = node->Item(2);
                    const UnkTileColors_lea10f0& colors =
                        reinterpret_cast<const UnkTileColors_lea10f0&>(g_tunable_minimap_manager);
                    marker->icon = self->data->icons.FindOrNull(g_unk_71727c80a0);
                    marker->box = group.box;
                    marker->color = all_broken ? colors.highlight_broken : colors.highlight;
                    const f32 half_height = (marker->box.max_y - marker->box.min_y) * 0.5f;
                    UnkMinimapVec2 place = CentreOf(group.box);
                    place.y -= half_height;
                    node->MoveAll(place);
                    fn_7100eb7700(marker, IsRevealed(self, group.box), true, false);
                    self->pass_items[0].PushBack(marker);
                }
            } else {
                for (UnkTile_lea10f0& tile : group.tiles) {
                    if (UnkMinimapNodeItem* icon = FindItem(&self->records, &tile.id, 0))
                        fn_7100eb7700(icon, false, true, false);
                }
            }
        }
    }
}
