#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "game/UnkTU341.h"
#include "types.h"

// The base of a link, without a constructor: fn_7100a30a9c builds the link in place. Other views of it are
// UnkLinkBase (game/UnkLinkBase.h), UnkLinkBase_7101a20998 (game/UnkLinkBase_7101a20998.h), UnkCallbackBase
// (game/UnkCallbackBase.h), UnkGrownSetBase (game/UnkCallbackSetGrow.h), UnkCopiedRailSetBase
// (game/UnkCopiedRailNode.h), UnkCallbackBase_l649b44 (game/UnkQuetzoaAI.h), UnkCameraCallbackBase_ovb0070
// (game/UnkCameraCallbackBase_ovb0070.h), UnkSetBaseVtable (game/UnkSetBaseVtable.h, the vtable alone) and
// CBaseGameLink (game/CGameLink.h).
struct UnkLinkBase_7100a30a9c {  // vtable g_unk_7101a20998
    void** vtable;
    ErasedValueVector field_0x8;
    u32 state;  // 0x30: 1 not resolved yet, 2 resolved

    ~UnkLinkBase_7100a30a9c() {
        vtable = &g_unk_7101a20998[2];
        if (field_0x8.data) {
            for (u64 i = 0; i < field_0x8.count; ++i) {
                ErasedValue& v = field_0x8.data[i];
                if (v.type) {
                    v.type->m_destroy(&v);
                    v.type = nullptr;
                }
            }
            field_0x8.count = 0;
            field_0x8.allocator->Free(field_0x8.data);
            field_0x8.capacity = 0;
        }
    }
};
