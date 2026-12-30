// GUI::CMapMenuController's unit (tools/tu_map.py unit 1689): fn_7100b414f8 lays out the map
// menu's markers. Each marker of the current map (a record keyed by a string id) gets its widget
// (fn_7100b4190c), shown when the blackboard section of the current map says so, scaled with the
// map's zoom and placed at its position on the map, anchored on the side it points to.
// fn_7100b4190c returns the label kept for an id, or makes one (digital_big font, the marker kind's
// name and its gamma-corrected colour) and keeps it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkOneVector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBlackboard.h"
#include "game/CUsableComponent.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMapData.h"
#include "game/UnkMapMenuController.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU782.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;

// The GUI objects and their 2D values (as src/game_s7/UnkGuiS7.h names them).
using UnkGuiObj = UnkGuiDisplayObject;
using UnkVec2f = base::math::CVector2D;

void fn_71011cfdb8(UnkGuiObj* object, const UnkVec2f* scale);

// A marker: its box on the map (from its first to its second corner) and its name.
struct UnkMapMarker {
    f32 x0, y0;
    f32 x1, y1;
    CStrId name;
    u8 pad_0x18[0x68];
};
static_assert(sizeof(UnkMapMarker) == 0x80, "UnkMapMarker layout");

// The markers of a map: a counted resource holding the records and their keys.
struct UnkMapMarkers : base::core::CAsset {
    u8 pad_0x58[0x6250];
    UnkMapMarker* values;
    CStrId* keys;
    u32 count;
};
static_assert(__builtin_offsetof(UnkMapMarkers, values) == 0x62a8, "UnkMapMarkers layout");

// A key and its record, destroyed out of line (fn_7100b47fb0, src/game_aca57c/fn_7100e4ed10.cpp,
// which sees the pair as UnkIdsArraysRecord).
struct UnkIdsArraysRecord;
struct UnkMapMarkerEntry {
    CStrId key;
    UnkMapMarker marker;
};

// An iterator over the markers (as base::UnkIterValue): it refers to a key and its record
// (state 2) or holds a copy (state 1).
struct UnkMapMarkerIter {
    union {
        UnkMapMarkerEntry value;
        struct {
            CStrId* index;
            UnkMapMarker* element;
        } ref;
    };
    s32 state;

    UnkMapMarkerIter(CStrId* index, UnkMapMarker* element) {
        state = 2;
        ref.index = index;
        ref.element = element;
    }
    ~UnkMapMarkerIter() {
        if (state == 2) {
        } else if (state == 1) {
            fn_7100b47fb0(reinterpret_cast<UnkIdsArraysRecord*>(&value));
        } else {
            return;
        }
        state = 0;
    }
    CStrId& Index() { return state == 2 ? *ref.index : value.key; }
    UnkMapMarker& Element() { return state == 2 ? *ref.element : value.marker; }
    void operator++() {
        ++ref.index;
        ++ref.element;
    }
};

// A reference to a counted resource for the length of a scope.
template <class T>
struct UnkCountedRef {
    T* ptr;

