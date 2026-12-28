// CChozoWarriorX attacks (ChangeWall fn_710048098c, Land fn_7100482a44, Spit fn_7100484a68): one
// identical "can start" test per class.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoWarriorAttack.h"
#include "types.h"

namespace {

// `arg` and `mode` (x1, w2) reach the base check untouched in the original (tools/forwarded_args.py).
inline bool UnkChozoWarriorXAttack_CanStart(char* self, void* arg, u32 mode) {
    if (!fn_7100493b00(self, arg, mode))
        return false;
    char* owner = *reinterpret_cast<char**>(self + 0x8);
    char* a = *reinterpret_cast<char**>(owner + 0x1d0);
    if (a && !(*reinterpret_cast<float*>(a + 0x54) > 0.0f))
        return false;
    base::reflection::ReflectedObject* o = *reinterpret_cast<base::reflection::ReflectedObject**>(owner + 0x240);
    if (!o)
        return false;
    if (!fn_710009d50c(o->refl_GetDynamicClass(), fn_710048db44()))
        return false;
    char* p = reinterpret_cast<char*>(o);
    char* b = *reinterpret_cast<char**>(p + 0x30);
    return *reinterpret_cast<float*>(b + 0x54) > *reinterpret_cast<float*>(p + 0x149a4) + 50.0f;
}

}  // namespace

bool fn_710048098c(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
bool fn_7100482a44(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
bool fn_7100484a68(char* self, void* arg, u32 mode) { return UnkChozoWarriorXAttack_CanStart(self, arg, mode); }
