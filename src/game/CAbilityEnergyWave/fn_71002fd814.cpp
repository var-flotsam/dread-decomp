// Gives the holder (a handle slot) a weak reference when it has none or the one it has lost its target: the holder's
// handle is made to refer to the weak handle of the object fn_7100303054 finds in the owner (a
// refl_FindTyped instantiation, src/reflection_statics/), or to nothing when there is no such object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityEnergyWave.h"
#include "game_s2/WeakHandle.h"

void fn_71002fd814(void* owner, WeakHandle** holder) {
    if (!*holder || !(*holder)->target) {
        UnkWeakTarget* target = fn_7100303054(owner);
        WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
        AssignRef(holder, handle);
    }
}
