#pragma once

// AIAttackData (inferred name; no RTTI, reflected type or string names it, and nothing found reads it): the 0x110
// bytes at +0x1b8 of CAIAttackComponent. The constructor (fn_710113390c) builds it, slot 0x1c0 (fn_7101135778) zeroes
// the first two words and empties the list, and fn_7101133b58 destroys it: the types below are what those three show.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CPooledList.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

struct AIAttackData {
    u64 field_0x0;
    u64 field_0x8;
    base::global::CPooledList<void*> field_0x10;  // five nodes in its pool
    bool field_0x80;
    u32 field_0x84[13];
    base::global::CRntString field_0xb8;
    s32 field_0xe8;
    base::global::CStrId field_0xf0;
    base::global::CStrId field_0xf8;
    base::global::CStrId field_0x100;
    bool field_0x108;
};
static_assert(sizeof(AIAttackData) == 0x110, "AIAttackData layout");
