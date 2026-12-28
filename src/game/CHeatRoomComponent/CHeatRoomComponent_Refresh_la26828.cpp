// CHeatRoomComponent (tools/tu_map.py unit 1538): refreshes the HEAT_ROOMS list in the current scenario's
// blackboard section: an enabled room is added unless it is still cooling down, any other one is removed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CHeatRoomComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkHeatCurrent_ovb0083.h"
#include "game/UnkHeatPair_ovb0083.h"
#include "game/UnkHeatParams_ovb0083.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRoomNames.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<> g_unk_71727461c8;  // "HEAT_ROOMS"

struct UnkHeatRoom_la26828 {
    u8 pad_0x0[0x18];
    UnkRoomEntity* entity;  // 0x18
    bool enabled;           // 0x20
    u8 pad_0x21[0xbc0 - 0x21];
    UnkHeatCurrent_ovb0083 current;  // 0xbc0
    u8 pad_0xbd8[0xc];
    UnkHeatParams_ovb0083 normal;  // 0xbe4
    UnkHeatParams_ovb0083 alt;     // 0xc04

    // How far the room has heated up: 1 once the time left has run out.
    f32 Progress() const {
        bool use_alt = reinterpret_cast<UnkRoomGameManagerView*>(g_unk_7101d47310)->field_0x2441;
        f32 duration = use_alt ? alt.field_0x0 : normal.field_0x0;
        if (duration <= 0.0f)
            return 1.0f;
        f32 left = current.field_0x0 / duration;
        f32 progress = 1.0f - (!(left >= 1.0f) ? left : 1.0f);
        return left <= 0.0f ? 1.0f : progress;
    }
};
static_assert(__builtin_offsetof(UnkHeatRoom_la26828, alt) == 0xc04, "layout");

void fn_7100a26828(UnkHeatRoom_b49* room) {
    UnkHeatRoom_la26828* self = reinterpret_cast<UnkHeatRoom_la26828*>(room);
    UnkRoomNames rooms;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    {
        const CGameBBPropID& name = RoomNamesId(g_unk_71727461c8);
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
        StoreRoomNames(blackboard, scenario, g_unk_71727461c8, &rooms);
    } else {
        if (it == rooms.end() || !self->entity->field_0x1b4)
            return;
        rooms.Remove(self->entity->name);
        StoreRoomNames(blackboard, scenario, g_unk_71727461c8, &rooms);
    }
}
