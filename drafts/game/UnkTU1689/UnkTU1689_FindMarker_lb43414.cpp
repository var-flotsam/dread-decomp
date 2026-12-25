// The map menu's unit (tools/tu_map.py unit 1689, hint GUI::CMapMenuController): finds the marker at a point of the
// map. Of the two items of each marker that are shown and within `reach` of the point, the one whose centre is
// nearest is taken (the marker already picked stays picked, a breakable tile's counts as further away).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapIconKinds.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenu_lb3d508;
struct UnkMapPoint_lb3d508;
struct UnkWeightedSet_leb7f08;
bool fn_7100eb7f08(UnkWeightedSet_leb7f08* self);  // Whether the item has something to show.

struct UnkMapPoint_lb43414 {
    f32 x;
    f32 y;
};

// An icon's definition.
struct UnkMapIcon_lb43414 {
    CStrId kind;
    u8 pad_0x8[0xa8];
    bool scaled;          // 0xb0: its box follows the map's scale
    bool scaled_by_zoom;  // 0xb1: which of the two scales
};
static_assert(__builtin_offsetof(UnkMapIcon_lb43414, scaled) == 0xb0, "layout");

// One item of a marker, four-byte aligned.
struct __attribute__((packed, aligned(4))) UnkMapItem_lb43414 {
    UnkMapIcon_lb43414* icon;
    u8 pad_0x8[0x8];
    UnkMinimapRect box;  // 0x10
    u8 pad_0x20[0x40];
    u8 alpha_modifiers[0x28c];  // 0x60
    u8 size_modifiers[0x28c];   // 0x2ec

    ~UnkMapItem_lb43414() {
        fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(size_modifiers), 0);
        fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(alpha_modifiers), 0);
    }

    bool HasContent() { return fn_7100eb7f08(reinterpret_cast<UnkWeightedSet_leb7f08*>(this)); }
};
static_assert(sizeof(UnkMapItem_lb43414) == 0x578, "layout");

// A marker's items, built up to `count` so far.
struct UnkMapItems_lb43414 {
    u32 count;
    u32 storage[4 * sizeof(UnkMapItem_lb43414) / 4];

    UnkMapItem_lb43414* data() { return reinterpret_cast<UnkMapItem_lb43414*>(storage); }

    void Resize(u32 size) {
        const bool grows = count < size;
        if (!grows) {
            for (u32 i = size; i < count; ++i)
                data()[i].~UnkMapItem_lb43414();
        } else {
            for (u32 i = count; i < size; ++i)
                fn_7100eb7680(&data()[i]);
        }
        count = size;
    }

    // The item at `index`, built first with those before it.
    UnkMapItem_lb43414& At(u32 index) {
        if (index + 1 > count)
            Resize(index + 1);
        return data()[index];
    }
};

// A marker's node in the map's set of them: its id and its items.
struct UnkMapMarkerNode_lb43414 {
    CStrId id;
    UnkMapItems_lb43414 items;  // 0x8
    u8 pad_0x15ec[0xc];
    UnkMapMarkerNode_lb43414* next;  // 0x15f8
};
static_assert(__builtin_offsetof(UnkMapMarkerNode_lb43414, next) == 0x15f8, "layout");

using UnkMapMarkers_lb43414 = base::global::PooledChainedHashSet<UnkMapMarkerNode_lb43414>;

struct UnkMinimap_lb43414 {
    u8 pad_0x0[0xd64210];
    UnkMapMarkers_lb43414 markers;  // 0xd64210
    u8 pad_0xd642a0[0x144];
    f32 alpha;  // 0xd643e4
    f32 scale;  // 0xd643e8
};
static_assert(__builtin_offsetof(UnkMinimap_lb43414, scale) == 0xd643e8, "layout");

struct UnkMapMenu_lb43414 {
    u8 pad_0x0[0x4a8];
    CStrId marker;    // 0x4a8: the marker under the cursor
    u32 item;         // 0x4b0: which of its items
    bool keeps_pick;  // 0x4b4
};
static_assert(__builtin_offsetof(UnkMapMenu_lb43414, keeps_pick) == 0x4b4, "layout");

// An iteration over the markers, in bucket order; it ends early once the set has changed.
struct UnkMapMarkerIter_lb43414 {
    UnkMapMarkers_lb43414* set;
    UnkMapMarkerNode_lb43414* node;
    u32 bucket;
    u32 version;

    explicit UnkMapMarkerIter_lb43414(UnkMapMarkers_lb43414* s)
        : set(s), node(s->first_node), bucket(s->first_bucket), version(s->version) {}

    bool Changed() const { return set->version != version; }
    void Next() {
        node = node->next;
        if (node)
            return;
        while (++bucket < set->buckets.count) {
            node = set->buckets.data[bucket];
            if (node)
                return;
        }
        node = nullptr;
    }
};

inline bool IsTileKind_lb43414(const CStrId& kind) {
    return kind.data == g_unk_71727c80b0.data || kind.data == g_unk_71727c80b8.data ||
           kind.data == g_unk_71727c80c0.data || kind.data == g_unk_71727c80d0.data ||
           kind.data == g_unk_71727c80d8.data || kind.data == g_unk_71727c80e0.data ||
           kind.data == g_unk_71727c80e8.data;
}

