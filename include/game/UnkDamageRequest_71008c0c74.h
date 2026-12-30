#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/DamageRequest.h"
#include "game/UnkTU1370.h"
#include "types.h"

struct UnkBase_71003cc474;
struct UnkStruct_71008c0c74;

// A DamageRequest (game/DamageRequest.h) in place, built by fn_71008c0c74 and destroyed by fn_71008c1558.
// UnkGrabRequest_l4411 (game/UnkGrabRequest_l4411.h) and UnkDamageRequest_b0119
// (game/UnkCharClassDamageTrigger_b0119.h) are other views of one.
struct UnkDamageRequest_71008c0c74 {
    u8 raw[0x100];

    UnkDamageRequest_71008c0c74() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_71008c0c74() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    base::global::CStrId& damage_id() { return reinterpret_cast<DamageRequest*>(raw)->damage_id; }
};
