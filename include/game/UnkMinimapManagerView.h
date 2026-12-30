#pragma once

// The minimap manager as its icon-drawing steps see it (fn_7100ea03d0, fn_7100e95f60 and fn_7100e95904, which
// fn_7100e9336c calls): the view, the icons kept by id, the kinds of icon held back and the second pass's items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkTimedCurve.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/Vector3.h"  // a_u32
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

struct UnkMinimapItem;

struct UnkKeyObject_b0200 {
    u8 pad_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};

struct UnkKeyRecord_b0200 {
    UnkKeyObject_b0200* key;
    u8 value[0x15f0];  // 0x8
    UnkKeyRecord_b0200* next;  // 0x15f8
};

struct UnkKeyBuckets_b0200 {
    UnkKeyRecord_b0200** data;
    u32 count;
    u32 capacity;
};

struct UnkKeyIter_b0200 {
    UnkKeyRecord_b0200* node;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    UnkKeyIter_b0200(const UnkKeyIter_b0200& o)
        : node(o.node), field_0x8(o.field_0x8), field_0x10(o.field_0x10), field_0x18(o.field_0x18) {}
};

// The minimap's two-float vector, which copies word by word. Its user-provided copy constructor makes a by-value
// argument go through a temporary passed by address.
struct UnkMinimapVec2 {
    f32 x;
    f32 y;
    UnkMinimapVec2() {}
    UnkMinimapVec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkMinimapVec2 operator*(f32 s) const { return UnkMinimapVec2(x * s, y * s); }
    UnkMinimapVec2(const UnkMinimapVec2& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
    }
};

// An icon's definition (0xc8 bytes) starts with its kind's id.
struct UnkMinimapNodeIcon {
    base::global::CStrId kind;
    u8 pad_0x8[0xc0];
};

// The icon definitions by id.
struct UnkMinimapNodeIcons {
    UnkMinimapNodeIcon* values;
    base::global::CStrId* ids;
    u32 count;

    UnkMinimapNodeIcon* End() { return &values[count]; }
    UnkMinimapNodeIcon* Find(const base::global::CStrId& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i].data == id.data)
                return &values[i];
        return End();
    }
    UnkMinimapNodeIcon* FindOrNull(const base::global::CStrId& id) {
        UnkMinimapNodeIcon* icon = Find(id);
        return icon == End() ? nullptr : icon;
    }
};

struct UnkMinimapNodeData {
    u8 pad_0x0[0xa8];
    UnkMinimapNodeIcons icons;  // 0xa8
};

// One icon of a node (0x578 bytes, four-byte aligned).
struct __attribute__((packed, aligned(4))) UnkMinimapNodeItem {
    UnkMinimapNodeIcon* icon;
    UnkMinimapVec2 center;  // 0x8
    UnkMinimapRect box;     // 0x10
    UnkMinimapVec3 color;   // 0x20
    u8 pad_0x2c[0xc];
    UnkMinimapNodeIcon* field_0x38;
    u8 pad_0x40[0x538];

    // Moves the icon and its box to `to` when it is off by more than `margin`.
    void MoveTo(const UnkMinimapVec2& to, const f32 margin) {
        if (center.x - margin > to.x || margin + center.x < to.x || center.y - margin > to.y ||
            margin + center.y < to.y) {
            const f32 dx = to.x - center.x;
            const f32 dy = to.y - center.y;
            box.min_x = dx + box.min_x;
            box.min_y = dy + box.min_y;
            box.max_x = dx + box.max_x;
            box.max_y = dy + box.max_y;
            center = to;
        }
    }

    // The box around the icon's place: 100 to either side and 200 up.
    void BoxAroundCenter() {
        box = UnkMinimapRect(center.x + -100.0f, center.y, center.x + 100.0f, center.y + 200.0f);
    }
};
static_assert(__builtin_offsetof(UnkMinimapNodeItem, field_0x38) == 0x38, "layout");
static_assert(sizeof(UnkMinimapNodeItem) == 0x578, "layout");

// The icons kept for an id, built up to an index when it is first asked for.
struct UnkMinimapIconNode {
    UnkKeyObject_b0200* key;
    u32 count;                                              // 0x8
    alignas(4) u8 storage[4 * sizeof(UnkMinimapNodeItem)];  // 0xc: the icons, raw until built
    u8 pad_0x15ec[0xc];
    UnkMinimapIconNode* next;  // 0x15f8

    UnkMinimapNodeItem* items() { return reinterpret_cast<UnkMinimapNodeItem*>(storage); }
    UnkMinimapNodeItem* begin() { return items(); }
    UnkMinimapNodeItem* end() { return items() + count; }

    // Moves every icon built so far to `place`.
    void MoveAll(const UnkMinimapVec2& place) {
        const f32 margin = g_unk_7101647774;
        const UnkMinimapVec2 to = place;
        for (UnkMinimapNodeItem& item : *this)
            item.MoveTo(to, margin);
    }

