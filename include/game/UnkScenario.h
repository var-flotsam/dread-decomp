#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkScenarioSub.h"
#include "types.h"

struct UnkGuiDisplayObject;
struct WeakHandle;

// A container with a vtable of its own (+0x888).
struct UnkScenarioTable_l19fe50 {
    void** vtable;
    u32 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    base::IAllocator* allocator;
    u32 flags;
};

struct UnkScenario {
    void** vtable;
    u8 pad_0x8[0x8];
    base::global::CStrId sLevelID;
    base::global::CStrId sScenarioID;
    char field_0x20[0xc8];
    char field_0xe8[0xc8];
    char field_0x1b0[0xc8];
    base::global::CRntVector<base::global::CStrId> field_0x278;
    char field_0x2a0[0x70];
    char field_0x310[0x70];
    char field_0x380[0x70];
    bool field_0x3f0;
    u8 pad_0x3f1[0x7];
    char field_0x3f8[0x428];
    UnkScenarioSub* field_0x820;
    base::global::CRntVector<WeakHandle*> field_0x828;
    WeakHandle* field_0x850;
    char field_0x858[0x30];
    UnkScenarioTable_l19fe50 field_0x888;
    char field_0x8b8[0x60];
    UnkGuiDisplayObject* field_0x918;
    UnkGuiDisplayObject* field_0x920;
    bool field_0x928;
};
static_assert(__builtin_offsetof(UnkScenario, field_0x278) == 0x278, "UnkScenario layout");
static_assert(__builtin_offsetof(UnkScenario, field_0x820) == 0x820, "UnkScenario layout");
static_assert(__builtin_offsetof(UnkScenario, field_0x928) == 0x928, "UnkScenario layout");
