// CDoorCentralUnitLifeComponent unit (tools/tu_map.py, the name from reflection): whether `part` is
// named "eye" (its string id at +0x20 against a function-local static id).
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkDoorPart {
    u8 unk_0x0[0x20];
    StringPoolEntry* name;  // 0x20
};

bool CDoorCentralUnitLifeComponent_IsPartNamedEye(void*, const UnkDoorPart* part) {
    static CStrId s_eye("eye", true);
    return part && part->name == s_eye.data;
}
