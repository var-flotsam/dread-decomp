// CPlayerInfo unit (tools/tu_map.py unit 2592): fn_7100f0be58 sets (fn_710117662c) or resets
// (fn_7101178e08) entry 1 on the target at +0x220 of the player (fn_7100defcd4) and of the object at
// +0x10 of the game manager's +0x29a0 entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkOwner;
struct UnkActorTarget;
struct UnkPlayerInfo_ovb0071;

static inline void Apply_ovb0071(UnkActorTarget* target, bool flag) {
    if (flag)
        fn_710117662c(target, 1, 0, true, true, -1.0f);
    else
        fn_7101178e08(target, 1, 1, 1, -1.0f);
}

void fn_7100f0be58(UnkPlayerInfo_ovb0071* self, bool flag) {
    if (UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310)))
        Apply_ovb0071(static_cast<UnkActorTarget*>(player->field_0x220), flag);
    WeakHandle* entry = g_unk_7101d47310->field_0x29a0;
    if (entry) {
        if (UnkActor* owner = reinterpret_cast<UnkActor*>(entry->target))
            Apply_ovb0071(static_cast<UnkActorTarget*>(owner->field_0x220), flag);
    }
}
