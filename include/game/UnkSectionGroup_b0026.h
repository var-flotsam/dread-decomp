#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "types.h"

// A named group of sections (created by fn_71010486bc): the names it takes sections under and
// the sections it holds; a section's field_0x10 points at its group.
struct UnkSectionGroup_b0026 {
    CBlackboard* blackboard;
    base::global::CStrId field_0x8;
    base::global::CRntSmallDictionary<base::global::CStrId, base::global::CStrId> names;  // 0x10
    UnkSectionArray_b0026 sections;                                                       // 0x38
    bool field_0x60;

    UnkSectionGroup_b0026(CBlackboard* blackboard_, const base::global::CStrId& name_)
        : blackboard(blackboard_), field_0x8(name_), names(0xe), sections(0x15) {
        field_0x60 = false;
    }
};
static_assert(sizeof(UnkSectionGroup_b0026) == 0x68, "layout");
