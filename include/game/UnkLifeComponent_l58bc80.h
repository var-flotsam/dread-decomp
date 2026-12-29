#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkBombHitData_ovb0078.h"
#include "game/UnkBombRequest_ovb0078.h"
#include "types.h"

// The object at +0x1b8 of an actor (its CLifeComponent, game/UnkActor.h) as fn_710058bc80 and fn_7100aaeb6c call
// it: slot 0x190 with the movement's owner, a request and the hit data, then, unless that returns 2, slot 0x188 with
// the request.
struct UnkLifeComponent_l58bc80 {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 field_0x50;
    f32 field_0x54;

    s32 vf_0x188(UnkBombRequest_ovb0078* request) {
        return reinterpret_cast<s32 (*)(UnkLifeComponent_l58bc80*, UnkBombRequest_ovb0078*)>(
            vtable[0x188 / 8])(this, request);
    }
    s32 vf_0x190(UnkActor* owner, UnkBombRequest_ovb0078* request, UnkBombHitData_ovb0078* hit) {
        return reinterpret_cast<s32 (*)(UnkLifeComponent_l58bc80*, UnkActor*, UnkBombRequest_ovb0078*,
                                        UnkBombHitData_ovb0078*)>(vtable[0x190 / 8])(this, owner, request, hit);
    }
};
