// CChozoWarriorX attacks (ChangeWall fn_710048098c, Land fn_7100482a44, Spit fn_7100484a68): one
// identical "can start" test per class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CChozoWarriorAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGlaiveAI_A2_b70.h"
#include "reflected/CLifeComponent.h"
#include "types.h"

namespace {

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
inline bool UnkChozoWarriorXAttack_CanStart(char* self, void* arg, u32 mode) {
    if (!fn_7100493b00(self, arg, mode))
        return false;
    UnkActor* owner = OwnerActor(reinterpret_cast<CAttack*>(self));
    auto* life = static_cast<CLifeComponent*>(owner->field_0x1d0);
    if (life && !(life->fCurrentLife > 0.0f))
        return false;
    auto* ai = static_cast<UnkGlaiveAI_A2_b70*>(owner->field_0x240);
    if (!ai)
        return false;
    if (!fn_710009d50c(ai->vf_0x0(), fn_710048db44()))
        return false;
    return ai->actor->field_0x54 > ai->height + 50.0f;
}

}  // namespace

bool fn_710048098c(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
bool fn_7100482a44(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
bool fn_7100484a68(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
