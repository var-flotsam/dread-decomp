// CGun unit: from a non-empty name id, builds the ids "<name>0" and "<name>1" and stores them at
// +0x50 and +0x58.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkGunIds_l835dd8 {
    u8 pad_0x0[0x50];
    CStrId first;   // 0x50
    CStrId second;  // 0x58
};

// The id's string, counting the read.
inline const CRntString& IdString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

void fn_7100835dd8(UnkGunIds_l835dd8* self, const CStrId* name) {
    if (name->data == &g_string_pool->empty)
        return;

    const CRntString& text = IdString(*name);
    UnkBufferString<0x80, g_unk_7101a1b750> buffer;
    CRntString_Assign(buffer.Str(), &text);
    CRntString_AppendCString(buffer.Str(), "0");
    self->first.ReleaseAndTake(CStrId(*buffer.Str(), true));

    CRntString_Assign(buffer.Str(), &IdString(*name));
    CRntString_AppendCString(buffer.Str(), "1");
    self->second.ReleaseAndTake(CStrId(*buffer.Str(), true));
}
