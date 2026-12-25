// CFreezeRoomComponent (tools/tu_map.py unit 1537): refreshes the FREEZE_ROOMS list in the current scenario's
// blackboard section: an enabled room is added unless it is still changing, any other one is removed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRoomNames.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<> g_unk_7172745bc0;  // "FREEZE_ROOMS"

struct CFreezeRoomComponent;

struct UnkFreezeRoom_la232d4 {
    u8 pad_0x0[0x18];
    UnkRoomEntity* entity;  // 0x18
    bool enabled;           // 0x20
    u8 pad_0x21[0xbc0 - 0x21];
    f32 left_time;  // 0xbc0
    u8 pad_0xbc4[0xbe4 - 0xbc4];
    f32 normal_time;  // 0xbe4
    u8 pad_0xbe8[0xc00 - 0xbe8];
    f32 alt_time;  // 0xc00

    // How far the room has frozen: 1 once the time left has run out.
    f32 Progress() const {
        bool use_alt = reinterpret_cast<UnkRoomGameManagerView*>(g_unk_7101d47310)->field_0x2441;
        f32 duration = use_alt ? alt_time : normal_time;
        if (duration <= 0.0f)
            return 1.0f;
        f32 left = left_time / duration;
        f32 progress = 1.0f - (!(left >= 1.0f) ? left : 1.0f);
        return left <= 0.0f ? 1.0f : progress;
    }
};
static_assert(__builtin_offsetof(UnkFreezeRoom_la232d4, alt_time) == 0xc00, "layout");

void fn_7100a232d4(CFreezeRoomComponent* room) {
    UnkFreezeRoom_la232d4* self = reinterpret_cast<UnkFreezeRoom_la232d4*>(room);
    UnkRoomNames rooms;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    {
        const CGameBBPropID& name = RoomNamesId(g_unk_7172745bc0);
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkRoomNamesTag>(
                reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &rooms);
    }
    CStrId* it = rooms.Find(self->entity->name);
    if (self->enabled && self->entity->field_0x1b4) {
        if (it != rooms.end())
            return;
        if (fn_710024fb2c(reinterpret_cast<UnkActivatable_b48*>(self)) && !(self->Progress() >= 1.0f))
            return;
        rooms.Append(self->entity->name);
        StoreRoomNames(blackboard, scenario, g_unk_7172745bc0, &rooms);
    } else {
        if (it == rooms.end())
            return;
        rooms.Remove(self->entity->name);
        StoreRoomNames(blackboard, scenario, g_unk_7172745bc0, &rooms);
    }
}
