// base::reflection unit (79): move constructor of a 0xb8-byte reflected value holding two string
// ids (+0x8/+0x88 cleared in the source) and a CStrId at +0x30 that is reset to the pool's empty
// string. The vtable at 0x7101a1b460 is a placeholder. Layout is offset-based.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflFunctionVtable.h"
#include "types.h"

char* fn_710009bb18(char* p0, char* p1) {
    char* r0_8 = (char*)g_unk_7101a1b460;
    char* r1_8 = (r0_8) + 16;
    *(u64*)((char*)(p0) + 0) = (u64)(u64)(r1_8);
    u64 r3_8 = (u64)*(u64*)((char*)(p1) + 8);
    *(u64*)((char*)(p0) + 8) = (u64)(u64)(r3_8);
    u32 r5_8 = (u32)*(u32*)((char*)(p1) + 16);
    *(u32*)((char*)(p0) + 16) = (u32)(u64)(r5_8);
    u32 r7_8 = (u32)*(u32*)((char*)(p1) + 20);
    *(u32*)((char*)(p0) + 20) = (u32)(u64)(r7_8);
    u32 r9_8 = (u32)*(u32*)((char*)(p1) + 24);
    *(u32*)((char*)(p0) + 24) = (u32)(u64)(r9_8);
    u8 r11_8 = (u8)*(u8*)((char*)(p1) + 28);
    *(u8*)((char*)(p0) + 28) = (u8)(u64)((u32)(u64)(r11_8));
    u32 r13_8 = (u32)*(u32*)((char*)(p1) + 32);
    *(u32*)((char*)(p0) + 32) = (u32)(u64)(r13_8);
    u64 r15_8 = (u64)*(u64*)((char*)(p1) + 40);
    *(u64*)((char*)(p0) + 40) = (u64)(u64)(r15_8);
    u64 r17_8 = (u64)*(u64*)((char*)(p1) + 48);
    *(u64*)(((char*)(p1) + 8) + 0) = (u64)(u64)(0);
    *(u64*)(((char*)(p1) + 8) + 8) = (u64)(u64)(0);
    *(u64*)((char*)(p0) + 48) = (u64)(u64)(r17_8);
    u64 r23_8 = (u64)&g_string_pool->empty;  // the moved-from CStrId becomes the empty string
    *(u64*)((char*)(p1) + 48) = (u64)(u64)(r23_8);
    u64 r25_8 = (u64)*(u64*)((char*)(p1) + 56);
    *(u64*)((char*)(p0) + 56) = (u64)(u64)(r25_8);
    u64 r27_8 = (u64)*(u64*)((char*)(p1) + 64);
    *(u64*)((char*)(p0) + 64) = (u64)(u64)(r27_8);
    u64 r29_8 = (u64)*(u64*)((char*)(p1) + 72);
    *(u64*)((char*)(p0) + 72) = (u64)(u64)(r29_8);
    u64 r31_8 = (u64)*(u64*)((char*)(p1) + 80);
    *(u64*)((char*)(p0) + 80) = (u64)(u64)(r31_8);
    u64 r33_8 = (u64)*(u64*)((char*)(p1) + 88);
    *(u64*)((char*)(p0) + 88) = (u64)(u64)(r33_8);
    u32 r35_8 = (u32)*(u32*)((char*)(p1) + 96);
    *(u32*)((char*)(p0) + 96) = (u32)(u64)(r35_8);
    u32 r37_8 = (u32)*(u32*)((char*)(p1) + 100);
    *(u32*)((char*)(p0) + 100) = (u32)(u64)(r37_8);
    u32 r39_8 = (u32)*(u32*)((char*)(p1) + 104);
    *(u32*)((char*)(p0) + 104) = (u32)(u64)(r39_8);
    u32 r41_8 = (u32)*(u32*)((char*)(p1) + 108);
    *(u32*)((char*)(p0) + 108) = (u32)(u64)(r41_8);
    u64 r43_8 = (u64)*(u64*)((char*)(p1) + 112);
    *(u64*)((char*)(p0) + 112) = (u64)(u64)(r43_8);
    *(u64*)(((char*)(p1) + 80) + 0) = (u64)(u64)(0);
    *(u64*)(((char*)(p1) + 80) + 8) = (u64)(u64)(0);
    *(u32*)((char*)(p1) + 96) = (u32)(u64)(0);
    u64 r45_8 = (u64)*(u64*)((char*)(p1) + 120);
    u32 r46_9 = (u32)*(u32*)((char*)(p1) + 128);
    *(u32*)((char*)(p0) + 128) = (u32)(u64)(r46_9);
    *(u64*)((char*)(p0) + 120) = (u64)(u64)(r45_8);
    u64 r52_8 = (u64)*(u64*)((char*)(p1) + 136);
    *(u64*)((char*)(p0) + 136) = (u64)(u64)(r52_8);
    u32 r54_8 = (u32)*(u32*)((char*)(p1) + 144);
    *(u32*)((char*)(p0) + 144) = (u32)(u64)(r54_8);
    u32 r56_8 = (u32)*(u32*)((char*)(p1) + 148);
    *(u32*)((char*)(p0) + 148) = (u32)(u64)(r56_8);
    u32 r58_8 = (u32)*(u32*)((char*)(p1) + 152);
    *(u32*)((char*)(p0) + 152) = (u32)(u64)(r58_8);
    u8 r60_8 = (u8)*(u8*)((char*)(p1) + 156);
    *(u8*)((char*)(p0) + 156) = (u8)(u64)((u32)(u64)(r60_8));
    u32 r62_8 = (u32)*(u32*)((char*)(p1) + 160);
    *(u32*)((char*)(p0) + 160) = (u32)(u64)(r62_8);
    u64 r64_8 = (u64)*(u64*)((char*)(p1) + 168);
    *(u64*)((char*)(p0) + 168) = (u64)(u64)(r64_8);
    u32 r66_8 = (u32)*(u32*)((char*)(p1) + 176);
    *(u64*)(((char*)(p1) + 136) + 0) = (u64)(u64)(0);
    *(u64*)(((char*)(p1) + 136) + 8) = (u64)(u64)(0);
    *(u32*)((char*)(p0) + 176) = (u32)(u64)(r66_8);
    return p0;
}
