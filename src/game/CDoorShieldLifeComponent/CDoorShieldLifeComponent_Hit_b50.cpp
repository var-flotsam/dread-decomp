// CDoorShieldLifeComponent unit (tools/tu_map.py, the name from reflection): runs the base step
// (fn_710115fe1c), passes the game manager's blackboard (+0x968) to virtual slot 0x140, then, when the
// actor at +0x30 has its flag at +0x1b5 set, sends message 0xa6a4b8f65b760be7 to what it resolves to
// (fn_71002b3b84, fn_71009c0f1c); otherwise it runs fn_71008de628.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLifeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioLinks_l1a3a5c.h"
#include "game/UnkTU372.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CDoorShieldLifeComponent.h"
#include "types.h"

void fn_71008de628(char* self);

void fn_71008de5a8(char* self) {
    fn_710115fe1c(self);
    void* blackboard = &g_unk_7101d47310->field_0x968;
    using Fn = void (*)(char*, void*);
    (*reinterpret_cast<Fn**>(self))[0x140 / 8](self, blackboard);
    auto* actor =
        reinterpret_cast<UnkScenarioActor_l1a3574*>(reinterpret_cast<CDoorShieldLifeComponent*>(self)->entity);
    if (!actor->field_0x1b5) {
        fn_71008de628(self);
        return;
    }
    if (void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(actor)))
        fn_71009c0f1c(target, 0xa6a4b8f65b760be7);
}