    explicit UnkCountedRef(T* p) : ptr(p) { ++ptr->ref_count; }
    ~UnkCountedRef() {
        if (--ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

static_assert(__builtin_offsetof(UnkMapData, bounds) == 0xd63d30, "UnkMapData layout");

bool fn_7100e94214();

// The widget of the marker under `key`.
UnkGuiObj* fn_7100b4190c(UnkMapMenuController* self, const CStrId* key, CStrId name);
// The blackboard property name of a marker: fn_71004f1748 builds it in place, as it builds the
// registry tables' values (base/reflection/UnkReflStatics.h), from an owner and the marker's key:
// 16 bytes, the name's string first, then the owner (declared in game/UnkTU782.h).

// Lays out the markers of the current map.
// NON_MATCHING(minor): registers: the marker iterator's key and element pointers are in x9 and x8, in the original in x8 and x9.
void fn_7100b414f8(UnkMapMenuController* self) {
    UnkMapData* map = fn_7100e8d8b0();
    if (fn_7100e94214())
        return;
    UnkMapMarkers* markers = map->markers;
    if (!markers)
        return;
    UnkCountedRef<UnkMapMarkers> hold(markers);
    UnkGameManager* gm = g_unk_7101d47310;
    CStrId section = fn_7100dfbda4(gm, map->field_0x110);
    f32 width = map->bounds[2] - map->bounds[0];
    f32 height = map->bounds[3] - map->bounds[1];
    for (UnkMapMarkerIter it(markers->keys, markers->values); it.ref.index != markers->keys + markers->count; ++it) {
        CStrId* key = &it.Index();
        UnkMapMarker* m = &it.Element();
        UnkGuiObj* widget = fn_7100b4190c(self, key, m->name);
        bool shown = false;
        {
            alignas(8) u8 property[sizeof(base::reflection::PropertyBlackboardIds::Value)];
            fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(property),
                          reinterpret_cast<base::reflection::UnkReflRegistryItem*>(g_unk_7172753148), *key);
            CStrId* name = reinterpret_cast<CStrId*>(property);
            if (CBlackboard::CSection* s = fn_7101047270(&gm->field_0x968, section))
                fn_710006d11c(s, name, &shown);
            name->~CStrId();
        }
        bool visible;
        if (shown) {
            bool hidden = false;
            if (self->field_0x238 && self->field_0x238->field_0x10)
                hidden = self->field_0x238->field_0x10->field_0xb4;
            visible = !hidden;
        } else {
            visible = false;
        }
        fn_71011cdc30(widget, visible);
        f32 x;
        f32 y;
        u32 h;
        u32 v;
        f32 dy = m->y1 - m->y0;
        UnkVec2f value;  // the scale, then the position
        if (dy == 0.0f) {
            v = 3;
            if (m->x1 - m->x0 > 0.0f) {
                h = 3;
                x = m->x1;
                y = m->y1 + 200.0f;
            } else {
                h = 2;
                x = m->x1;
                y = m->y1 + 200.0f;
            }
        } else {
            if (dy > 0.0f) {
                v = 3;
                x = m->x1;
                y = m->y1 + 200.0f;
            } else {
                v = 2;
                x = m->x1;
                y = m->y1 - 200.0f;
            }
            h = 1;
        }
        fn_71011d0088(widget, 1);
        f32 scale = 2.6f / map->zoom;
        if (scale <= 0.33f) {
            value = UnkVec2f{0.33f, 0.33f};
        } else if (scale > 5.5f) {
            value = UnkVec2f{5.5f, 5.5f};
        } else {
            value = UnkVec2f{scale, scale};
        }
        fn_71011cfdb8(widget, &value);
        f32 u = (x - map->bounds[0]) / width;
        f32 w = (y - map->bounds[1]) / height;
        u32 anchor;
        if (h == 1) {
            u = u + -0.5f;
            anchor = 1;
        } else if (h == 3) {
            u = 1.0f - u;
            anchor = 2;
        } else {
            anchor = 0;
        }
        fn_71011ed018(static_cast<UnkGuiLabel*>(widget), anchor);
        w = v == 2 ? 1.0f - w : w;
        fn_71011ed084(widget, (v != 2) << 1);
        value.x = u;
        value.y = w;
        fn_71011cde64(widget, &value, h, v);
        fn_71011cd5a0(widget);
    }
}

struct UnkStruct_71011ebdb4;
struct UnkDisplayObject_l1d93e4;

struct UnkLabelMap_lb4190c;
void fn_7100b487e4(UnkLabelMap_lb4190c* self, u32 capacity);

// Labels by id: the labels and their ids side by side.
struct UnkLabelMap_lb4190c {
    UnkGuiDisplayObject** values;  // 0x0
    CStrId* keys;                  // 0x8
    u32 count;                     // 0x10
    u32 capacity;                  // 0x14
    u32 step;                      // 0x18

    UnkGuiDisplayObject** Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i].data == key.data)
                return &values[i];
        }
        return &values[count];
    }

    UnkGuiDisplayObject*& Add(const CStrId& key, UnkGuiDisplayObject* value) {
        if (count == capacity)
            fn_7100b487e4(this, step + count);
        new (&keys[count]) CStrId(key);
        values[count] = value;
        u32 n = ++count;
        UnkGuiDisplayObject** end = &values[n];
        return n ? end[-1] : values[0];
    }
};

struct UnkMapMenuController_lb4190c {
    u8 pad_0x0[0x398];
    UnkLabelMap_lb4190c labels;  // 0x398
};

struct UnkColor4_lb4190c {
    f32 r, g, b, a;
};

static inline const base::math::CVector3D* MarkerColors_lb4190c() {
    return reinterpret_cast<const base::math::CVector3D*>(&g_tunable_minimap_manager);
}

