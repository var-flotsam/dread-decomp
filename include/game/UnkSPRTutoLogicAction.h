#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CGameLink.h"
#include "types.h"

struct CActor;
struct UnkLinkList;
struct UnkSPRTutoAttacks_la5377c;
struct UnkSPRTutoCentralUnit_la5377c;
struct UnkSPRTutoOwner_la5377c;

struct UnkSPRTutoLogicAction_b52 {
    void* vtable;
    UnkSPRTutoOwner_la5377c* owner;       // 0x8
    CGameLink<CActor> wpCentralUnitDoor;  // 0x10
    CGameLink<CActor> wpCentralUnit;      // 0x50
    base::global::CRntVector<void*> vAfterTutoLogicActions;  // 0x90
    bool shown;    // 0xb8
    bool enabled;  // 0xb9
    bool closed;   // 0xba
    s32 step;      // 0xbc
    bool field_0xc0;
    bool field_0xc1;
    bool field_0xc2;
    bool field_0xc3;
    u32 field_0xc4;
    UnkLinkList* door_listeners;  // 0xc8
    void* target;                 // 0xd0
    void (*method)();             // 0xd8
    UnkSPRTutoCentralUnit_la5377c* unit;  // 0xe0
    UnkSPRTutoAttacks_la5377c* attacks;   // 0xe8
};
static_assert(__builtin_offsetof(UnkSPRTutoLogicAction_b52, enabled) == 0xb9, "layout");
static_assert(sizeof(UnkSPRTutoLogicAction_b52) == 0xf0, "layout");
