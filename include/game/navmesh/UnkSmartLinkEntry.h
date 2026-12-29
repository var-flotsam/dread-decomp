#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game/navmesh/CFixedDynamicSmartLinkRule/UnkNavRuleValues_A1_b75.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSmartLinkEntry {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    base::global::CRntVector<navmesh::UnkNavRuleValue_A1_b75> field_0x10;
    navmesh::UnkNavRuleTail_A1_b75 field_0x38;

    UnkSmartLinkEntry(UnkSmartLinkEntry&& o)
        : field_0x0(o.field_0x0), field_0x4(o.field_0x4), field_0x8(o.field_0x8),
          field_0xc(o.field_0xc),
          field_0x10(static_cast<base::global::CRntVector<navmesh::UnkNavRuleValue_A1_b75>&&>(o.field_0x10)),
          field_0x38(o.field_0x38) {}
};
