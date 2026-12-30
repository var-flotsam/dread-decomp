// UnkTU46: tells whether a pad button went down this frame (held now, not held the frame before).
#include "base/UnkNoArg.h"
#include "types.h"

s32 fn_710006e7a4(UnkNoArg self, s32 button);

struct UnkButtonBits_l06ec54 {
    u64 words[5];

    bool Test(s32 bit) const { return ((1ull << (bit % 64)) & words[bit / 64]) != 0; }
};

struct UnkButtonBytes_l06ec54 {
    u8 held[4];
    u8 pad_0x4[0x10];
};

struct UnkPadState_l06ec54 {
    u8 pad_0x0[0x40];
    s32 slot;
    u8 pad_0x44[0x438 - 0x44];
    u32 prevSource[9];
    u32 curSource[9];
    u8 pad_0x480[0x8];
    UnkButtonBits_l06ec54 sharedPrev;
    UnkButtonBits_l06ec54 sharedCur;
    UnkButtonBits_l06ec54 slotPrev[9];
    UnkButtonBits_l06ec54 slotCur[8];
    u8 pad_0x780[0x20];
    UnkButtonBytes_l06ec54 bytesPrev[9];
    UnkButtonBytes_l06ec54 bytesCur[9];

    UnkButtonBits_l06ec54* Prev(u64 i) {
        u32 flags = prevSource[i];
        if (flags & 1)
            return &slotPrev[i];
        if (flags & 2)
            return &sharedPrev;
        return nullptr;
    }
    UnkButtonBits_l06ec54* Cur(u64 i) {
        u32 flags = curSource[i];
        if (flags & 1)
            return &slotCur[i];
        if (flags & 2)
            return &sharedCur;
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkPadState_l06ec54, prevSource) == 0x438, "");
static_assert(__builtin_offsetof(UnkPadState_l06ec54, slotPrev) == 0x4d8, "");
static_assert(__builtin_offsetof(UnkPadState_l06ec54, slotCur) == 0x640, "");
static_assert(__builtin_offsetof(UnkPadState_l06ec54, bytesPrev) == 0x7a0, "");
static_assert(__builtin_offsetof(UnkPadState_l06ec54, bytesCur) == 0x854, "");

bool fn_710006e900(UnkPadState_l06ec54* self, s32 button, s32 mode) {
    if (mode != 0xfd && mode != 0)
        return false;
    s32 slot = self->slot;
    if (slot < 0)
        return false;
    u32 index = slot;

    switch (button) {
    case 0x8000000: {
        UnkButtonBits_l06ec54* prev = self->Prev(index);
        UnkButtonBits_l06ec54* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0xa000) == 0)
            return false;
        return !prev->Test(13) && !prev->Test(15);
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
        UnkButtonBits_l06ec54* prev = self->Prev(index);
        UnkButtonBits_l06ec54* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0x5000) == 0)
            return false;
        return !prev->Test(12) && !prev->Test(14);
    }
    case -1: {
        UnkButtonBits_l06ec54* prev = self->Prev(index);
        UnkButtonBits_l06ec54* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        return prev->words[0] == 0 && cur->words[0] != 0;
    }
    default: {
        UnkButtonBits_l06ec54* prev = self->Prev(index);
        UnkButtonBits_l06ec54* cur = self->Cur(index);
        if (prev == nullptr || cur == nullptr)
            return false;
        s32 bit = fn_710006e7a4(UnkNoArg(), button);
        return !prev->Test(bit) && cur->Test(bit);
    }
    }
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
