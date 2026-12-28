#pragma once

// The chained map an object keeps at +0xd0 (src/game/CAbilityShinespark/fn_71003327a4.cpp, also read by
// src/game/UnkTU2730/fn_710119a610.cpp): its value type and its bucket lookup.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkStruct_71003327a4;

// The map's value: an id and one more word, built from the owner and the key.
struct UnkStruct_71003327a4_Value {
    base::global::CStrId field_0x0;
    u64 field_0x8;
    UnkStruct_71003327a4_Value(UnkStruct_71003327a4* owner, void* src) asm("fn_71003328ac");  // fn_71003328ac
};

struct UnkStruct_71003327a4_Node;
using UnkMap_71003327a4 = base::global::CRntVector<UnkStruct_71003327a4_Node*>;

// The bucket at `index`.
UnkStruct_71003327a4_Node** fn_7100332978(UnkMap_71003327a4* map, u32 index);
