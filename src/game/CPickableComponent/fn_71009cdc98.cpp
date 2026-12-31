// CPickableComponent unit (tools/tu_map.py): whether `actor` may pick the item up. Only the player
// (fn_7100dec788 of the game manager) may, and not while its life component, when it has one, is in
// state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CLifeComponent.h"
#include "types.h"

bool fn_71009cdc98(void* self, UnkActor* actor) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (reinterpret_cast<UnkActor*>(player) == actor && actor->field_0x1b8)
        return static_cast<CLifeComponent*>(actor->field_0x1b8)->state != 2;
    return player == reinterpret_cast<UnkPlayer*>(actor);
}