    UnkMinimapNodeItem* Item(u32 index) {
        const u32 needed = index + 1;
        if (needed > count) {
            for (u32 i = count; i < needed; ++i)
                fn_7100eb7680(items() + i);
            count = needed;
        }
        return items() + index;
    }
};
static_assert(__builtin_offsetof(UnkMinimapIconNode, next) == 0x15f8, "layout");

// A place the map marks with icons: the ids its icons are kept by, and its box.
struct UnkMinimapPlace {
    u8 pad_0x0[0x8];
    base::global::CStrId icon_id;   // 0x8
    base::global::CStrId arrow_id;  // 0x10
    u8 pad_0x18[0x14];
    UnkMinimapRect box;  // 0x2c
    u8 pad_0x3c[0xdc];
};
static_assert(sizeof(UnkMinimapPlace) == 0x118, "layout");

struct UnkMinimapPlaces {
    UnkMinimapPlace* values;
    base::global::CStrId* ids;
    u32 count;

    UnkMinimapPlace* begin() { return values; }
    UnkMinimapPlace* end() { return values + count; }
};

// A string id that can be moved from (CStrId's copy; its destructor releases in two steps).
struct UnkMinimapVisitId : base::global::StrIdBase {
    UnkMinimapVisitId(const base::global::CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkMinimapVisitId(UnkMinimapVisitId&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkMinimapVisitId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// Where an icon was seen, and the list of them kept for a scenario.
struct UnkMinimapVisit {
    UnkMinimapVisitId icon;
    UnkMinimapVec2 position;

    UnkMinimapVisit(const base::global::CStrId& icon, const UnkMinimapVec2& position) : icon(icon), position(position) {}
    UnkMinimapVisit(UnkMinimapVisit&& other)
        : icon(static_cast<UnkMinimapVisitId&&>(other.icon)), position(other.position) {}
};

struct UnkMinimapVisits : base::global::CRntVector<UnkMinimapVisit> {
    // EmplaceBack through the out-of-line reserve.
    void Add(UnkMinimapVisit&& visit) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
            for (;;) {
            }
        fn_7100b48af4(reinterpret_cast<UnkIdValuesArray*>(this), new_capacity);
        new (&data[count]) UnkMinimapVisit(static_cast<UnkMinimapVisit&&>(visit));
        ++count;
    }
};

struct UnkMinimapHistory : base::global::CRntSmallDictionary<base::global::CStrId, UnkMinimapVisits> {
    UnkMinimapVisits* Find(const base::global::CStrId& scenario) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == scenario.data)
                return &values[i];
        return End();
    }
};

struct UnkMapMenuController;

// The reference to the map menu.
struct UnkMinimapMenuRef {
    u8 pad_0x0[0x10];
    UnkMapMenuController* target;  // 0x10
};

// The map's viewport: the view at +0x178, whose member at +0x78 takes the map's colour.
struct UnkMinimapNodeViewport {
    struct View {
        u8 pad_0x0[0x78];
        void* color_target;  // 0x78
    };
    u8 pad_0x0[0x178];
    View* view;  // 0x178
};

// The object the minimap draws into and the layer it draws this time.
struct UnkMinimapPass_e9336c {
    UnkSceneObject* object;
    u8 pad_0x8[0x2c];
    u32 layer;  // 0x34
};

