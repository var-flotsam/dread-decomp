// UnkTU33: exit-time destructor of the unit's global of five callbacks (the fifth, then an array of four,
// last first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "game/UnkTU33.h"
#include "types.h"

// The global as the unit's static initialiser (fn_7100027890) declares it.
struct UnkMultiObj_0xe8 {
    void* vtable_0x0;
    u8 pad_0x8[0x18];
    UnkMultiObj_0xe8* self_0x20;
    u8 pad_0x28[8];
    void* vtable_0x30;
    u8 pad_0x38[0x18];
    void* self_0x50;
    u8 pad_0x58[8];
    void* vtable_0x60;
    u8 pad_0x68[0x18];
    void* self_0x80;
    u8 pad_0x88[8];
    void* vtable_0x90;
    u8 pad_0x98[0x18];
    void* self_0xb0;
    u8 pad_0xb8[8];
    void* vtable_0xc0;
    u8 pad_0xc8[0x18];
    void* self_0xe0;
};

void fn_7100027780(void*) {
    using Callback = std::function<void()>;
    Callback* callbacks = reinterpret_cast<Callback*>(&g_unk_7101d4ee20);
    callbacks[4].~Callback();
    for (int i = 4; i-- > 0;)
        callbacks[i].~Callback();
}
