// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): the teleporter actor of a transport
// (its name holds the two areas it links, as "MAG-CAV1"), or the empty id for a transport with none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkMapNameId.h"
#include "game/UnkTU0.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

// Whether the id's text contains `str` (an empty id's does not); reading it counts a read of the id.
static inline bool NameHas(const CStrId& id, const char* str) {
    ++id.data->reads;
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&id.data->String(), str);
}

UnkMapNameId fn_7100b23090(const CStrId& transport) {
    UnkMapNameId result;
    const char* name;
    if (NameHas(transport, "AQUA-SANC"))
        name = "UsableTeleportX";
    else if (NameHas(transport, "LAB-CAV"))
        name = "UsableTeleportI";
    else if (NameHas(transport, "MAG-CAV1"))
        name = "UsableTeleportA";
    else if (NameHas(transport, "MAG-CAV2"))
        name = "UsableTeleportU";
    else if (NameHas(transport, "MAG-LAB"))
        name = "UsableTeleportE";
    else if (NameHas(transport, "MAG-FOR"))
        name = "UsableTeleportY";
    else if (NameHas(transport, "AQUA-FOR"))
        name = "UsableTeleportO";
    else
        return result;
    result = CStrId(name, true);
    return result;
}