inline f32 HalfDiagonal_lb43414(const UnkMinimapRect& box) {
    const f32 width = box.max_x - box.min_x;
    const f32 height = box.max_y - box.min_y;
    return sqrtf(width * width + height * height) * 0.5f;
}

// Scales a box about its centre.
inline void ScaleBox_lb43414(UnkMinimapRect& box, f32 scale) {
    const UnkMapPoint_lb43414 center = {(box.min_x + box.max_x) * 0.5f, (box.min_y + box.max_y) * 0.5f};
    const UnkMapPoint_lb43414 from = {(box.min_x - center.x) * scale, (box.min_y - center.y) * scale};
    const UnkMapPoint_lb43414 to = {(box.max_x - center.x) * scale, (box.max_y - center.y) * scale};
    box.min_x = center.x + from.x;
    box.min_y = center.y + from.y;
    box.max_x = center.x + to.x;
    box.max_y = center.y + to.y;
}

inline f32 LengthSquared_lb43414(const UnkMapPoint_lb43414& offset) {
    return offset.x * offset.x + offset.y * offset.y;
}

// How far a point is from a box on each axis, zero inside it.
inline UnkMapPoint_lb43414 Outside_lb43414(const UnkMinimapRect& box, const UnkMapPoint_lb43414& point) {
    f32 dx;
    if (point.x > box.max_x)
        dx = point.x - box.max_x;
    else if (point.x < box.min_x)
        dx = box.min_x - point.x;
    else
        dx = 0.0f;
    f32 dy;
    if (point.y > box.max_y)
        dy = point.y - box.max_y;
    else if (point.y < box.min_y)
        dy = box.min_y - point.y;
    else
        dy = 0.0f;
    return {dx, dy};
}

inline UnkMapPoint_lb43414 Center_lb43414(const UnkMinimapRect& box) {
    const UnkMapPoint_lb43414 sum = {box.min_x + box.max_x, box.min_y + box.max_y};
    return {sum.x * 0.5f, sum.y * 0.5f};
}

inline UnkMapPoint_lb43414 FromCenter_lb43414(const UnkMinimapRect& box, const UnkMapPoint_lb43414& point) {
    const UnkMapPoint_lb43414 center = Center_lb43414(box);
    return {center.x - point.x, center.y - point.y};
}

void fn_7100b43414(UnkMapMenu_lb3d508* menu, const UnkMapPoint_lb3d508* at, CStrId* id, u32* mode, f32 reach) {
    auto* self = reinterpret_cast<UnkMapMenu_lb43414*>(menu);
    const auto& point = *reinterpret_cast<const UnkMapPoint_lb43414*>(at);
    id->Reset();
    *mode = 0;
    auto* map = static_cast<UnkMinimap_lb43414*>(g_unk_7101d47310->field_0x2228);
    f32 nearest = 3.40282347e+38f;
    for (UnkMapMarkerIter_lb43414 it(&map->markers); it.node; it.Next()) {
        UnkMapMarkerNode_lb43414* node = it.node;
        UnkMapItem_lb43414& first = node->items.At(0);
        UnkMapItem_lb43414& second = node->items.At(1);
        const bool on_first = self->item == 0 && node->id.data == self->marker.data;
        const bool on_second = self->item == 1 && node->id.data == self->marker.data;
        bool first_shown = first.HasContent();
        bool second_shown = second.HasContent();
        if (first_shown)
            first_shown = first.icon->scaled || on_first || HalfDiagonal_lb43414(first.box) / map->scale > 40.0f;
        if (second_shown)
            second_shown = second.icon->scaled || on_second || HalfDiagonal_lb43414(second.box) / map->scale > 40.0f;

        if (first.icon && first_shown) {
            UnkMinimapRect box = first.box;
            if (first.icon->scaled)
                ScaleBox_lb43414(box, first.icon->scaled_by_zoom ? map->scale : map->alpha);
            const UnkMapPoint_lb43414 outside = Outside_lb43414(box, point);
            const f32 outside_y = outside.y * outside.y;
            const UnkMapPoint_lb43414 offset = FromCenter_lb43414(box, point);
            const bool keeps_pick = self->keeps_pick;
            const f32 distance = outside.x * outside.x + outside_y;
            const f32 from_center = LengthSquared_lb43414(offset);
            const bool better = (on_first && keeps_pick) || from_center < nearest;
            if (distance < reach * reach && better) {
                *id = node->id;
                *mode = 0;
                nearest = from_center;
                if (IsTileKind_lb43414(first.icon->kind))
                    nearest += 50.0f;
            }
        }
        if (second.icon && second_shown) {
            const UnkMapPoint_lb43414 outside = Outside_lb43414(second.box, point);
            const f32 outside_y = outside.y * outside.y;
            const UnkMapPoint_lb43414 offset = FromCenter_lb43414(second.box, point);
            const bool keeps_pick = self->keeps_pick;
            const f32 distance = outside.x * outside.x + outside_y;
            const f32 from_center = LengthSquared_lb43414(offset);
            const bool better = (on_second && keeps_pick) || from_center < nearest;
            if (distance < reach * reach && better) {
                *id = node->id;
                *mode = 1;
                nearest = from_center;
            }
        }
        if (it.Changed())
            break;
    }
}
