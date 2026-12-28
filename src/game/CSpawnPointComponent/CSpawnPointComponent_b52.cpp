// CSpawnPointComponent unit (tools/tu_map.py, the name from reflection).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/operator_new.h"
#include "types.h"

struct UnkActorDefFactory;

struct UnkSpawnDefHolder_b52 {
    u8 pad_0x0[0x48];
    base::global::CStrId type;  // 0x48
    UnkSpawnDefRef_b52 def;     // 0x50
};

// Loads the actor definition `type` names (under the default allocator lock) when its id is set.
void fn_710112b96c(UnkSpawnDefHolder_b52* self) {
    if (self->type.data == &g_string_pool->empty)
        return;
    fn_71000839c0(true);
    self->def = fn_71011938bc(g_unk_71726a0220, &self->type, &g_empty_file_path_id);
    fn_7100083a10();
}
