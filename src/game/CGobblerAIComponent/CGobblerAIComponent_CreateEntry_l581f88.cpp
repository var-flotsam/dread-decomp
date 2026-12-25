// CGobblerAIComponent's unit: creates an entry through the owner's entity manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGobblerAI_l581de0.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern char g_unk_71726e5130[];

void fn_7100581f88(UnkGobblerAI_l581de0* self) {
    UnkGobblerManager* manager = self->owner->manager;
    if (!manager)
        return;
    UnkGameManagerIdTable& table = GameManagerIdTable();
    manager->vt->Create(manager, g_unk_71726e5130 + 8, g_unk_71726e5130, &base::global::CStrId::Empty(),
                        &table.field_0x628, 0x180, 0, 1, 0, -1, nullptr, -1, 0, -1, false, false, true);
}
