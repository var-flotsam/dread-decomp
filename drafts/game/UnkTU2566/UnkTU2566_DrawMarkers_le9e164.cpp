// Unit 2566 (minimap manager): draws one layer of the scenario's markers (central units, bosses, usables, items,
// props): reads each marker's state from the blackboard section, places its icon and the two around it, and
// records the ones seen in the visit history.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBlackboard.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CGrapplePointComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/CMultiLockOnBlockComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CPickableItemComponent.h"
#include "game/CSpawnGroupComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU39.h"
#include "game/UnkTU782.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;

extern UnkProperty g_unk_717272e168;  // "Pos"
extern CStrId g_unk_71727c8060;
extern CStrId g_unk_71727c8068;
extern CStrId g_unk_71727c8070;
extern CStrId g_unk_71727c8388;
extern CStrId g_unk_71727c83b8;
extern CStrId g_unk_71727c83d0;
extern base::global::StrIdBase g_unk_71727c4660;  // "SG_Scorpius"
extern CStrId g_unk_71729cdae0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71729cdae8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71729cdaf0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71729cdaf8 __attribute__((visibility("hidden")));

struct UnkMinimapItem;
struct UnkMinimapItem_eb8654;
struct UnkMinimapView_le98768;
struct UnkArea_le98768;
struct UnkIdOwner_e94724;
bool fn_7100e79c64(UnkMinimapView_le98768* self, const UnkArea_le98768* area, void* arg, f32 scale);
void fn_7100e964fc(UnkMinimapOwner* self, const UnkMinimapItem* item, f32 depth);
void fn_7100eb8654(UnkMinimapItem_eb8654* item);
void* fn_7100e94724(UnkIdOwner_e94724* self, const CStrId* key, s32 mode);
bool fn_71008ac458(char* self, const base::UnkStrIdMember* key, void* out);

struct UnkMinimapManager_le9e164;
struct UnkMapItem_le9e164;
// Makes the outline of an item, in the colour of an open one or a closed one.
void fn_7100e9dc0c(UnkMinimapManager_le9e164* self, UnkMapItem_le9e164* outline, const UnkMapItem_le9e164* item,
                   bool open);
// Shows or hides an item, at once or over time.
void fn_7100eb7700(UnkMapItem_le9e164* item, bool shown, bool instant, bool field_0x3);
// Starts an animation of an item.
void fn_7100eb7ff0(UnkMapItem_le9e164* item, u32 animation, bool field_0x2, bool field_0x3);

// A point, copied word by word.
struct UnkMapPoint_le9e164 {
    f32 x;
    f32 y;

    UnkMapPoint_le9e164(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkMapPoint_le9e164(const UnkMapPoint_le9e164& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
    }
    UnkMapPoint_le9e164& operator=(const UnkMapPoint_le9e164& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }
};

// An icon's definition: its id, the id of the icon shown when the marker is locked, and whether it is drawn
// before it is seen.
struct UnkMapIcon_le9e164 {
    CStrId id;
    u8 pad_0x8[0x8];
    CStrId locked_id;  // 0x10
    u8 pad_0x18[0x9a];
    bool field_0xb2;
    u8 pad_0xb3[0x15];
};
static_assert(sizeof(UnkMapIcon_le9e164) == 0xc8, "UnkMapIcon_le9e164 layout");

// A keyed array: values, their string-id keys and the count.
template <class T>
struct UnkMapTable_le9e164 {
    T* values;
    CStrId* keys;
    u32 count;

