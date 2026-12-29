#pragma once

// A path query (tools/tu_map.py unit 1130, no class name), as its constructor fn_7100706818 builds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPathOwner_b67a4d {
    void** vtable;
    bool IsActive() { return reinterpret_cast<bool (*)(UnkPathOwner_b67a4d*)>(vtable[0x80 / 8])(this); }
};

struct UnkPathPoint_b67a4 {
    f32 x, y, z;
};

struct UnkPathNode_b67a4 {
    u8 pad_0x0[0x1a];
    s16 field_0x1a;
    u8 pad_0x1c[0x8];
    UnkPathPoint_b67a4 point;  // 0x24
    u8 pad_0x30[0x6];
    s16 field_0x36;
    u8 pad_0x38[0xe8];
};
static_assert(sizeof(UnkPathNode_b67a4) == 0x120, "UnkPathNode_b67a4 layout");

#pragma pack(push, 4)
struct UnkPathList_b67a4 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual void vf_3();
    virtual void vf_4();
    virtual u32 vf_5();
    u32 count;                     // 0x8
    UnkPathNode_b67a4 nodes[250];  // 0xc
};
#pragma pack(pop)

struct UnkQueryPath_nq41 {
    void* field_0x0;
    bool field_0x8;
    u8 pad_0x9[7];
    UnkPathList_b67a4 field_0x10;
    u8 pad_0x1195c[0x12a88 - 0x10 - sizeof(UnkPathList_b67a4)];
};
static_assert(__builtin_offsetof(UnkQueryPath_nq41, field_0x10) == 0x10, "UnkQueryPath_nq41 layout");
static_assert(sizeof(UnkQueryPath_nq41) == 0x12a88, "UnkQueryPath_nq41 layout");

struct UnkSelf_nq41;

struct UnkListenerA_nq41 {
    void** vtable;
    f32 field_0x8;
    u8 pad_0xc[0xc];
    UnkSelf_nq41* owner;  // 0x18
    u8 field_0x20;
};

struct UnkListenerB_nq41 {
    void** vtable;
    f32 field_0x8;
    u8 pad_0xc[0xc];
    UnkSelf_nq41* owner;  // 0x18
};

struct UnkSelf_nq41 {
    void** vtable;
    u64 field_0x8;
    UnkPathOwner_b67a4d* owner;  // 0x10
    u64 field_0x18;
    u64 field_0x20;
    u64 field_0x28;
    UnkQueryPath_nq41 path_0x30;
    UnkQueryPath_nq41 path_0x12ab8;
    UnkQueryPath_nq41 path_0x25540;
    u32 field_0x37fc8;
    u32 field_0x37fcc;
    u32 field_0x37fd0;
    u32 field_0x37fd4;
    u32 field_0x37fd8;
    u8 field_0x37fdc;
    u8 pad_0x37fdd[3];
    u64 field_0x37fe0;
    u64 field_0x37fe8;
    u64 field_0x37ff0;
    UnkListenerA_nq41 listener_a;  // 0x37ff8
    UnkListenerB_nq41 listener_b;  // 0x38020
};
static_assert(__builtin_offsetof(UnkSelf_nq41, field_0x37fc8) == 0x37fc8, "UnkSelf_nq41 layout");
