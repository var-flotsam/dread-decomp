// UnkTU46: tells whether a pad button went down this frame (held now, not held the frame before).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPadButtons_b0232;

s32 fn_710006e7a4(UnkPadButtons_b0232* self, s32 button);

struct UnkButtonBits {
    u64 words[5];

    bool Test(s32 bit) const { return (words[bit / 64] & (1ull << (bit % 64))) != 0; }
};

struct UnkButtonBytes {
    u8 held[4];
    u8 pad_0x4[0x10];
};

struct UnkPadState {
    u8 pad_0x0[0x40];
    s32 slot;
    u8 pad_0x44[0x438 - 0x44];
    u32 prevSource[9];
    u32 curSource[9];
    u8 pad_0x480[0x8];
    UnkButtonBits sharedPrev;
    UnkButtonBits sharedCur;
    UnkButtonBits slotPrev[9];
    UnkButtonBits slotCur[8];
    u8 pad_0x780[0x20];
    UnkButtonBytes bytesPrev[9];
    UnkButtonBytes bytesCur[9];

    UnkButtonBits* Prev(u64 i) {
        return (prevSource[i] & 1) ? &slotPrev[i] : (prevSource[i] & 2) ? &sharedPrev : nullptr;
    }
    UnkButtonBits* Cur(u64 i) {
        return (curSource[i] & 1) ? &slotCur[i] : (curSource[i] & 2) ? &sharedCur : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkPadState, prevSource) == 0x438, "");
static_assert(__builtin_offsetof(UnkPadState, slotPrev) == 0x4d8, "");
static_assert(__builtin_offsetof(UnkPadState, slotCur) == 0x640, "");
static_assert(__builtin_offsetof(UnkPadState, bytesPrev) == 0x7a0, "");
static_assert(__builtin_offsetof(UnkPadState, bytesCur) == 0x854, "");

bool fn_710006e900(UnkPadState* self, s32 button, s32 mode) {
    if (mode != 0xfd && mode != 0)
        return false;
    s64 slot = self->slot;
    if (slot < 0)
        return false;
    u64 index = static_cast<u32>(slot);

    switch (button) {
    case -1: {
        UnkButtonBits* prev = self->Prev(index);
        UnkButtonBits* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        return prev->words[0] == 0 && cur->words[0] != 0;
    }
    case 0x400000:
        return !self->bytesPrev[slot].held[0] && self->bytesCur[slot].held[0];
    case 0x800000:
        return !self->bytesPrev[slot].held[1] && self->bytesCur[slot].held[1];
    case 0x1000000:
        return !self->bytesPrev[slot].held[2] && self->bytesCur[slot].held[2];
    case 0x2000000:
        return !self->bytesPrev[slot].held[3] && self->bytesCur[slot].held[3];
    case 0x4000000: {
        UnkButtonBits* prev = self->Prev(index);
        UnkButtonBits* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0x5000) == 0)
            return false;
        return !prev->Test(12) && !prev->Test(14);
    }
    case 0x8000000: {
        UnkButtonBits* prev = self->Prev(index);
        UnkButtonBits* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0xa000) == 0)
            return false;
        return !prev->Test(13) && !prev->Test(15);
    }
    default: {
        UnkButtonBits* prev = self->Prev(index);
        UnkButtonBits* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        s32 bit = fn_710006e7a4((UnkPadButtons_b0232*)self, button);
        return !prev->Test(bit) && cur->Test(bit);
    }
    }
}