    T* End() { return &values[count]; }
    T* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
    T* FindOrNull(const CStrId& key) {
        T* value = Find(key);
        return value == End() ? nullptr : value;
    }
};

struct UnkMapDef_le9e164 {
    u8 pad_0x0[0xa8];
    UnkMapTable_le9e164<UnkMapIcon_le9e164> icons;  // 0xa8
};

struct UnkMapData_le9e164 {
    u8 pad_0x0[0x62f8];
    UnkMapTable_le9e164<CStrId> item_ids;  // 0x62f8
};

// An item of the map (as src/game/CMinimapManager.cpp draws it): an icon at a position with its box.
struct UnkMapItem_le9e164 {
    UnkMapIcon_le9e164* icon;
    UnkMapPoint_le9e164 pos;  // 0x8
    UnkMinimapRect box;       // 0x10
    UnkMinimapVec3 color;     // 0x20
    u8 pad_0x2c[0x4];
    f32 size;  // 0x30
    bool field_0x34;
    bool flipped;  // 0x35
    u8 pad_0x36[0x578 - 0x36];

    // Moves the item and its box, unless it is already there.
    void SetPosition(UnkMapPoint_le9e164 p) {
        const f32& margin = g_unk_7101647774;
        if (pos.x - margin > p.x || margin + pos.x < p.x || pos.y - margin > p.y || margin + pos.y < p.y) {
            f32 dx = p.x - pos.x;
            f32 dy = p.y - pos.y;
            box.min_x += dx;
            box.min_y += dy;
            box.max_x += dx;
            box.max_y += dy;
            pos = p;
        }
    }
};
static_assert(sizeof(UnkMapItem_le9e164) == 0x578, "UnkMapItem_le9e164 layout");

// A marker's record: its items (the icon, one more, the ring and the outline), built up to `count` so far, and
// the id of its state.
struct UnkMapRecord_le9e164 {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkMapItem_le9e164)];  // 0x4
    CStrId state_id;                                         // 0x15e8

    UnkMapItem_le9e164* data() { return reinterpret_cast<UnkMapItem_le9e164*>(storage); }

    // The item at `index`, built first with those before it.
    UnkMapItem_le9e164& At(u32 index) {
        u32 size = index + 1;
        if (size > count) {
            for (u32 i = count; i < size; ++i)
                fn_7100eb7680(&data()[i]);
            count = size;
        }
        return data()[index];
    }
    void SetPosition(const UnkMapPoint_le9e164& p) {
        for (UnkMapItem_le9e164 *it = data(), *end = it + count; it != end; ++it)
            it->SetPosition(p);
    }
};
static_assert(__builtin_offsetof(UnkMapRecord_le9e164, state_id) == 0x15e8, "layout");

struct UnkMapName_le9e164 {
    u8 pad_0x0[0x30];
    u32 hash_a;  // 0x30
    u32 hash_b;  // 0x34
};

struct UnkMapNode_le9e164 {
    void* key;
    UnkMapRecord_le9e164 record;  // 0x8
    UnkMapNode_le9e164* next;     // 0x15f8
};
static_assert(__builtin_offsetof(UnkMapNode_le9e164, next) == 0x15f8, "layout");

// The records by the marker's name.
struct UnkMapRecords_le9e164 {
    void* buckets;
    u32 count;
    u32 modulus;

    // The record of the marker an iterator is at, or null.
    template <class Iter>
    UnkMapRecord_le9e164* Find(Iter& it) {
        if (count) {
            const CStrId& id = it.Index();
            const UnkMapName_le9e164* name = reinterpret_cast<const UnkMapName_le9e164*>(id.data);
            u32 bucket = (name->hash_a ^ name->hash_b) % modulus;
            if (bucket < count) {
                UnkMapNode_le9e164* node = *reinterpret_cast<UnkMapNode_le9e164**>(
                    fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(this), bucket));
                for (; node; node = node->next)
                    if (node->key == id.data)
                        return &node->record;
            }
        }
        return nullptr;
    }
};

// A marker of the map: where it is, its box and its icon kind.
struct UnkMapMarker_le9e164 {
    UnkMapPoint_le9e164 pos;
    UnkMinimapRect box;  // 0x8
    CStrId kind;         // 0x18
    bool field_0x20;
    bool flipped;  // 0x21
    u8 pad_0x22[0x6];
};
static_assert(sizeof(UnkMapMarker_le9e164) == 0x28, "UnkMapMarker_le9e164 layout");

