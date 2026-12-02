// base::tunable::CTunable's unit: sets a third string id from two others: the second when the first is
// empty, else the first's text, "|" and the second's text. Names and layouts are placeholders.
#include "base/UnkStrIdSlot.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkTunableIds_l136f38 {
    u8 pad_0x0[8];
    CStrId first;   // 0x8
    CStrId second;  // 0x10
    CStrId joined;  // 0x18
};

// The id's string, counting the read.
inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100136f38(UnkTunableIds_l136f38* self) {
    if (self->first.data == &g_string_pool->empty) {
        self->joined = self->second;
        return;
    }
    CRntString prefix = CRntString_ConcatCString(&IdString(self->first), "|");
    CRntString text = CRntString_Concat(&prefix, &IdString(self->second));
    UnkStrIdSlot slot;
    CStrId_ConstructFromRntString(&slot.id, text, true);
    self->joined.ReleaseAndTake(slot.id);
    slot.id.~CStrId();
}
