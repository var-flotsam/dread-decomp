// CAccessPointComponent's unit: a callback that hands a copy of the given string id to fn_7100a6e05c
// and reports false. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkAccessPoint_a73c74;
void fn_7100a6e05c(UnkAccessPoint_a73c74* self, const CStrId& id);

bool fn_7100a73c74(UnkAccessPoint_a73c74* self, const CStrId& id) {
    fn_7100a6e05c(self, CStrId(id));
    return false;
}
