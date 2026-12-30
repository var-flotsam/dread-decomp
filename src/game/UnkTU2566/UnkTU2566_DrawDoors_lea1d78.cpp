// Unit 2566 (minimap manager): draws the scenario's doors: each door's two sides with their icons, boxes and
// colour (by the room's temperature, the door's lock and the E.M.M.I. zones), their outlines, and the opening
// and highlight animations.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/Vector3.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/TypeObject.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/UnkElement_7100e4a1d0.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkRoomNames.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU367.h"
#include "game/UnkTU39.h"
#include "game/UnkTU782.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;

extern UnkPropertyEx<> g_unk_71727461c8;  // "HEAT_ROOMS"
extern UnkPropertyEx<> g_unk_7172745bc0;  // "FREEZE_ROOMS"
extern UnkPropertyEx<> g_unk_7172759278;
extern CStrId g_unk_71729cdb00 __attribute__((visibility("hidden")));

struct UnkEnumType;
namespace CDoorLifeComponent { enum class SState : u32; }
template <> UnkEnumType base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object asm("g_type_CDoorLifeComponent_SState");

struct UnkKeyOwner_b0200;
struct UnkMinimapItem;
struct UnkMinimapItem_eb8654;
struct UnkMinimapView_le98768;
struct UnkArea_le98768;
struct UnkMmOwner_le9dfcc;
struct UnkMmView_le9dfcc;
void* fn_7100e944bc(UnkKeyOwner_b0200* self, const CStrId* key, void* arg);
bool fn_7100e79c64(UnkMinimapView_le98768* self, const UnkArea_le98768* area, void* arg, f32 scale);
void fn_7100e9dfcc(UnkMmOwner_le9dfcc* self, UnkMmView_le9dfcc* out, const UnkMmView_le9dfcc* a,
                   const UnkMmView_le9dfcc* b, bool other);
void fn_7100eb8654(UnkMinimapItem_eb8654* item);
bool fn_71007b5da8(UnkDoorEmmyFX* self);
bool fn_71008d5e48(char* door);

struct UnkMinimapOwner_le9dc0c;
struct UnkIconDraw_le9dc0c;
struct UnkIcon_le9dc0c;
// Makes the outline of an item, in the colour of an open door or a closed one.
void fn_7100e9dc0c(UnkMinimapOwner_le9dc0c* self, UnkIconDraw_le9dc0c* outline, UnkIcon_le9dc0c* item,
                   bool open);

// A point, copied word by word.
struct UnkMapPoint_lea1d78 {
    f32 x;
    f32 y;

    UnkMapPoint_lea1d78(const UnkMapPoint_lea1d78& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
    }
    UnkMapPoint_lea1d78& operator=(const UnkMapPoint_lea1d78& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }
};

// An icon's definition: its id and the id of the icon shown when the door is locked.
struct UnkMapIcon_lea1d78 {
    CStrId id;
    u8 pad_0x8[0x8];
    CStrId locked_id;  // 0x10
    u8 pad_0x18[0xb0];
};
static_assert(sizeof(UnkMapIcon_lea1d78) == 0xc8, "UnkMapIcon_lea1d78 layout");

// The icons by id.
struct UnkMapIcons_lea1d78 {
    UnkMapIcon_lea1d78* values;
    CStrId* keys;
    u32 count;

    UnkMapIcon_lea1d78* End() { return &values[count]; }
    UnkMapIcon_lea1d78* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
    UnkMapIcon_lea1d78* FindOrNull(const CStrId& key) {
        UnkMapIcon_lea1d78* icon = Find(key);
        return icon == End() ? nullptr : icon;
    }
};
struct UnkMapDef_lea1d78 {
    u8 pad_0x0[0xa8];
    UnkMapIcons_lea1d78 icons;  // 0xa8
};