struct UnkMinimapManager_e9336c {
    u8 pad_0x0[0x60];
    UnkMinimapNodeData* data;  // 0x60
    void* map;                 // 0x68
    u8 pad_0x70[0x48];
    f32 opacity;  // 0xb8
    f32 zoom;     // 0xbc
    u8 pad_0xc0[0xc];
    bool fades;  // 0xcc
    u8 pad_0xcd[0x3b];
    u32 state;                      // 0x108
    base::global::CStrId scenario;  // 0x110
    u8 field_0x118[0xd63d30 - 0x118];  // the grid the boxes are marked on
    UnkMinimapRect view;  // 0xd63d30
    u8 pad_0xd63d40[0x10];
    UnkMinimapVec2 offset;  // 0xd63d50
    UnkMinimapRect bounds;  // 0xd63d58
    u8 pad_0xd63d68[0x10];
    UnkMinimapVec3 camera_pos;  // 0xd63d78
    u8 pad_0xd63d84[0xc];
    u8 closing_timer[0xb0];               // 0xd63d90
    u8 timer[0x100];                      // 0xd63e40: runs while the map menu is open
    UnkMinimapMenuRef* menu;              // 0xd63f40
    UnkSceneObject* camera;               // 0xd63f48
    UnkMinimapNodeViewport* viewport;     // 0xd63f50
    u8 pad_0xd63f58[0x40];
    UnkMinimapPass_e9336c pass;  // 0xd63f98
    u8 pad_0xd63fd0[0x1e8];
    bool reload;  // 0xd641b8
    u8 pad_0xd641b9[0x2];
    bool redraw;  // 0xd641bb
    u8 pad_0xd641bc[0x4];
    f32 fade;  // 0xd641c0
    u8 pad_0xd641c4[0x2];
    bool highlight;        // 0xd641c6
    bool shown_highlight;  // 0xd641c7: what the menu was last told
    u8 pad_0xd641c8[0x8];
    base::global::CStrId focus;   // 0xd641d0: the icon the map moves to next
    u32 focus_index;              // 0xd641d8
    u8 pad_0xd641dc[0x34];
    UnkKeyBuckets_b0200 records;  // 0xd64210
    u8 pad_0xd64220[0x80];
    UnkMinimapHistory history;  // 0xd642a0
    u8 pad_0xd642c8[0x28];
    base::global::CRntVector<base::global::CStrId> held_kinds;    // 0xd642f0
    base::global::CRntVector<UnkMinimapNodeItem*> pass_items[2];  // 0xd64318
    u8 pad_0xd64368[0x28];
    base::global::CRntVector<base::global::CStrId> node_ids;  // 0xd64390: the ids that have a node
    u8 pad_0xd643b8[0x28];
    bool area_changed;  // 0xd643e0
    u8 pad_0xd643e1[0x3];
    f32 alpha;  // 0xd643e4
    f32 scale;  // 0xd643e8
    u8 pad_0xd643ec[0x4];
    UnkMinimapPlaces places;  // 0xd643f0
    u8 pad_0xd64408[0x218];
    UnkTimedCurve fade_curve;  // 0xd64620
    u8 pad_0xd64670[0xd8];
    UnkMinimapVec2 menu_offset;          // 0xd64748: where the menu left the map
    f32 menu_zoom;                       // 0xd64750
    base::global::CStrId menu_scenario;  // 0xd64758
};
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, fades) == 0xcc, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, state) == 0x108, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, menu) == 0xd63f40, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, reload) == 0xd641b8, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, focus) == 0xd641d0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, node_ids) == 0xd64390, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, area_changed) == 0xd643e0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, fade_curve) == 0xd64620, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, menu_scenario) == 0xd64758, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, camera_pos) == 0xd63d78, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, history) == 0xd642a0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, timer) == 0xd63e40, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, records) == 0xd64210, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, held_kinds) == 0xd642f0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, pass) == 0xd63f98, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, pass_items) == 0xd64318, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, alpha) == 0xd643e4, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, places) == 0xd643f0, "layout");

// Starts one of an icon's animations.
void fn_7100eb7ff0(void* item, u32 animation, bool a, bool b);
void fn_7100eb7700(void* item, bool shown, bool a, u32 b);
void fn_7100e964fc(UnkMinimapOwner* self, const UnkMinimapItem* item, f32 depth);

// The node of an id, added when it is not there yet.
inline UnkMinimapIconNode* FindOrAddNode(UnkKeyBuckets_b0200* buckets, const base::global::CStrId* id) {
    if (buckets->count) {
        UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(id->data);
        u32 hash = object->hash_a ^ object->hash_b;
        u32 i = hash % buckets->capacity;
        if (i < buckets->count) {
            UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(buckets), i));
            for (; node; node = node->next)
                if (node->key == reinterpret_cast<UnkKeyObject_b0200*>(id->data))
                    return node;
        }
    }
    return reinterpret_cast<UnkMinimapIconNode*>(fn_7100eb39f0(buckets, id).node);
}

// An id's icon at an index, or null when the id has no node.
inline UnkMinimapNodeItem* FindItem(UnkKeyBuckets_b0200* buckets, const base::global::CStrId* id, const u32& index) {
    if (buckets->count) {
        UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(id->data);
        u32 hash = object->hash_a ^ object->hash_b;
        u32 i = hash % buckets->capacity;
        if (i < buckets->count) {
            const u32 at = index;
            UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(buckets), i));
            for (; node; node = node->next)
                if (node->key == reinterpret_cast<UnkKeyObject_b0200*>(id->data))
                    return node->Item(at);
        }
    }
    return nullptr;
}

inline bool ContainsKind(const base::global::CRntVector<base::global::CStrId>& kinds, const base::global::CStrId& kind) {
    const base::global::CStrId* it = kinds.data;
    for (u64 n = kinds.count; n != 0; --n, ++it)
        if (*it == kind)
            return true;
    return false;
}

inline void DrawNodeItem(UnkMinimapManager_e9336c* self, UnkMinimapNodeItem* item) {
    fn_7100e964fc(reinterpret_cast<UnkMinimapOwner*>(self), reinterpret_cast<UnkMinimapItem*>(item), 600.0f);
}
