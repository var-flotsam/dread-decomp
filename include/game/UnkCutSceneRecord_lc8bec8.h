#pragma once

// A record of CCutSceneDef's unit (tools/tu_map.py unit 2200): two string ids and a word, kept in a
// CRntSmallDictionary under a string id. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

// The record's last word: two halves, copied as a whole.
struct UnkCutSceneRecordTail_lc8bec8 {
    u16 field_0x0;
    u16 field_0x2;
};

struct UnkCutSceneRecord_lc8bec8 {
    base::global::CStrId id;
    base::global::CStrId name;
    UnkCutSceneRecordTail_lc8bec8 field_0x10;
};
static_assert(sizeof(UnkCutSceneRecord_lc8bec8) == 0x18, "UnkCutSceneRecord_lc8bec8 size");

using UnkCutSceneRecordArrays_lc8bec8 =
    base::global::CRntSmallDictionary<base::global::CStrId, UnkCutSceneRecord_lc8bec8>;
