// media::CAtkSoundStream's unit (tools/tu_map.py, unit 318): fn_710021b2ac, the entry of the
// "AtkSoundStream Thread" (started by fn_710021b09c), waits until the stream's state at +0x1e4,
// read with acquire ordering, reaches 3, sleeping 10 between reads (fn_71000810b0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU58.h"
#include "types.h"

struct UnkAtkSoundStream_ovb0008 {
    u8 pad_0x0[0x1e4];
    s32 state;  // 0x1e4
};

void CAtkSoundStream_ThreadWaitForState3(UnkAtkSoundStream_ovb0008* self) {
    while (__atomic_load_n(&self->state, __ATOMIC_ACQUIRE) != 3)
        fn_71000810b0(10);
}
