#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBoundMap_b260.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkLinkSets_l25bda0 {
    void** vtable;
    base::global::CRntSmallDictionary<base::global::CStrId, UnkBoundMap_b260> field_0x8;
    base::global::CRntDictionary<base::global::CStrId, base::global::CRntVector<UnkHalf_cu>> field_0x30;
    bool field_0x78;
    base::global::CRntDictionary<base::global::CStrId, base::global::CRntVector<UnkHalf_cu>> field_0x80;
};
static_assert(__builtin_offsetof(UnkLinkSets_l25bda0, field_0x30) == 0x30, "UnkLinkSets_l25bda0 layout");
static_assert(__builtin_offsetof(UnkLinkSets_l25bda0, field_0x80) == 0x80, "UnkLinkSets_l25bda0 layout");
static_assert(sizeof(UnkLinkSets_l25bda0) == 0xc8, "UnkLinkSets_l25bda0 layout");