// An iterator over a layer's markers: the one it stands at, by reference.
struct UnkMapMarkerIter_le9e164 {
    base::UnkIterValue<UnkMapMarker_le9e164, CStrId> current;

    UnkMapMarkerIter_le9e164(const CStrId* key, UnkMapMarker_le9e164* marker) { current.SetRef(key, marker); }

    CStrId& Index() { return current.Index(); }
    UnkMapMarker_le9e164& Element() { return current.Element(); }
    UnkMapMarkerIter_le9e164& operator++() {
        ++current.ref.index;
        ++current.ref.element;
        return *this;
    }
    bool operator!=(const UnkMapMarkerIter_le9e164& other) const { return current.ref.index != other.current.ref.index; }
};

struct UnkMapLayer_le9e164 {
    UnkMapMarker_le9e164* values;
    CStrId* keys;
    u32 count;

    UnkMapMarkerIter_le9e164 begin() { return UnkMapMarkerIter_le9e164(keys, values); }
    UnkMapMarkerIter_le9e164 end() { return UnkMapMarkerIter_le9e164(keys + count, values + count); }
};

// A string id that can also be moved from.
struct UnkMovableStrId_le9e164 : base::global::StrIdBase {
    UnkMovableStrId_le9e164(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkMovableStrId_le9e164(UnkMovableStrId_le9e164&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkMovableStrId_le9e164() {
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

// A marker seen: its kind and where it is.
struct UnkMapVisit_le9e164 {
    UnkMovableStrId_le9e164 id;
    UnkMapPoint_le9e164 pos;

    UnkMapVisit_le9e164(const CStrId& id_, const UnkMapPoint_le9e164& pos_) : id(id_), pos(pos_) {}
    UnkMapVisit_le9e164(UnkMapVisit_le9e164&& other)
        : id(static_cast<UnkMovableStrId_le9e164&&>(other.id)), pos(other.pos) {}
};

struct UnkMapVisits_le9e164 {
    UnkMapVisit_le9e164* data;
    u32 count;
    u32 capacity;
    u32 step;
    u32 field_0x14;
    u32 flags;  // 0x18
    base::IAllocator* allocator;

    void PushBack(UnkMapVisit_le9e164&& value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
            for (;;) {
            }
        fn_7100b48af4(reinterpret_cast<UnkIdValuesArray*>(this), new_capacity);
        new (&data[count]) UnkMapVisit_le9e164(static_cast<UnkMapVisit_le9e164&&>(value));
        ++count;
    }
};
static_assert(sizeof(UnkMapVisits_le9e164) == 0x28, "UnkMapVisits_le9e164 layout");

// The minimap's tunable: the colours of the markers.
struct UnkMinimapTunable_le9e164 {
    u8 pad_0x0[0x114];
    UnkMinimapVec3 boss_color;  // 0x114
    u8 pad_0x120[0x6c];
    UnkMinimapVec3 ring_color;  // 0x18c
};

struct UnkMinimapManager_le9e164 {
    u8 pad_0x0[0x59];
    bool instant;  // 0x59
    u8 pad_0x5a[0x6];
    UnkMapDef_le9e164* def;   // 0x60
    UnkMapData_le9e164* map;  // 0x68
    u8 pad_0x70[0xa0];
    CStrId scenario;  // 0x110
    u8 areas[0xd63d30 - 0x118];
    UnkMinimapRect view;  // 0xd63d30
    u8 pad_0xd63d40[0x2a];
    bool field_0xd63d6a;
    u8 pad_0xd63d6b[0xd5];
    u8 timer[0xd64210 - 0xd63e40];  // 0xd63e40
    UnkMapRecords_le9e164 records;  // 0xd64210
    u8 pad_0xd64220[0x80];
    UnkMapTable_le9e164<UnkMapVisits_le9e164> history;  // 0xd642a0
    u8 pad_0xd642b8[0x38];
    CRntVector<CStrId> outlined_kinds;               // 0xd642f0
    CRntVector<UnkMapItem_le9e164*> pass_items[2];  // 0xd64318
};
static_assert(__builtin_offsetof(UnkMinimapManager_le9e164, view) == 0xd63d30, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le9e164, records) == 0xd64210, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le9e164, history) == 0xd642a0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le9e164, pass_items) == 0xd64318, "layout");

struct UnkFrameTimer_le9e164 {
    u8 pad_0x0[0x2c];
    f32 time;
};

struct UnkSetFlagDef_b0200 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};