// The colour of a marker kind: one of nine kinds picks its entry of the table.
static inline const base::math::CVector3D* MarkerColor_lb4190c(const CStrId& kind) {
    const void* type = kind.data;
    if (type == g_unk_71727c7fe8.data)
        return &MarkerColors_lb4190c()[46];
    if (type == g_unk_71727c7ff0.data)
        return &MarkerColors_lb4190c()[47];
    if (type == g_unk_71727c7ff8.data)
        return &MarkerColors_lb4190c()[48];
    if (type == g_unk_71727c8000.data)
        return &MarkerColors_lb4190c()[49];
    if (type == g_unk_71727c8008.data)
        return &MarkerColors_lb4190c()[50];
    if (type == g_unk_71727c8010.data)
        return &MarkerColors_lb4190c()[51];
    if (type == g_unk_71727c8018.data)
        return &MarkerColors_lb4190c()[52];
    if (type == g_unk_71727c8020.data)
        return &MarkerColors_lb4190c()[53];
    return type == g_unk_71727c8028.data ? &MarkerColors_lb4190c()[54] : &g_vector3d_one;
}

// The name shown for a marker kind; an unknown kind shows itself.
static inline const StrIdBase& MarkerName_lb4190c(const CStrId& kind) {
    if (kind.data == g_unk_71727c7fe8.data)
        return g_unk_7172763cc8;
    if (kind.data == g_unk_71727c7ff0.data)
        return g_unk_7172763cd0;
    if (kind.data == g_unk_71727c7ff8.data)
        return g_unk_7172763cd8;
    if (kind.data == g_unk_71727c8000.data)
        return g_unk_7172763ce0;
    if (kind.data == g_unk_71727c8008.data)
        return g_unk_7172763ce8;
    if (kind.data == g_unk_71727c8010.data)
        return g_unk_7172763cf0;
    if (kind.data == g_unk_71727c8018.data)
        return g_unk_7172763cf8;
    if (kind.data == g_unk_71727c8020.data)
        return g_unk_7172763d00;
    if (kind.data == g_unk_71727c8028.data)
        return g_unk_7172763d08;
    if (kind.data == &g_string_pool->empty)
        return CStrId::Empty();
    return kind;
}

// Makes the label for an id and keeps it; returns its slot.
static inline UnkGuiDisplayObject*& Create_lb4190c(UnkMapMenuController_lb4190c* self, const CStrId* id,
                                                   const CStrId* kind) {
    const base::math::CVector3D* color = MarkerColor_lb4190c(*kind);
    f32 r = color->x;
    f32 g = color->y;
    f32 b = color->z;
    f32 gamma_r = powf(r, 1.0f / 2.2f);
    f32 gamma_g = powf(g, 1.0f / 2.2f);
    f32 gamma_b = powf(b, 1.0f / 2.2f);
    UnkColor4_lb4190c gamma = {gamma_r, gamma_g, gamma_b, 1.0f};

    UnkGuiRoot* root = g_unk_717271e8f8;
    auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    if (label) {
        label->vf_0x18();
        auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(label);
        v->name = *id;
        if (!v->field_0x187 &&
            (v->field_0x188 || v->field_0x184 ||
             (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
            fn_71011b5598(root, label);
    }
    fn_71011cde44(label, 2);
    {
        CStrId font("digital_big", true);
        CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
    }
    const StrIdBase& name = MarkerName_lb4190c(*kind);
    ++name.data->reads;
    fn_71011ec424(label, name.data->string);
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(label), reinterpret_cast<const unk_gui::UnkColor&>(gamma), 1);
    fn_71011cd5a0(label);
    fn_71011d93e4(reinterpret_cast<UnkDisplayObject_l1d93e4*>(self), reinterpret_cast<UnkDisplayObject_l1d93e4*>(label));
    return self->labels.Add(*id, label);
}

UnkGuiObj* fn_7100b4190c(UnkMapMenuController* self, const CStrId* key, CStrId name) {
    UnkMapMenuController_lb4190c* menu = reinterpret_cast<UnkMapMenuController_lb4190c*>(self);
    UnkGuiDisplayObject** found = menu->labels.Find(*key);
    if (found == &menu->labels.values[menu->labels.count])
        found = &Create_lb4190c(menu, key, &name);
    return *found;
}
