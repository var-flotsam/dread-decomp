// CCharacterMovement unit (tools/tu_map.py, the name from reflection): keeps a weak handle (+0x398) to
// `target` (fn_7100d78378), or none when there is no target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCharacterMovementTarget {
    u8 unk_0x0[0x398];
    WeakHandle* handle;
};

void CCharacterMovement_SetWeakTarget(UnkCharacterMovementTarget* self, UnkWeakTarget* target) {
    AssignRef(&self->handle, target ? fn_7100d78378(target) : nullptr);
}
