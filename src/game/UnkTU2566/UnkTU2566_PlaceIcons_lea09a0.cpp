// Unit 2566 (minimap manager): refreshes the icons of a marked place: moves them to it, or above the icon of the
// place it hangs from, gives the icon, its frame and its arrow their pictures, boxes and the colour of the place's
// kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71727c8080;
extern CStrId g_unk_71727c8088;
extern CStrId g_unk_71727c8090;

struct UnkMarkedPlace_lea09a0 {
    u32 kind;
    CStrId icon_id;    // 0x8
    CStrId arrow_id;   // 0x10
    CStrId anchor_id;  // 0x18: the icon this one stands above
    u8 pad_0x20[0x4];
    UnkMinimapVec2 position;  // 0x24
    UnkMinimapRect box;       // 0x2c
};
static_assert(__builtin_offsetof(UnkMarkedPlace_lea09a0, box) == 0x2c, "layout");

// An icon's definition with the two flags for how its height is scaled.
struct UnkIconPicture_lea09a0 {
    u8 pad_0x0[0xb0];
    bool scaled_by_layers;  // 0xb0
    bool scaled_by_zoom;    // 0xb1
};

// An icon with its second picture.
struct __attribute__((packed, aligned(4))) UnkArrowIcon_lea09a0 {
    UnkMinimapNodeIcon* picture;
    u8 pad_0x8[0x30];
    UnkMinimapNodeIcon* back;   // 0x38
    UnkMinimapVec3 back_color;  // 0x40
};

// The icons of a node, as its key is mapped to them.
struct UnkIconList_lea09a0 {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkMinimapNodeItem)];

    UnkMinimapNodeItem* items() { return reinterpret_cast<UnkMinimapNodeItem*>(storage); }

    UnkMinimapNodeItem* First() {
        if (count < 1) {
            fn_7100eb7680(items());
            count = 1;
        }
        return items();
    }
};

struct UnkMinimapColors_lea09a0 {
    u8 pad_0x0[0x24];
    UnkMinimapVec3 other;  // 0x24
    u8 pad_0x30[0x1bc];
    UnkMinimapVec3 kinds[5];  // 0x1ec

    const UnkMinimapVec3& Of(u32 kind) const {
        switch (kind) {
            case 0:
                return kinds[0];
            case 1:
                return kinds[1];
            case 2:
                return kinds[2];
            case 3:
                return kinds[3];
            case 4:
                return kinds[4];
            default:
                return other;
        }
    }
};
static_assert(__builtin_offsetof(UnkMinimapColors_lea09a0, kinds) == 0x1ec, "layout");

inline UnkMinimapIconNode* NodeFor_lea09a0(UnkMinimapManager_e9336c* self, const CStrId& id) {
    return FindOrAddNode(&self->records, &id);
}

inline bool HasNode(UnkKeyBuckets_b0200* buckets, const CStrId& id) {
    if (buckets->count) {
        UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(id.data);
        const u32 hash = object->hash_a ^ object->hash_b;
        const u32 i = hash % buckets->capacity;
        if (i < buckets->count) {
            UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(buckets), i));
            for (; node; node = node->next)
                if (node->key == reinterpret_cast<UnkKeyObject_b0200*>(id.data))
                    return true;
        }
    }
    return false;
}

// The icons kept for an id, or null when it has none.
inline UnkIconList_lea09a0* FindIcons(UnkMinimapManager_e9336c* self, const CStrId& id) {
    if (self->records.count) {
        UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(id.data);
        const u32 hash = object->hash_a ^ object->hash_b;
        const u32 i = hash % self->records.capacity;
        if (i < self->records.count) {
            UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(&self->records.data), i));
            for (; node; node = node->next)
                if (node->key == reinterpret_cast<UnkKeyObject_b0200*>(id.data))
                    return reinterpret_cast<UnkIconList_lea09a0*>(&node->count);
        }
    }
    return nullptr;
}

// Moves a node's icons to `place`, which is read again for each.
inline void MoveIconsTo(UnkMinimapIconNode* node, const UnkMinimapVec2& place) {
    for (UnkMinimapNodeItem& item : *node) {
        const UnkMinimapVec2 to = place;
        item.MoveTo(to, g_unk_7101647774);
    }
}

inline UnkMinimapVec2 Shifted(const UnkMinimapVec2& from, const UnkMinimapVec2& by) {
    return UnkMinimapVec2(from.x + by.x, from.y + by.y);
}

// How far an icon's box reaches from its middle once its picture is scaled.
inline f32 ScaledReach(const UnkMinimapManager_e9336c* self, f32 reach, const UnkMinimapNodeIcon* icon) {
    const UnkIconPicture_lea09a0* picture = reinterpret_cast<const UnkIconPicture_lea09a0*>(icon);
    if (picture->scaled_by_zoom)
        reach *= self->scale;
    else if (picture->scaled_by_layers)
        reach *= self->alpha;
    return reach;
}

void fn_7100ea09a0(UnkMinimapManager_e9336c* self, void* record, u32 flag) {
    UnkMarkedPlace_lea09a0* place = static_cast<UnkMarkedPlace_lea09a0*>(record);

    UnkMinimapIconNode* node = NodeFor_lea09a0(self, place->icon_id);
    MoveIconsTo(node, place->position);

    UnkMinimapNodeItem* icon = node->Item(0);
    icon->icon = self->data->icons.FindOrNull(g_unk_71727c8078);
    icon->box = place->box;

    UnkMinimapNodeItem* frame = node->Item(2);
    frame->icon = self->data->icons.FindOrNull(g_unk_71727c8080);
    frame->box = place->box;

    if (place->anchor_id.data != &g_string_pool->empty && HasNode(&self->records, place->anchor_id)) {
        UnkMinimapNodeItem* anchor = FindIcons(self, place->anchor_id)->First();
        const f32 reach = ScaledReach(self, (icon->box.max_y - icon->box.min_y) * 0.5f, icon->icon);
        f32 anchor_reach = (anchor->box.max_y - anchor->box.min_y) * 0.5f;
        if (anchor->icon)
            anchor_reach = ScaledReach(self, anchor_reach, anchor->icon);
        MoveIconsTo(node, Shifted(icon->center, UnkMinimapVec2(0.0f, reach + anchor_reach * 0.5f)));
    }

    icon->color = reinterpret_cast<const UnkMinimapColors_lea09a0&>(g_tunable_minimap_manager).Of(place->kind);
    frame->color = icon->color;
    fn_7100eb7700(icon, true, flag & 1, false);
    fn_7100eb7700(frame, true, flag & 1, false);

    UnkArrowIcon_lea09a0* arrow =
        reinterpret_cast<UnkArrowIcon_lea09a0*>(NodeFor_lea09a0(self, place->arrow_id)->Item(0));
    arrow->picture = self->data->icons.FindOrNull(g_unk_71727c8090);
    arrow->back = self->data->icons.FindOrNull(g_unk_71727c8088);
    arrow->back_color = icon->color;
}