static inline UnkSubId_7100fc4b34 SubId(UnkSetFlagDef_b0200& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// The id a marker's property is stored under in the section.
struct UnkMarkerPropertyId_le9e164 {
    alignas(8) u8 storage[sizeof(base::reflection::PropertyBlackboardIds::Value)];

    UnkMarkerPropertyId_le9e164(UnkProperty& property, const CStrId& marker) {
        fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(storage),
                      reinterpret_cast<base::reflection::UnkReflRegistryItem*>(&property), marker);
    }
    ~UnkMarkerPropertyId_le9e164() { Id()->~CStrId(); }
    CStrId* Id() { return reinterpret_cast<CStrId*>(storage); }
    const base::UnkStrIdMember* Key() { return reinterpret_cast<const base::UnkStrIdMember*>(storage); }
};

// Whether the flag stored under `id` in the section is there and set; it is left in `value`.
inline bool ReadsTrue_le9e164(CBlackboard::CSection* section, const CStrId& id, bool* value) {
    return fn_710006d11c(section, &id, value) && *value;
}

// The id of a marker's state: `id` when it is on, else the empty one.
inline const CStrId& StateId_le9e164(bool on, const CStrId& id) {
    return on ? id : base::global::CStrId::Empty();
}

static inline bool Contains_le9e164(const CRntVector<CStrId>& ids, const CStrId& id) {
    const CStrId* it = ids.data;
    for (u64 n = ids.count; n != 0; --n, ++it)
        if (it->data == id.data)
            return true;
    return false;
}

static inline bool Overlaps_le9e164(const UnkMinimapRect& a, const UnkMinimapRect& b) {
    return a.max_x >= b.min_x && a.min_x <= b.max_x && a.max_y >= b.min_y && a.min_y <= b.max_y;
}

// Whether a usable's kind is one of the stations, whose box is drawn lower.
static inline bool IsStation_le9e164(const CStrId& kind) {
    return g_unk_71727c82d8 == kind || g_unk_71727c82e0 == kind || g_unk_71727c82e8 == kind ||
           g_unk_71727c82f0 == kind || g_unk_71727c82f8 == kind || g_unk_71727c8300 == kind ||
           g_unk_71727c8308 == kind || g_unk_71727c8310 == kind;
}

