// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): shows on the map what the world keeps for each
// scenario: the current area, the teleporters that cannot be used yet, the item sphere nearest to a kept point and
// the two item cubes. fn_7100b29ed0, which it calls, maps a point inside a rectangle onto a view's frame and into its
// local space, in units of the frame's size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/UnkSegment2D.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiPos.h"
#include "game/UnkMapNameId.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;

struct UnkMinimapOwner;
char* fn_7100e9b69c(char* p0);                                             // The world's marks, by scenario.
UnkMinimapRect fn_7100e984a4(UnkMinimapOwner* /* self */, const CStrId* id);  // A scenario's bounds.
UnkMapNameId fn_7100b23090(const CStrId& transport);  // The teleporter actor of a transport.
void fn_7100b2b538(char* p0, u32 p1);                 // Reserves an area list.

struct UnkMapRect_ovb0109 {
    f32 x0, y0, x1, y1;
};

// A frame's size: its width and height times its scale.
struct UnkMapFrame_ovb0109 {
    u8 pad_0x0[0x14];
    f32 width;    // 0x14
    f32 height;   // 0x18
    f32 scale_x;  // 0x1c
    f32 scale_y;  // 0x20
};

struct UnkMapView_ovb0109 {
    u8 pad_0x0[0x230];
    UnkGuiDisplayObject* frame;  // 0x230
};

static inline UnkMapFrame_ovb0109* Frame(UnkGuiDisplayObject* view) {
    return reinterpret_cast<UnkMapFrame_ovb0109*>(fn_71011cde14(reinterpret_cast<UnkMapView_ovb0109*>(view)->frame));
}

// A point of a scenario as a point of its view on the map.
UnkVec2Result fn_7100b29ed0(void* self, const UnkVec2Result& point, UnkGuiDisplayObject* view,
                            const UnkMapRect_ovb0109& rect);

// A mark the world keeps for a scenario: what it is and where.
struct UnkMapMark_lb27160 {
    CStrId name;
    UnkVec2Result position;

    UnkVec2Result Position() const { return position; }
};
static_assert(sizeof(UnkMapMark_lb27160) == 0x10, "UnkMapMark_lb27160 size");

struct UnkMapMarks_lb27160 {
    UnkMapMark_lb27160* data;
    u32 count;
    u8 pad_0xc[0x1c];

    UnkMapMark_lb27160* begin() { return data; }
    UnkMapMark_lb27160* end() { return data + count; }
};
static_assert(sizeof(UnkMapMarks_lb27160) == 0x28, "UnkMapMarks_lb27160 size");

using UnkWorldMarks_lb27160 = CRntSmallDictionary<CStrId, UnkMapMarks_lb27160>;

// A transport or an item sphere on the map: its id and the two objects that show it.
struct UnkMapEntry_lb27160 {
    CStrId id;
    UnkGuiDisplayObject* first;
    UnkGuiDisplayObject* second;

    UnkMapEntry_lb27160() : id("", true), first(nullptr), second(nullptr) {}
};
static_assert(sizeof(UnkMapEntry_lb27160) == 0x18, "UnkMapEntry_lb27160 size");

// An array of entries laid out as base::global::CRntVector, its reserve out of line.
struct UnkMapEntries_lb27160 {
    UnkMapEntry_lb27160* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100b2b538(reinterpret_cast<char*>(this), n); }

    // The entry at `index`, growing the list to hold it (CRntVector::GrowAt).
    UnkMapEntry_lb27160& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 grown = capacity;
            if (grown <= index && step != 0)
                grown = (index / step + 1) * step;
            Reserve(grown);
            u32 n = index + 1;
            Reserve(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkMapEntry_lb27160();
            count = n;
        }
        return data[index];
    }
};
static_assert(sizeof(UnkMapEntries_lb27160) == 0x28, "UnkMapEntries_lb27160 size");

// A region: its transports, its item spheres and its marker on the map.
struct UnkMapRegion_lb27160 {
    UnkMapEntries_lb27160 transports;  // 0x0
    UnkMapEntries_lb27160 spheres;     // 0x28
    UnkGuiDisplayObject* marker;       // 0x50
};
static_assert(sizeof(UnkMapRegion_lb27160) == 0x58, "UnkMapRegion_lb27160 size");

using UnkMapRegions_lb27160 = CRntSmallDictionary<CStrId, UnkMapRegion_lb27160>;

// Whether the regions have this key.
static inline bool Contains(UnkMapRegions_lb27160& regions, const CStrId& key) {
    return regions.Find(key) != regions.End();
}

struct UnkMapComposition_lb27160 {
    u8 pad_0x0[0x5b0];
    UnkMapRegions_lb27160 regions;  // 0x5b0
    u8 pad_0x5d8[0x5e8 - 0x5d8];
    UnkGuiDisplayObject* current;         // 0x5e8
    UnkGuiDisplayObject* current_marker;  // 0x5f0
    u8 pad_0x5f8[0x8];
    UnkGuiDisplayObject* item_cube_a;  // 0x600
    UnkGuiDisplayObject* item_cube_b;  // 0x608

    // The region of this scenario, or null.
    UnkMapRegion_lb27160* Region(CStrId scenario) {
        if (!Contains(regions, scenario))
            return nullptr;
        return regions.Find(scenario);
    }
};
static_assert(__builtin_offsetof(UnkMapComposition_lb27160, current) == 0x5e8, "UnkMapComposition_lb27160 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb27160, item_cube_b) == 0x608, "UnkMapComposition_lb27160 layout");

// Whether the id's text contains `str` (an empty id's does not); reading it counts a read of the id.
static inline bool NameHas(const CStrId& id, const char* str) {
    ++id.data->reads;
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&id.data->String(), str);
}

