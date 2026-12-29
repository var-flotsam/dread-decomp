#pragma once

// The members of the sound system (base/snd/UnkSoundSystemATK.h has its command queue).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>
#include "base/BlockFreeList.h"
#include "base/UnkChainedMap.h"
#include "base/global/CRntVector.h"
#include "game/UnkSndChannelFade_l0ff4e4.h"
#include "types.h"

// A sub-object at 0x278 whose constructor (fn_71001045c0) builds the array at its +8.
struct UnkSoundSub_0x278 {
    u8 pad_0x0[0x30];
    s32 field_0x30[0x13];
    s32 field_0x7c[8];
    s32 field_0x9c[11];
};
void fn_71001045c0(UnkSoundSub_0x278* self);

// The members from 0x388: a word, the block free list and an array.
struct UnkSoundSub_0x388 {
    u64 field_0x0;
    u8 pad_0x8[8];
    BlockFreeList list;
    base::global::CRntVector<u64> field_0x38;
};

// What the constructor and fn_71000f7800 set (placeholder names; the command queue of
// base/snd/UnkSoundSystemATK.h lies between 0x500 and 0x400788 and the constructor leaves it alone).
struct UnkSoundSystemMembers {
    UnkChainedMap field_0x0;
    void* field_0x48;
    void* field_0x50;
    void* field_0x58;
    void* field_0x60;
    void* field_0x68;
    u8 pad_0x70[8];
    void* field_0x78;
    void* field_0x80;
    void* field_0x88;
    void* field_0x90;
    void* field_0x98;
    f32 field_0xa0[3];
    f32 field_0xac[3];
    f32 field_0xb8[3];
    f32 field_0xc4[3];
    bool field_0xd0;
    bool field_0xd1;
    u8 pad_0xd2[2];
    f32 field_0xd4;
    f32 field_0xd8;
    u32 field_0xdc;
    f32 field_0xe0;
    f32 field_0xe4;
    u32 field_0xe8;
    u8 pad_0xec[4];
    u32 field_0xf0;
    UnkSndChannelFade_l0ff4e4 field_0xf4[8];
    f32 field_0x194[8];
    f32 field_0x1b4[8];
    f32 field_0x1d4[8];
    f32 field_0x1f4[8];
    u8 pad_0x214[0x64];
    UnkSoundSub_0x278 field_0x278;
    bool field_0x340[7];
    bool field_0x347;
    u32 field_0x348;
    s32 field_0x34c[8];
    bool field_0x36c;
    u8 pad_0x36d[3];
    u32 field_0x370;
    u8 pad_0x374[4];
    f32 field_0x378;
    u8 pad_0x37c[4];
    u32 field_0x380;
    u8 pad_0x384[4];
    UnkSoundSub_0x388 field_0x388;
    u8 pad_0x3e8[8];
    base::global::CRntVector<u64> field_0x3f0;
    base::global::CRntVector<u64> field_0x418;
    base::global::CRntVector<u64> field_0x440;
    base::global::CRntVector<u64> field_0x468;
    base::global::CRntVector<u64> field_0x490;
    UnkChainedMap field_0x4b8;
    s32 field_0x500;
    s32 field_0x504;
    s32 field_0x508;
    s32 field_0x50c;
    s32 field_0x510;
    s32 field_0x514;
    s32 field_0x518;
    s32 field_0x51c;
    u8 pad_0x520[0x400000];
    u32 field_0x400520;
    u32 field_0x400524;
    nn::os::MutexType field_0x400528;
    nn::os::MutexType field_0x400548;
    nn::os::MutexType field_0x400568;
    void* field_0x400588[0x40];
    UnkChainedMap field_0x400788;
    UnkChainedMap field_0x4007d0;  // the streams (fn_71000fe1f8 walks it)
    base::global::CRntVector<u64> field_0x400818;
    base::global::CRntVector<u64> field_0x400840;
    u8 pad_0x400868[8];
    u64 field_0x400870;
    u64 field_0x400878;
};
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x278) == 0x278, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x388) == 0x388, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x4b8) == 0x4b8, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x400818) == 0x400818, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x400870) == 0x400870, "UnkSoundSystemMembers layout");
