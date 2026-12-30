// Once the global manager exists and isn't ready (0x110 clear), a state at 0x448 of 1 or 2
// clears the counter at 0x44c; then the counter at 0x484 is cleared, the flag at 0x49b set and
// fn_71002f9460 called with 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAbility.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkSelf_710030c0c0.h"
#include "game/UnkTU2577.h"
#include "types.h"

void fn_710030c0c0(UnkSelf_710030c0c0* self) {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    if (reinterpret_cast<UnkSubAreaMgr_b190*>(manager)->field_0x110)
        return;
    if (self->state - 1 <= 1)
        self->field_0x44c = 0;
    self->field_0x484 = 0;
    self->field_0x49b = 1;
    fn_71002f9460(self, 0);
}