// The id's text, counted as read.
static inline const CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline const char* CStr(const CRntString& text) { return text.data ? text.data : ""; }

// The text of a string id, as a string of its own.
struct UnkMapIdText_lb27160 {
    u64 field_0x0[6];

    explicit UnkMapIdText_lb27160(const CStrId& id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(&id));
    }
    ~UnkMapIdText_lb27160() { CRntString_Destroy(Str()); }

    CRntString* Str() { return reinterpret_cast<CRntString*>(this); }
};
static_assert(sizeof(UnkMapIdText_lb27160) == sizeof(CRntString), "UnkMapIdText_lb27160 size");

// Plays an event of a display object's animation (vtable slot 0x1e8).
static inline void PlayEvent(UnkGuiDisplayObject* object, const char* event, bool flag) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object))[0x1e8 / 8](object, event, flag);
}

static inline UnkMinimapRect BoundsOf(char* world, CStrId scenario) {
    return fn_7100e984a4(reinterpret_cast<UnkMinimapOwner*>(world), &scenario);
}

static inline f32 Distance(const UnkGuiPos& a, const UnkVec2Result& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// Whether the teleporter of this transport has this name.
static inline bool IsTeleporter(const CStrId& transport, const CRntString& name) {
    return TextOf(reinterpret_cast<const CStrId&>(static_cast<const UnkMapNameId&>(fn_7100b23090(transport)))).key ==
           name.key;
}

// Shows the item sphere of the region nearest to `point`.
static inline void ShowNearestSphere(UnkMapRegion_lb27160* region, const UnkVec2Result& point) {
    u32 nearest = 0;
    f32 nearest_distance = __FLT_MAX__;
    for (u32 i = 0; i < region->spheres.count; ++i) {
        f32 distance = Distance(fn_71011f6240(&region->spheres.data[i].first->field_0x78, 2, 2), point);
        if (distance < nearest_distance) {
            nearest_distance = distance;
            nearest = i;
        }
    }
    UnkMapEntry_lb27160& sphere = region->spheres.GrowAt(nearest);
    CRntString event(TextOf(sphere.id));
    CRntString_AppendCString(&event, "_Show");
    if (sphere.first)
        PlayEvent(sphere.first, event.data, false);
    if (sphere.second)
        PlayEvent(sphere.second, event.data, false);
}

void fn_7100b27160(UnkGlobalMapComposition_b2b868* composition) {
    auto* self = reinterpret_cast<UnkMapComposition_lb27160*>(composition);
    char* world = static_cast<char*>(g_unk_7101d47310->field_0x2228);
    auto* marks = reinterpret_cast<UnkWorldMarks_lb27160*>(fn_7100e9b69c(world));
    for (u64 i = 0; i < marks->count; ++i) {
        CStrId scenario = marks->keys[i];
        UnkMapRegion_lb27160* region = self->Region(scenario);
        if (!region)
            continue;
        UnkMapMarks_lb27160& scenario_marks = marks->values[i];
        for (UnkMapMark_lb27160* mark = scenario_marks.begin(); mark != scenario_marks.end(); ++mark) {
            if (mark->name.data == g_unk_71727c8030.data) {
                self->current_marker = region->marker;
                fn_7100b26470(composition, self->current, true);
            } else if (NameHas(mark->name, "UsableTeleport")) {
                CRntString teleporter(CStr(TextOf(mark->name)));
                for (u64 j = 0; j < region->transports.count; ++j) {
                    UnkMapEntry_lb27160& transport = region->transports.data[j];
                    if (!IsTeleporter(transport.id, teleporter))
                        continue;
                    fn_71011cdc30(transport.first, true);
                    fn_71011cdc30(transport.second, true);
                    UnkMapIdText_lb27160 event(transport.id);
                    CRntString_AppendCString(event.Str(), "_Unavailable");
                    PlayEvent(region->marker, CStr(*event.Str()), false);
                }
            } else if (NameHas(mark->name, "ItemSphere")) {
                UnkMinimapRect bounds = BoundsOf(world, scenario);
                ShowNearestSphere(region, fn_7100b29ed0(self, mark->Position(), region->marker,
                                                        reinterpret_cast<const UnkMapRect_ovb0109&>(bounds)));
            } else if (NameHas(mark->name, "ItemCube")) {
                fn_71011cdc30(self->item_cube_a, true);
                PlayEvent(self->item_cube_a, "ItemCube_OpCamo_Show", false);
                fn_71011cdc30(self->item_cube_b, true);
                PlayEvent(self->item_cube_b, "ItemCube_OpCamo_Show", false);
            }
        }
    }
}

UnkVec2Result fn_7100b29ed0(void* self, const UnkVec2Result& point, UnkGuiDisplayObject* view,
                            const UnkMapRect_ovb0109& rect) {
    UnkVec2Result result(0.0f, 0.0f);
    if (!view)
        return result;
    f32 left = rect.x0;
    f32 top = rect.y0;
    f32 u = (point.x - left) / (rect.x1 - left);
    f32 v = (point.y - top) / (rect.y1 - top);
    u = u > 0.0f ? u : 0.0f;
    v = v > 0.0f ? v : 0.0f;
    UnkMapFrame_ovb0109* frame = Frame(view);
    UnkGuiPos origin = fn_71011f6240(reinterpret_cast<UnkGuiItemState*>(frame), 2, 3);
    f32 w = frame->width * frame->scale_x;
    f32 h = frame->height * frame->scale_y;
    UnkVec2Result local = fn_71011cf12c(view, UnkVec2Result(u * w + origin.x, origin.y - v * h));
    f32 x = local.x;
    f32 y = local.y;
    frame = Frame(view);
    result = UnkVec2Result(x / (frame->width * frame->scale_x), y / (frame->height * frame->scale_y));
    return result;
}