void fn_7100e9e164(UnkMinimapManager_le9e164* self, void* layer_, u32 layer_kind) {
    UnkMapLayer_le9e164* layer = static_cast<UnkMapLayer_le9e164*>(layer_);
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100dfbda4(manager, self->scenario);
    CBlackboard::CSection* section = fn_7101047484(blackboard, section_id);
    UnkIngameMenuHud* hud = fn_7100deac84(g_unk_7101d47310)->field_0x2d0;
    const bool paused = hud && hud->field_0x236;
    const bool instant = fn_710002fb70(self->timer) || self->instant;
    const f32 time = reinterpret_cast<const UnkFrameTimer_le9e164*>(g_unk_7101d47328)->time;
    const UnkMinimapTunable_le9e164& tunable = reinterpret_cast<const UnkMinimapTunable_le9e164&>(g_tunable_minimap_manager);
    const UnkMinimapVec3& one = reinterpret_cast<const UnkMinimapVec3&>(g_vector3d_one);
    const UnkMinimapVec3& zero = reinterpret_cast<const UnkMinimapVec3&>(g_unk_710164779c);

    for (UnkMapMarkerIter_le9e164 it = layer->begin(); it != layer->end(); ++it) {
        UnkMapMarker_le9e164& marker = it.Element();
        UnkMapIcon_le9e164* icon = self->def->icons.FindOrNull(marker.kind);
        if (!icon)
            continue;

        UnkMinimapRect area = marker.box;
        UnkMapItem_le9e164* old_item = nullptr;
        bool drawn_before = false;
        if (UnkMapRecord_le9e164* old_record = self->records.Find(it)) {
            old_item = &old_record->At(0);
            area = old_item->box;
            drawn_before = true;
        }
        f32 seen_time = 0.0f;
        const bool in_area = fn_7100e79c64(reinterpret_cast<UnkMinimapView_le98768*>(self->areas),
                                           reinterpret_cast<const UnkArea_le98768*>(&area), &seen_time, 0.5f);
        bool seen = false;
        bool visible = true;
        if (!in_area) {
            if (section) {
                UnkSubId_7100fc4b34 key = SubId(g_unk_71727c9968, it.Index());
                fn_710006d11c(section, &key.id, &seen);
            }
            visible = seen;
        }
        if (!icon->field_0xb2 && (!visible || !Overlaps_le9e164(area, self->view))) {
            if (drawn_before)
                fn_7100eb7700(old_item, false, true, false);
            continue;
        }

        const bool at_once = instant || time - seen_time > 1.0f;
        UnkMapRecord_le9e164* record = static_cast<UnkMapRecord_le9e164*>(
            fn_7100e94724(reinterpret_cast<UnkIdOwner_e94724*>(self), &it.Index(), layer_kind));
        UnkMapItem_le9e164& item = record->At(0);
        UnkMapItem_le9e164& ring = record->At(2);
        UnkMapItem_le9e164& outline = record->At(3);
        record->SetPosition(marker.pos);

        UnkMinimapRect box = marker.box;
        if (layer_kind == 6 && IsStation_le9e164(marker.kind))
            box.max_y -= 200.0f;
        item.box = box;
        item.field_0x34 = marker.field_0x20;
        item.flipped = marker.flipped;
        ring.box = box;
        outline.box = box;

        bool hidden = false;
        bool active = false;
        bool locked = false;
        bool ringed = false;
        CStrId ring_id = g_unk_71727c8068;
        u32 ring_animation = 5;
        switch (layer_kind) {
        case 2: {
            s32 state = 0;
            if (section)
                fn_7100395a30(section, UnkMarkerPropertyId_le9e164(g_unk_71727141f8, it.Index()).Id(), &state);
            const bool gone = static_cast<u32>(state) > 4;
            active = gone;
            visible = gone ? in_area : visible;
            item.color = gone ? zero : one;
            record->state_id = StateId_le9e164(gone, g_unk_71729cdae0);
            break;
        }
        case 3: {
            bool enabled = true;
            if (section)
                fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_7172a065e0, it.Index()).Id(), &enabled);
            active = !enabled;
            const UnkMinimapVec3 color = enabled ? tunable.boss_color : tunable.boss_color * 0.3f;
            locked = active;
            item.color = color;
            bool discovered = false;
            visible = section &&
                      ReadsTrue_le9e164(section,
                                        SubId(reinterpret_cast<UnkSetFlagDef_b0200&>(g_unk_7172759848), it.Index()).id,
                                        &discovered);
            break;
        }
        case 5:
            if (section)
                fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_7172732320, it.Index()).Id(), &active);
            record->state_id = active ? g_unk_71729cdaf0 : base::global::CStrId::Empty();
            break;
        case 6:
            if (section)
                fn_710006d11c(
                    section,
                    UnkMarkerPropertyId_le9e164(reinterpret_cast<UnkProperty&>(g_unk_7172753170), it.Index()).Id(),
                    &active);
            record->state_id = active ? g_unk_71729cdaf8 : base::global::CStrId::Empty();
            if (paused && (marker.kind == g_unk_71727c8260 || marker.kind == g_unk_71727c8250 ||
                           marker.kind == g_unk_71727c8258)) {
                active = true;
                item.color = one;
            }
            break;
        case 7: {
            bool collected = false;
            if (section) {
                if (fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_717273fe30, it.Index()).Id(), &collected))
                    active = collected;
            }
            bool enabled = false;
            if (section) {
                if (fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_717273fe08, it.Index()).Id(), &enabled))
                    hidden = !enabled;
            }
            if (collected) {
                UnkMapTable_le9e164<CStrId>& item_ids = self->map->item_ids;
                CStrId* id = item_ids.Find(it.Index());
                if (id != item_ids.End()) {
                    record->state_id = *id;
                    locked = true;
                } else {
                    record->state_id = g_unk_71729cdae8;
                }
            }
            if (marker.kind == g_unk_71727c8318) {
                if (!collected)
                    fn_7100eb7ff0(&item, 3, true, false);
                ringed = !collected;
            } else if (marker.kind == g_unk_71727c8320) {
                if (it.Index().data->string.key == 0x7aabf8d87f9b25c5) {
                    s32 defeated = 0;
                    const CStrId& name = GameManagerIdTable().field_0x1150;
                    CGameBBPropID& id = ItemQualifiedId(g_unk_71727593f8);
                    if (id.id.data == &g_string_pool->empty)
                        fn_7100ae9a10(&id, ItemSource(g_unk_71727593f8), base::global::CStrId::Empty());
                    if (CBlackboard::CSection* s = fn_7101047270(blackboard, name))
                        fn_7100395a30(s, &id.id, &defeated);
                    visible = defeated > 1;
                    if (section) {
                        UnkSubId_7100fc4b34 key = SubId(reinterpret_cast<UnkSetFlagDef_b0200&>(g_unk_7172759848),
                                                        static_cast<const CStrId&>(g_unk_71727c4660));
                        fn_710006d11c(section, &key.id, &hidden);
                    }
                }
                if (!collected)
                    fn_7100eb7ff0(&item, 4, true, false);
                ringed = !collected;
            }
            break;
        }
        case 8:
            if (marker.kind == g_unk_71727c83a0 || marker.kind == g_unk_71727c8398) {
                CVector2D pos = {};
                if (section) {
                    if (fn_71008ac458(reinterpret_cast<char*>(section),
                                      UnkMarkerPropertyId_le9e164(g_unk_717272e168, it.Index()).Key(), &pos)) {
                        record->SetPosition(UnkMapPoint_le9e164(pos.x, pos.y - 200.0f));
                        active = true;
                    }
                }
                record->state_id = active ? g_unk_71729cdaf8 : base::global::CStrId::Empty();
            } else if (marker.kind == g_unk_71727c8358 || marker.kind == g_unk_71727c8360) {
                bool used = false;
                if (section &&
                    ReadsTrue_le9e164(section, *UnkMarkerPropertyId_le9e164(g_unk_71727235d0, it.Index()).Id(), &used))
                    active = true;
                record->state_id = active ? g_unk_71729cdaf8 : base::global::CStrId::Empty();
                CVector2D offset = {};
                bool moved = false;
                if (section) {
                    UnkSubId_7100fc4b34 key =
                        SubId(reinterpret_cast<UnkSetFlagDef_b0200&>(g_unk_717273e258), it.Index());
                    moved = fn_71008ac458(reinterpret_cast<char*>(section),
                                          reinterpret_cast<const base::UnkStrIdMember*>(&key), &offset);
                }
                if (moved)
                    record->SetPosition(UnkMapPoint_le9e164(item.pos.x + offset.x, item.pos.y + offset.y));
            } else if (marker.kind == g_unk_71727c8368 || marker.kind == g_unk_71727c8370) {
                if (section)
                    fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_71727235d0, it.Index()).Id(), &active);
                record->state_id = active ? g_unk_71729cdaf0 : base::global::CStrId::Empty();
            } else if (marker.kind == g_unk_71727c83a8) {
                if (section)
                    fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_717272b638, it.Index()).Id(), &active);
                record->state_id = active ? g_unk_71729cdaf0 : base::global::CStrId::Empty();
            } else if (marker.kind == g_unk_71727c83c8) {
                if (section)
                    fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_717272c420, it.Index()).Id(), &active);
                record->state_id = active ? g_unk_71729cdaf8 : base::global::CStrId::Empty();
            } else if (marker.kind == g_unk_71727c8388) {
                hidden = self->field_0xd63d6a;
            } else if (marker.kind == g_unk_71727c83d0) {
                bool enabled = true;
                hidden = section &&
                         !fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_7172a065e0, it.Index()).Id(),
                                        &enabled);
                active = !enabled;
                record->state_id = StateId_le9e164(!enabled, g_unk_71729cdaf0);
            } else if (marker.kind == g_unk_71727c8060) {
                ringed = true;
            } else if (marker.kind == g_unk_71727c83b8) {
                hidden = true;
            } else if (marker.kind == g_unk_71727c8390) {
                item.size = 1.19f;
                UnkIngameMenuHud* menu_hud = fn_7100deac84(g_unk_7101d47310)->field_0x2d0;
                if (menu_hud && menu_hud->field_0x236) {
                    if (section)
                        fn_710006d11c(section, UnkMarkerPropertyId_le9e164(g_unk_7172732320, it.Index()).Id(), &active);
                    if (!active) {
                        ring.size = 1.23f;
                        ring.color = tunable.ring_color;
                        ring_id = g_unk_71727c8070;
                        ringed = true;
                        ring_animation = 11;
                    }
                }
            }
            break;
        }

        item.icon = icon;
        if (locked) {
            icon = self->def->icons.FindOrNull(icon->locked_id);
            item.icon = icon;
        }
        bool outlined = false;
        if (icon && Contains_le9e164(self->outlined_kinds, icon->id)) {
            fn_7100e9dc0c(self, &outline, &item, active);
            outlined = true;
        }
        if (ringed) {
            ring.icon = self->def->icons.FindOrNull(ring_id);
            fn_7100eb7ff0(&ring, ring_animation, !locked, false);
        } else {
            ring.icon = nullptr;
            fn_7100eb8654(reinterpret_cast<UnkMinimapItem_eb8654*>(&ring));
        }

        const bool shown = visible & ~static_cast<u32>(hidden);
        fn_7100eb7700(&item, shown, at_once, false);
        if (ring.icon)
            fn_7100eb7700(&ring, shown, at_once, false);
        if (outline.icon)
            fn_7100eb7700(&outline, shown, at_once, false);
        if (active && shown)
            fn_7100eb7ff0(&item, 7, true, false);
        else if (!ringed)
            fn_7100eb8654(reinterpret_cast<UnkMinimapItem_eb8654*>(&item));

        if (outlined) {
            self->pass_items[0].PushBack(&outline);
            self->pass_items[1].PushBack(&ring);
            self->pass_items[1].PushBack(&item);
        } else {
            fn_7100e964fc(reinterpret_cast<UnkMinimapOwner*>(self), reinterpret_cast<UnkMinimapItem*>(&ring), 600.0f);
            fn_7100e964fc(reinterpret_cast<UnkMinimapOwner*>(self), reinterpret_cast<UnkMinimapItem*>(&item), 600.0f);
        }
        if (((item.icon != nullptr) & shown) && item.icon->field_0xb2 && !active)
            self->history.Find(self->scenario)->PushBack(UnkMapVisit_le9e164(marker.kind, marker.pos));
    }
}
