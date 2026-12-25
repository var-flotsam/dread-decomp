#pragma once

// The gobbler AI component's layout as the unit at 0x7100581a48 uses it: the AI (owner at +0x30), the owner's
// entity manager (+0x2a0), model (+0x228), transform (+0x38) and component slot (+0x398).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkFlagTarget;
struct UnkGobblerManager;
struct UnkGobblerSpawnPoint_l581de0;

struct UnkGobblerManagerVt {
    void* pad_0x0[45];
    void* (*Create)(UnkGobblerManager*, const void* a, const void* b, const base::global::CStrId* id,
                    const void* table, int c, int d, int e, u64 f, int g, void* h, int i, u64 j, int k,
                    bool l, bool m, bool n);  // 0x168
};

struct UnkGobblerManager {
    const UnkGobblerManagerVt* vt;
};

struct UnkGobblerSlot_l581de0 {
    u8 pad_0x0[0x10];
    UnkGobblerSpawnPoint_l581de0* object;
};

struct UnkGobblerOwner_l581de0 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b0];
    UnkFlagTarget* model;  // 0x228
    u8 pad_0x230[0x70];
    UnkGobblerManager* manager;  // 0x2a0
    u8 pad_0x2a8[0xf0];
    UnkGobblerSlot_l581de0* field_0x398;
};
static_assert(__builtin_offsetof(UnkGobblerOwner_l581de0, manager) == 0x2a0, "layout");
static_assert(__builtin_offsetof(UnkGobblerOwner_l581de0, field_0x398) == 0x398, "layout");

struct UnkGobblerAI_l581de0 {
    u8 pad_0x0[0x30];
    UnkGobblerOwner_l581de0* owner;
};

void fn_7100581f88(UnkGobblerAI_l581de0* self);
