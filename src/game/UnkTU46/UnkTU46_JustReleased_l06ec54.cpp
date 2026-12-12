// UnkTU46: tells whether a pad button was let go this frame (held the frame before, not held now).
// Names and layouts are placeholders.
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

    UnkButtonBits* Prev(u32 i) {
        if (prevSource[i] & 1)
            return &slotPrev[i];
        if (prevSource[i] & 2)
            return &sharedPrev;
        return nullptr;
    }
    UnkButtonBits* Cur(u32 i) {
        if (curSource[i] & 1)
            return &slotCur[i];
        if (curSource[i] & 2)
            return &sharedCur;
        return nullptr;
    }

    // Same lookups, written as "shared unless the slot has its own".
    UnkButtonBits* PrevOrShared(u32 i) {
        u32 source = prevSource[i];
        UnkButtonBits* bits = nullptr;
        if (source & 2)
            bits = &sharedPrev;
        if (source & 1)
            bits = &slotPrev[i];
        return bits;
    }
    UnkButtonBits* CurOrShared(u32 i) {
        u32 source = curSource[i];
        UnkButtonBits* bits = nullptr;
        if (source & 2)
            bits = &sharedCur;
        if (source & 1)
            bits = &slotCur[i];
        return bits;
    }
};
static_assert(__builtin_offsetof(UnkPadState, prevSource) == 0x438, "");
static_assert(__builtin_offsetof(UnkPadState, slotPrev) == 0x4d8, "");
static_assert(__builtin_offsetof(UnkPadState, slotCur) == 0x640, "");
static_assert(__builtin_offsetof(UnkPadState, bytesPrev) == 0x7a0, "");
static_assert(__builtin_offsetof(UnkPadState, bytesCur) == 0x854, "");

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_710006ec54(UnkPadState* self, s32 button, s32 mode) {
    if (mode != 0xfd && mode != 0)
        return false;
    s64 slot = self->slot;
    if (slot < 0)
        return false;
    u32 index = slot;

    switch (button) {
    case -1: {
        UnkButtonBits* prev = self->PrevOrShared(slot);
        UnkButtonBits* cur = self->CurOrShared(slot);
        if (prev == nullptr || cur == nullptr)
            return false;
        return prev->words[0] != 0 && cur->words[0] == 0;
    }
    case 0x400000:
        return self->bytesPrev[slot].held[0] && !self->bytesCur[slot].held[0];
    case 0x800000:
        return self->bytesPrev[slot].held[1] && !self->bytesCur[slot].held[1];
    case 0x1000000:
        return self->bytesPrev[slot].held[2] && !self->bytesCur[slot].held[2];
    case 0x2000000:
        return self->bytesPrev[slot].held[3] && !self->bytesCur[slot].held[3];
    case 0x4000000: {
        UnkButtonBits* prev = self->PrevOrShared(slot);
        UnkButtonBits* cur = self->CurOrShared(slot);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0x5000) != 0)
            return false;
        return prev->Test(12) || prev->Test(14);
    }
    case 0x8000000: {
        UnkButtonBits* prev = self->Prev(slot);
        UnkButtonBits* cur = self->Cur(slot);
        if (prev == nullptr || cur == nullptr)
            return false;
        if ((cur->words[0] & 0xa000) != 0)
            return false;
        return prev->Test(13) || prev->Test(15);
    }
    default: {
        UnkButtonBits* prev = self->Prev(slot);
        UnkButtonBits* cur = self->Cur(slot);
        if (prev == nullptr || cur == nullptr)
            return false;
        s32 bit = fn_710006e7a4((UnkPadButtons_b0232*)self, button);
        return prev->Test(bit) && !cur->Test(bit);
    }
    }
}
