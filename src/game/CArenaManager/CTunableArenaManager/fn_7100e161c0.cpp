// CArenaManager::CTunableArenaManager's unit (tools/tu_map.py, unit 2558): finds the object named "TG"
// followed by a name without its first two characters, through the game manager's id lookup.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CArenaManager/CTunableArenaManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;

using UnkNameBuffer_le161c0 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// The object the manager holds under the key of `name` (its CRC-64), looked up with `flags`.
inline void* FindByName_le161c0(UnkGameManager* manager, u32 flags_value, const CRntString* name) {
    u64 id;
    fn_7100066630(&id, name);
    alignas(8) u32 flags = flags_value;
    return fn_7100deba8c(manager, &id, &flags);
}

void* fn_7100e161c0(UnkNoArg, const base::global::CStrId& id) {
    UnkNameBuffer_le161c0 text("TG");
    {
        ++id.data->reads;
        const CRntString& name = id.data->String();
        u32 restLength = name.length - 2;
        const char* rest = name.data + 2;
        UnkNameBuffer_le161c0 suffix;
        CRntString_AssignPrefix(suffix.Str(), rest, restLength);
        CRntString_Append(text.Str(), suffix.Str());
    }

    void* found = FindByName_le161c0(g_unk_7101d47310, g_unk_71727bebb8, text.Str());
    return found ? fn_7100d7842c(found) : nullptr;
}
