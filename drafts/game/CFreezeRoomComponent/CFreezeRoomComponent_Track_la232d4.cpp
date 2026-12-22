// CFreezeRoomComponent (tools/tu_map.py unit 1537): keeps the current scenario's "FREEZE_ROOMS" list up to date:
// the owner's name is added while the component is active and not cooling down, and removed once it is not
// active. Names and layouts are placeholders.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern UnkPropertyEx<> g_unk_7172745bc0;  // FREEZE_ROOMS

struct UnkRoomListTag_la232d4;
template <>
struct base::reflection::UnkFieldTraits<UnkRoomListTag_la232d4> {
    static const CType* type() { return &g_unk_7101d5c998; }
};

// The list of room names; freed on destruction.
struct UnkRoomList_la232d4 : CRntVector<CStrId> {
    UnkRoomList_la232d4() : CRntVector<CStrId>(0xf) {}
    ~UnkRoomList_la232d4() { Free(); }
};

struct UnkFreezeOwner_la232d4 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b4 - 0x38];
    bool field_0x1b4;
};

struct UnkFreezeRoom_la232d4 {
    u8 pad_0x0[0x18];
    UnkFreezeOwner_la232d4* owner;  // 0x18
    bool enabled;                   // 0x20
    u8 pad_0x21[0xbc0 - 0x21];
    f32 time;  // 0xbc0
    u8 pad_0xbc4[0xbe4 - 0xbc4];
    f32 duration;  // 0xbe4
    u8 pad_0xbe8[0xc00 - 0xbe8];
    f32 alt_duration;  // 0xc00
};

struct CFreezeRoomComponent;

// The property's qualified id, built on first use.
static inline const CGameBBPropID& RoomsId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_7172745bc0);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_7172745bc0), g_empty_str_id);
    return qid;
}

// Stores the list in the section `scenario` names (unless the blackboard is locked).
static inline void WriteRooms(CBlackboard* blackboard, const CStrId& scenario, UnkRoomList_la232d4* rooms) {
    const CGameBBPropID& name = RoomsId();
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue value;
            value.type = &g_unk_7101d5c998;
            value.value = rooms;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &value);
        }
    }
}

// The slot holding `name`, or the end of the list.
static inline CStrId* FindRoom(UnkRoomList_la232d4& rooms, const CStrId& name) {
    for (u64 i = 0; i < rooms.count; ++i)
        if (rooms.data[i] == name)
            return &rooms.data[i];
    return rooms.end();
}

// Moves the element after `index` into its place.
static inline void MoveNextDown(UnkRoomList_la232d4& rooms, u64 index) {
    CStrId* at = &rooms.data[index];
    CStrId::MoveConstruct(at, at[1]);
    (&rooms.data[index])[1].~CStrId();
}

static inline void EraseRoom(UnkRoomList_la232d4& rooms, u32 index) {
    if (index < rooms.count) {
        rooms.data[index].~CStrId();
        for (u32 i = index; i < rooms.count - 1; ++i)
            MoveNextDown(rooms, i);
        rooms.count = rooms.count - 1;
    }
}

static inline void RemoveRoom(UnkRoomList_la232d4& rooms, const CStrId& name) {
    for (u64 i = 0; i < rooms.count; ++i) {
        if (rooms.data[i] == name) {
            EraseRoom(rooms, i);
            break;
        }
    }
}

static inline bool UsesAltParams() { return reinterpret_cast<const u8*>(g_unk_7101d47310)[0x2441]; }

// Whether part of the duration has passed and not all of it.
static inline bool IsCooling(UnkFreezeRoom_la232d4* self) {
    f32 duration = UsesAltParams() ? self->alt_duration : self->duration;
    if (!(duration <= 0.0f)) {
        f32 t = self->time / duration;
        f32 remaining = 1.0f - (!(t >= 1.0f) ? t : 1.0f);
        return !(t <= 0.0f) && !(remaining >= 1.0f);
    }
    return false;
}

void fn_7100a232d4(CFreezeRoomComponent* component) {
    UnkFreezeRoom_la232d4* self = reinterpret_cast<UnkFreezeRoom_la232d4*>(component);
    UnkRoomList_la232d4 rooms;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    {
        const CGameBBPropID& name = RoomsId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkRoomListTag_la232d4>(
                reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &rooms);
    }
    UnkFreezeOwner_la232d4* owner = self->owner;
    CStrId* it = FindRoom(rooms, owner->name);
    if (self->enabled && owner->field_0x1b4) {
        if (it != rooms.end())
            return;
        if (fn_710024fb2c(reinterpret_cast<UnkActivatable_b48*>(self)) && IsCooling(self))
            return;
        rooms.PushBackCopy(self->owner->name);
    } else {
        if (it == rooms.end())
            return;
        RemoveRoom(rooms, owner->name);
    }
    WriteRooms(blackboard, scenario, &rooms);
}