// An item of the map (as src/game/CMinimapManager.cpp draws it): an icon at a position with its box.
struct UnkDoorItem_lea1d78 {
    UnkMapIcon_lea1d78* icon;
    UnkMapPoint_lea1d78 pos;  // 0x8
    UnkMinimapRect box;       // 0x10
    u8 pad_0x20[0x20];
    UnkMinimapVec3 color;  // 0x40
    u8 pad_0x4c[0x578 - 0x4c];

    // Moves the item and its box, unless it is already there.
    void SetPosition(UnkMapPoint_lea1d78 p) {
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
static_assert(sizeof(UnkDoorItem_lea1d78) == 0x578, "UnkDoorItem_lea1d78 layout");

// A door's record: its items (the two sides, then their outlines), built up to `count` so far, and an id.
struct UnkDoorRecord_lea1d78 {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkDoorItem_lea1d78)];  // 0x4
    CStrId state_id;                                          // 0x15e8

    UnkDoorItem_lea1d78* data() { return reinterpret_cast<UnkDoorItem_lea1d78*>(storage); }

    // The item at `index`, built first with those before it.
    UnkDoorItem_lea1d78& At(u32 index) {
        u32 size = index + 1;
        if (size > count) {
            for (u32 i = count; i < size; ++i)
                fn_7100eb7680(&data()[i]);
            count = size;
        }
        return data()[index];
    }
    void SetPosition(const UnkMapPoint_lea1d78& p) {
        for (UnkDoorItem_lea1d78 *it = data(), *end = it + count; it != end; ++it)
            it->SetPosition(p);
    }
};
static_assert(__builtin_offsetof(UnkDoorRecord_lea1d78, state_id) == 0x15e8, "layout");

// A door of the map: where it is, the box and the icon kind of each side, and the rooms it joins.
struct UnkMapDoor_lea1d78 {
    UnkMapPoint_lea1d78 pos;
    UnkMinimapRect left_box;   // 0x8
    UnkMinimapRect right_box;  // 0x18
    CStrId left;               // 0x28
    CStrId right;              // 0x30
    CStrId* rooms;             // 0x38
    u32 room_count;            // 0x40
    u8 pad_0x44[0x1c];

};
static_assert(sizeof(UnkMapDoor_lea1d78) == 0x60, "UnkMapDoor_lea1d78 layout");

struct UnkMapDoors_lea1d78 {
    UnkElement_7100e4a1d0* values;
    CStrId* keys;
    u32 count;
};
using UnkMapDoorIter_lea1d78 = base::UnkIterValue<UnkElement_7100e4a1d0, CStrId>;

struct UnkMapData_lea1d78 {
    u8 pad_0x0[0x6140];
    UnkMapDoors_lea1d78 doors;  // 0x6140
};

// The minimap's tunable: the colours of the doors.
struct UnkMinimapTunable_lea1d78 {
    u8 pad_0x0[0xa8];
    UnkMinimapVec3 emmy_color;         // 0xa8
    UnkMinimapVec3 emmy_calm_color;    // 0xb4
    UnkMinimapVec3 emmy_active_color;  // 0xc0
    UnkMinimapVec3 heat_color;         // 0xcc
    UnkMinimapVec3 heat_other_color;   // 0xd8
    UnkMinimapVec3 water_color;        // 0xe4
    UnkMinimapVec3 freeze_color;       // 0xf0
};

struct UnkMinimapManager_lea1d78 {
    u8 pad_0x0[0x59];
    bool instant;  // 0x59
    u8 pad_0x5a[0x6];
    UnkMapDef_lea1d78* def;   // 0x60
    UnkMapData_lea1d78* map;  // 0x68
    u8 pad_0x70[0xa0];
    CStrId scenario;  // 0x110
    u8 areas[0xd63d30 - 0x118];
    UnkMinimapRect view;  // 0xd63d30
    u8 pad_0xd63d40[0x29];
    bool door_active;    // 0xd63d69
    bool field_0xd63d6a;
    u8 pad_0xd63d6b[0xd5];
    u8 timer[0xd642f0 - 0xd63e40];  // 0xd63e40
    CRntVector<CStrId> outlined_kinds;              // 0xd642f0
    CRntVector<UnkDoorItem_lea1d78*> pass_items[2];  // 0xd64318
};
static_assert(__builtin_offsetof(UnkMinimapManager_lea1d78, view) == 0xd63d30, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_lea1d78, timer) == 0xd63e40, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_lea1d78, pass_items) == 0xd64318, "layout");

