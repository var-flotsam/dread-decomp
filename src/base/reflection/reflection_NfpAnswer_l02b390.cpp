// Unit 36 of tools/tu_map.py: a state handler of the NFP worker's machine. Once the worker's event fired it
// picks the next state and result code from the request's word at +0x2e4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "../../../src/base/UnkUnit36/UnkUnit36_Nfp.h"
#include "game/UnkTU36.h"
#include "types.h"

// Moves the machine to `state`, starting it afresh.
static inline void EnterState(UnkUnit36Machine& machine, s32 state) {
    machine.state = state;
    machine.field_0x218 = 0;
    machine.field_0x21c = 0;
}

void fn_710002b390() {
    UnkUnit36Request& request = g_unk_7101d4f508;
    if (!nn::os::TryWaitEvent(UnkUnit36RequestEvent(request)))
        return;
    UnkUnit36Machine& machine = UnkUnit36GetMachine();
    u32 kind = request.field_0x2e4;
    switch (kind) {
    default:
        EnterState(machine, 0x17);
        switch (kind) {
        case 3:
            machine.field_0x8 = 0xc073;
            break;
        case 5:
            machine.field_0x8 = 0x8073;
            break;
        default:
            machine.field_0x8 = 0x8073;
            break;
        }
        break;
    case 0:
    case 1:
    case 2:
        EnterState(machine, 9);
        break;
    }
}
