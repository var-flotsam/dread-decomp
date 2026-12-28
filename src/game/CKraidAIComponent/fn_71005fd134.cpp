// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkAtExit.h"
#include "base/core/AssetName.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkHelper.h"
#include "base/UnkNoArg.h"

struct UnkKraidTarget_71005fd134 {
    u8 pad_0x0[0x208];
    UnkHelper* field_0x208;  // 0x208
};

struct UnkKraidPartInfo_71005fd134 {
    u8 pad_0x0[0x20];
    base::global::CStrId field_0x20;  // 0x20
};

struct UnkKraidPart_71005fd134 {
    u8 pad_0x0[0x60];
    UnkKraidPartInfo_71005fd134* field_0x60;  // 0x60
};

// Whether the target's helper says yes, for no part or for a part whose name contains "Head". The first
// parameter carries nothing (CKraidAIComponent_b35.cpp's caller leaves x0 as it is).
bool fn_71005fd134(UnkNoArg, void* a, void* b) {
    static base::global::CStrId s_head("Head", true);
    UnkKraidTarget_71005fd134* target = static_cast<UnkKraidTarget_71005fd134*>(a);
    UnkKraidPart_71005fd134* part = static_cast<UnkKraidPart_71005fd134*>(b);
    if (part) {
        base::global::CStrId& id = part->field_0x60->field_0x20;
        ++id.data->reads;
        if (id.data == &g_string_pool->empty)
            return false;
        if (!CRntString_Contains(&id.data->String(), s_head.Text()))
            return false;
    }
    if (target->field_0x208 && fn_71009e6434(target->field_0x208))
        return true;
    return false;
}
