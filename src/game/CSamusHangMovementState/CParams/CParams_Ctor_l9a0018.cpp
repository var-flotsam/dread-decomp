// CSamusHangMovementState::CParams constructor: builds the samus params base, sets the two vtables
// and clears the state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusHangMovementState/CParams.h"
#include "game/CSamusMovementState/CParams.h"
#include "types.h"

struct UnkClear14 {
    u8 bytes[14];
};
struct UnkClear11 {
    u8 bytes[11];
};

struct UnkHangParams_l9a0018 {
    void** vtable;
    u8 pad_0x8[8];
    u32 field_0x10;
    u8 pad_0x14[0x174];
    void** field_0x188;
    u64 field_0x190;
    u64 field_0x198;
    u64 field_0x1a0;
    u64 field_0x1a8;
    u32 field_0x1b0;
    u8 pad_0x1b4[4];
    u64 field_0x1b8;
    u8 pad_0x1c0[4];
    UnkClear14 field_0x1c4;
    u8 pad_0x1d2[2];
    UnkClear11 field_0x1d4;
    u8 pad_0x1df;
    u64 field_0x1e0;
};
static_assert(__builtin_offsetof(UnkHangParams_l9a0018, field_0x1e0) == 0x1e0, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71009a0018(UnkHangParams_l9a0018* self) {
    fn_71009b06dc(reinterpret_cast<UnkSamusParams_l9b06dc*>(self));
    self->vtable = g_unk_7101a87000 + 2;
    self->field_0x188 = g_unk_7101a87000 + 0x180 / 8;
    self->field_0x190 = 0;
    self->field_0x198 = 0;
    self->field_0x1a0 = 0;
    self->field_0x1a8 = 0;
    self->field_0x1b0 = 0;
    self->field_0x1b8 = 0;
    self->field_0x1c4 = UnkClear14();
    self->field_0x1d4 = UnkClear11();
    self->field_0x1e0 = 0;
    self->field_0x10 = 6;
}