struct UnkFrameTimer_lea1d78 {
    u8 pad_0x0[0x2c];
    f32 time;
};

// The door's lock, its flag for a lock that no longer holds.
struct UnkDoorLockView_lea1d78 {
    u8 pad_0x0[0x41c];
    u8 field_0x41c;
};

struct UnkSetFlagDef_b0200 : GameBBPropDef {
    u64 field_0x8;
    UnkQualifiedName name;
};

// The reflected types of the values read.
struct UnkRoomListTag_lea1d78;
struct UnkDoorStateTag_lea1d78;
template <>
struct base::reflection::UnkFieldTraits<UnkRoomListTag_lea1d78> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};
template <>
struct base::reflection::UnkFieldTraits<UnkDoorStateTag_lea1d78> {
    static const CType* type() {
        return reinterpret_cast<const CType*>(
            &base::reflection::TypeObject<CDoorLifeComponent::SState, UnkEnumType>::object);
    }
};

// The value of the tag's type stored under `name` in the blackboard section `section`, or null.
template <class Tag, class T>
inline T* StoredValue_lea1d78(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    if (!s)
        return nullptr;
    auto* properties = reinterpret_cast<base::UnkKeyedValueLookup<Tag>*>(&s->data.properties);
    base::reflection::UnkReflValue* v = properties->Find(reinterpret_cast<const base::UnkStrIdMember&>(name.id));
    if (v == properties->End())
        return nullptr;
    const CType* type = v->type;
    if (!type)
        return nullptr;
    void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
    bool ok = fn_710009d50c(type, base::reflection::UnkFieldTraits<Tag>::type());
    return ok ? static_cast<T*>(p) : nullptr;
}

static inline UnkSubId_7100fc4b34 SubId(UnkSetFlagDef_b0200& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// The id a door's property is stored under in the section.
struct UnkDoorPropertyId_lea1d78 {
    alignas(8) u8 storage[sizeof(base::reflection::PropertyBlackboardIds::Value)];

    UnkDoorPropertyId_lea1d78(UnkProperty& property, const CStrId& door) {
        fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(storage),
                      reinterpret_cast<base::reflection::UnkReflRegistryItem*>(&property), door);
    }
    ~UnkDoorPropertyId_lea1d78() { Id()->~CStrId(); }
    CStrId* Id() { return reinterpret_cast<CStrId*>(storage); }
};

static inline void ReadDoorFlag(CBlackboard::CSection* section, UnkProperty& property, const CStrId& door,
                                bool* out) {
    UnkDoorPropertyId_lea1d78 id(property, door);
    fn_710006d11c(section, id.Id(), out);
}

static inline void* FindActor_lea1d78(UnkGameManager* manager, const CStrId& name) {
    const u64 id = name.data->string.key;
    alignas(8) const u32 flags = g_unk_71727bebb8;
    return fn_7100deba8c(manager, &id, &flags);
}

// Whether the scenario is one of the three whose rooms change when the manager's flag is set.
static inline bool RoomsChanged_lea1d78(UnkGameManager* manager, const CStrId& scenario) {
    return reinterpret_cast<UnkRoomGameManagerView*>(manager)->field_0x2441 &&
           (scenario.data == g_unk_71727c7fe8.data || scenario.data == g_unk_71727c7ff0.data ||
            scenario.data == g_unk_71727c8000.data);
}

static inline bool Contains_lea1d78(const CRntVector<CStrId>& ids, const CStrId& id) {
    const CStrId* it = ids.data;
    for (u64 n = ids.count; n != 0; --n, ++it)
        if (it->data == id.data)
            return true;
    return false;
}

