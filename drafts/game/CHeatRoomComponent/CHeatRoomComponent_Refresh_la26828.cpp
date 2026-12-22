// CHeatRoomComponent (tools/tu_map.py unit 1538): refreshes the HEAT_ROOMS list in the current scenario's
// blackboard section: an enabled room is added unless cooling down, a disabled one is removed.
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CHeatRoomComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern UnkPropertyEx<> g_unk_71727461c8;  // "HEAT_ROOMS"

// The room names, freed on destruction.
struct UnkHeatRooms_la26828 : CRntVector<CStrId> {
    UnkHeatRooms_la26828() : CRntVector(0xf) {}
    ~UnkHeatRooms_la26828() { Free(); }
};

struct UnkHeatRoomsTag_la26828;
template <>
struct base::reflection::UnkFieldTraits<UnkHeatRoomsTag_la26828> {
    static const CType* type() { return &g_unk_7101d5c998; }
};

// The game manager's flag at +0x2441 (which of the two cooling times applies).
struct UnkGameManagerView_la26828 {
    u8 pad_0x0[0x2441];
    bool field_0x2441;
};

struct UnkHeatRoomEntity_la26828 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b4 - 0x38];
    bool field_0x1b4;
};

struct UnkHeatRoom_la26828 {
    u8 pad_0x0[0x18];
    UnkHeatRoomEntity_la26828* entity;  // 0x18
    bool enabled;                       // 0x20
    u8 pad_0x21[0xbc0 - 0x21];
    f32 field_0xbc0;
    u8 pad_0xbc4[0xbe4 - 0xbc4];
    f32 field_0xbe4;
    u8 pad_0xbe8[0xc04 - 0xbe8];
    f32 field_0xc04;
};
static_assert(__builtin_offsetof(UnkHeatRoom_la26828, field_0xc04) == 0xc04, "layout");

// HEAT_ROOMS' qualified id, built on first use.
static inline const CGameBBPropID& HeatRoomsId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_71727461c8);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_71727461c8), CStrId::Empty());
    return qid;
}

// Whether the room is still cooling down.
static inline bool IsCooling(UnkHeatRoom_la26828* self) {
    bool alternate = reinterpret_cast<UnkGameManagerView_la26828*>(g_unk_7101d47310)->field_0x2441;
    f32 duration = alternate ? self->field_0xc04 : self->field_0xbe4;
    if (duration <= 0.0f)
        return false;
    f32 t = self->field_0xbc0 / duration;
    f32 heat = 1.0f - (!(t >= 1.0f) ? t : 1.0f);
    return !(t <= 0.0f) && heat < 1.0f;
}

static inline CStrId* FindName(CRntVector<CStrId>& rooms, const CStrId& name) {
    for (u32 i = 0; i < rooms.count; ++i)
        if (rooms.data[i] == name)
            return &rooms.data[i];
    return rooms.end();
}

// Releases the name at `index` and moves the later ones down.
static inline void EraseName(CRntVector<CStrId>& rooms, u32 index) {
    if (index < rooms.count) {
        rooms.data[index].~CStrId();
        for (u64 i = index; i < rooms.count - 1; ++i) {
            CStrId* at = &rooms.data[i];
            new (at) CStrId(static_cast<CStrId&&>(at[1]));
            (&rooms.data[i])[1].~CStrId();
        }
        rooms.count = rooms.count - 1;
    }
}

// Adds or removes the room's name; whether the list is to be stored again.
static inline bool UpdateRooms(UnkHeatRoom_la26828* self, CRntVector<CStrId>& rooms) {
    CStrId* it = FindName(rooms, self->entity->name);
    if (self->enabled && self->entity->field_0x1b4) {
        if (it != rooms.end())
            return false;
        if (fn_710024fb2c(reinterpret_cast<UnkActivatable_b48*>(self)) && IsCooling(self))
            return false;
        rooms.PushBackCopy(self->entity->name);
        return true;
    }
    if (it == rooms.end() || !self->entity->field_0x1b4)
        return false;
    for (u32 i = 0; i < rooms.count; ++i) {
        if (rooms.data[i] == self->entity->name) {
            EraseName(rooms, i);
            break;
        }
    }
    return true;
}

void fn_7100a26828(UnkHeatRoom_b49* room) {
    UnkHeatRoom_la26828* self = reinterpret_cast<UnkHeatRoom_la26828*>(room);
    UnkHeatRooms_la26828 rooms;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    {
        const CGameBBPropID& name = HeatRoomsId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkHeatRoomsTag_la26828>(
                reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &rooms);
    }
    if (UpdateRooms(self, rooms)) {
        const CGameBBPropID& name = HeatRoomsId();
        if (CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario)) {
            if (!blackboard->field_0xe8) {
                UnkTypedValue value;
                value.type = &g_unk_7101d5c998;
                value.value = &rooms;
                fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &value);
            }
        }
    }
}
