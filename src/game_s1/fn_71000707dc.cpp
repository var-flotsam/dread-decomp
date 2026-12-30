// Destructors (complete and deleting) of a vibration player (vtable unk_7101a1a3a8, derived from
// nn::hid::VibrationPlayer) with two node connections at 0xf0 and 0x128 and a mutex at 0x1b0
// (finalized by fn_7100066918): fn_71000707dc and fn_7100070828. Called only through the vtable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/UnkMutex_7100066918.h"
#include "base/input/UnkHidVibration.h"
#include "types.h"

extern char unk_7101a1a3a8[];

struct UnkVibrationPlayer_71000707dc : nn::hid::VibrationPlayer {
    nn::hid::VibrationNodeConnection connection_0xf0;
    nn::hid::VibrationNodeConnection connection_0x128;
    u8 pad_0x160[0x50];
    UnkMutex_7100066918 mutex;

    ~UnkVibrationPlayer_71000707dc() { vtable = unk_7101a1a3a8 + 0x10; }
};

void fn_71000707dc(UnkVibrationPlayer_71000707dc* self) { self->~UnkVibrationPlayer_71000707dc(); }

void fn_7100070828(UnkVibrationPlayer_71000707dc* self) {
    self->~UnkVibrationPlayer_71000707dc();
    operator delete(self);
}