static inline bool Overlaps_lea1d78(const UnkMinimapRect& a, const UnkMinimapRect& b) {
    return a.max_x >= b.min_x && a.min_x <= b.max_x && a.max_y >= b.min_y && a.min_y <= b.max_y;
}

void fn_7100ea1d78(UnkMinimapManager_lea1d78* self) {
    const bool is_current = self->scenario == *fn_7100de9bf8(g_unk_7101d47310);
    const bool instant = fn_710002fb70(self->timer) || self->instant;
    const f32 time = reinterpret_cast<const UnkFrameTimer_lea1d78*>(g_unk_7101d47328)->time;

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100dfbda4(manager, self->scenario);
    CBlackboard::CSection* section = fn_7101047414(blackboard, section_id);
    const auto* heat_rooms = StoredValue_lea1d78<UnkRoomListTag_lea1d78, CRntVector<CStrId>>(
        blackboard, section_id, RoomNamesId(g_unk_71727461c8));
    const auto* freeze_rooms = StoredValue_lea1d78<UnkRoomListTag_lea1d78, CRntVector<CStrId>>(
        blackboard, section_id, RoomNamesId(g_unk_7172745bc0));
    const bool changed = RoomsChanged_lea1d78(g_unk_7101d47310, self->scenario);
    bool finished = false;
    {
        const CStrId& name = GameManagerIdTable().field_0x1148;
        const CGameBBPropID& id = RoomNamesId(g_unk_7172759278);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, name))
            fn_710006d11c(s, &id.id, &finished);
    }

    const UnkMinimapTunable_lea1d78& tunable = reinterpret_cast<const UnkMinimapTunable_lea1d78&>(g_tunable_minimap_manager);
    UnkMapDoors_lea1d78& doors = self->map->doors;
    UnkMapDoorIter_lea1d78 it;
    it.SetRef(doors.keys, doors.values);
    bool seen;
    for (; it.ref.index != doors.keys + doors.count; ++it.ref.index, ++it.ref.element) {
        UnkMapDoor_lea1d78& door = reinterpret_cast<UnkMapDoor_lea1d78&>(it.Element());
        if (!Overlaps_lea1d78(door.left_box, self->view) && !Overlaps_lea1d78(door.right_box, self->view))
            continue;

        seen = false;
        if (section) {
            UnkSubId_7100fc4b34 key = SubId(g_unk_71727c9968, it.Index());
            fn_710006d11c(section, &key.id, &seen);
        }
        const s32 cell = static_cast<s32>(g_unk_710164be30) * 2;
        const f32 left_scale = static_cast<s32>(door.left_box.min_x) % cell == 0 ? 0.6f : 0.5f;
        f32 left_time = 0.0f;
        f32 right_time = 0.0f;
        UnkMinimapView_le98768* areas = reinterpret_cast<UnkMinimapView_le98768*>(self->areas);
        const bool left_seen =
            fn_7100e79c64(areas, reinterpret_cast<const UnkArea_le98768*>(&door.left_box), &left_time, left_scale) ||
            seen;
        const bool right_seen =
            fn_7100e79c64(areas, reinterpret_cast<const UnkArea_le98768*>(&door.right_box), &right_time, 0.6f) || seen;
        if (!left_seen && !right_seen)
            continue;

        UnkDoorRecord_lea1d78* record = static_cast<UnkDoorRecord_lea1d78*>(
            fn_7100e944bc(reinterpret_cast<UnkKeyOwner_b0200*>(self), &it.Index(), &door));
        record->SetPosition(door.pos);

        const bool is_emmy = door.left == g_unk_71727c81b0;
        const bool is_special = door.left == g_unk_71727c81c0 || door.left == g_unk_71727c81d0;
        bool disabled = false;
        if (section)
            ReadDoorFlag(section, g_unk_71727310e8, it.Index(), &disabled);
        bool open = false;
        if (section)
            ReadDoorFlag(section, g_unk_7172731110, it.Index(), &open);
        if (changed && (door.left == g_unk_71727c8198 || door.right == g_unk_71727c81a0))
            open = true;
        if (!open && self->field_0xd63d6a && door.left == g_unk_71727c81e0)
            open = true;
        bool left_open = open;
        const bool right_open = open;

        bool frozen = false;
        if (changed && !(open && !is_special)) {
            if (section)
                ReadDoorFlag(section, g_unk_71727311d8, it.Index(), &frozen);
            frozen |= is_emmy;
        }
        record->state_id = frozen ? g_unk_71729cdb00 : base::global::CStrId::Empty();

        UnkMinimapVec3 color;
        if (frozen) {
            color = tunable.water_color * 6.0f;
        } else if (is_emmy) {
            if (self->door_active)
                color = tunable.emmy_active_color;
            else if (self->field_0xd63d6a)
                color = tunable.emmy_calm_color;
            else
                color = tunable.emmy_color * 3.0f;
        } else {
            color = UnkMinimapVec3(1.0f, 1.0f, 1.0f);
            for (const CStrId *room = door.rooms, *end = room + door.room_count; room != end; ++room) {
                if (heat_rooms && Contains_lea1d78(*heat_rooms, *room) && !changed) {
                    color = tunable.heat_color * 6.0f;
                    break;
                }
                if (freeze_rooms && Contains_lea1d78(*freeze_rooms, *room)) {
                    color = tunable.freeze_color * 6.0f;
                    break;
                }
            }
        }

        bool locked = frozen;
        if (is_current) {
            if (UnkWeakTarget* actor = static_cast<UnkWeakTarget*>(FindActor_lea1d78(g_unk_7101d47310, it.Index()))) {
                if (UnkDoorLock* lock = fn_71002af860(actor)) {
                    locked |= fn_71008d5e48(reinterpret_cast<char*>(lock)) ||
                              (fn_71008d5e28(lock) && reinterpret_cast<UnkDoorLockView_lea1d78*>(lock)->field_0x41c == 0);
                } else if (auto* fx = reinterpret_cast<UnkDoorEmmyFX*>(fn_71007ea250(actor))) {
                    locked |= fn_71007b5da8(fx);
                }
            }
        }
        if (is_special) {
            s32 state = 0x7fffffff;
            if (section) {
                UnkDoorPropertyId_lea1d78 id(g_unk_7172731160, it.Index());
                base::refl_GetKeyedValue<UnkDoorStateTag_lea1d78>(
                    reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(id.Id()), &state);
            }
            const bool blocked = state == 2 || changed;
            if (blocked) {
                locked = true;
                left_open = open = false;
            }
            if (finished && self->scenario.data == g_unk_71727c7fe8.data) {
                locked = false;
                left_open = open = true;
            }
        }

        record->SetPosition(door.pos);
        UnkDoorItem_lea1d78& left_item = record->At(0);
        left_item.icon = self->def->icons.FindOrNull(door.left);
        left_item.box = door.left_box;
        left_item.color = color;
        UnkDoorItem_lea1d78& right_item = record->At(1);
        right_item.icon = self->def->icons.FindOrNull(door.right);
        right_item.box = door.right_box;
        right_item.color = color;
        if (locked) {
            left_item.icon = left_item.icon ? self->def->icons.FindOrNull(left_item.icon->locked_id) : nullptr;
            right_item.icon = right_item.icon ? self->def->icons.FindOrNull(right_item.icon->locked_id) : nullptr;
        }
        if (open) {
            if (door.right == g_unk_71727c8120)
                right_item.icon = self->def->icons.FindOrNull(g_unk_71727c8130);
            if (door.left == g_unk_71727c8118)
                left_item.icon = self->def->icons.FindOrNull(g_unk_71727c8128);
        }

        const bool enabled = !disabled;
        const bool left_shown = left_seen & enabled;
        const bool right_shown = right_seen & enabled;
        UnkDoorItem_lea1d78& left_outline = record->At(2);
        UnkDoorItem_lea1d78& right_outline = record->At(3);
        const bool left_outlined =
            left_shown && left_item.icon && Contains_lea1d78(self->outlined_kinds, left_item.icon->id);
        const bool right_outlined =
            right_shown && right_item.icon && Contains_lea1d78(self->outlined_kinds, right_item.icon->id);
        bool joined = false;
        if (right_outlined && left_outlined) {
            if (left_item.icon->id == g_unk_71727c8198) {
                fn_7100e9dc0c(reinterpret_cast<UnkMinimapOwner_le9dc0c*>(self), reinterpret_cast<UnkIconDraw_le9dc0c*>(&left_outline),
                              reinterpret_cast<UnkIcon_le9dc0c*>(&left_item), left_open);
                fn_7100e9dc0c(reinterpret_cast<UnkMinimapOwner_le9dc0c*>(self), reinterpret_cast<UnkIconDraw_le9dc0c*>(&right_outline),
                              reinterpret_cast<UnkIcon_le9dc0c*>(&right_item), right_open);
            } else {
                fn_7100e9dfcc(reinterpret_cast<UnkMmOwner_le9dfcc*>(self),
                              reinterpret_cast<UnkMmView_le9dfcc*>(&left_outline),
                              reinterpret_cast<const UnkMmView_le9dfcc*>(&left_item),
                              reinterpret_cast<const UnkMmView_le9dfcc*>(&right_item), right_open && left_open);
                joined = true;
            }
        } else if (right_outlined) {
            fn_7100e9dc0c(reinterpret_cast<UnkMinimapOwner_le9dc0c*>(self), reinterpret_cast<UnkIconDraw_le9dc0c*>(&right_outline),
                          reinterpret_cast<UnkIcon_le9dc0c*>(&right_item), right_open);
        } else if (left_outlined) {
            fn_7100e9dc0c(reinterpret_cast<UnkMinimapOwner_le9dc0c*>(self), reinterpret_cast<UnkIconDraw_le9dc0c*>(&left_outline),
                          reinterpret_cast<UnkIcon_le9dc0c*>(&left_item), left_open);
        }

        const bool left_instant = instant || time - left_time > 1.0f;
        const bool right_instant = instant || time - right_time > 1.0f;
        fn_7100eb7700(&left_item, left_shown, left_instant, 0);
        fn_7100eb7700(&right_item, right_shown, right_instant, 0);
        fn_7100eb7700(&left_outline, left_outlined, left_instant, 0);
        fn_7100eb7700(&right_outline, right_outlined, right_instant, 0);
        if (door.left == g_unk_71727c8108)
            fn_7100eb7ff0(&left_item, 8, true, false);
        else if (left_open && left_shown)
            fn_7100eb7ff0(&left_item, 7, true, false);
        else
            fn_7100eb8654(reinterpret_cast<UnkMinimapItem_eb8654*>(&left_item));
        if (door.right == g_unk_71727c8110)
            fn_7100eb7ff0(&right_item, 8, true, false);
        else if (right_open && right_shown)
            fn_7100eb7ff0(&right_item, 7, true, false);
        else
            fn_7100eb8654(reinterpret_cast<UnkMinimapItem_eb8654*>(&right_item));

        if (joined) {
            self->pass_items[0].PushBack(&left_outline);
        } else if (left_outlined || right_outlined) {
            self->pass_items[0].PushBack(&right_outline);
            self->pass_items[0].PushBack(&left_outline);
        }
        if (left_outlined)
            self->pass_items[1].PushBack(&left_item);
        else
            fn_7100e964fc(reinterpret_cast<UnkMinimapOwner*>(self), reinterpret_cast<UnkMinimapItem*>(&left_item),
                          600.0f);
        if (right_outlined)
            self->pass_items[1].PushBack(&right_item);
        else
            fn_7100e964fc(reinterpret_cast<UnkMinimapOwner*>(self), reinterpret_cast<UnkMinimapItem*>(&right_item),
                          600.0f);
    }
}
