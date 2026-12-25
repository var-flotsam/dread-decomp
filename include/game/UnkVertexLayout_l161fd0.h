#pragma once

// A vertex layout of the device layer (tools/tu_map.py unit 182): up to 16 bound elements (vertex
// buffers), the NVN attribute and stream states built from them (fn_7100161fd0), and the memory the
// buffers live in. fn_7100161800 makes one current.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNvnVertexAttribState {
    u32 data;
};

struct UnkNvnVertexStreamState {
    u64 data;
};

// An element's type (1 is two bytes per component, 2 and 3 four) and component count.
struct UnkVertexFormat_l161fd0 {
    u16 type;
    u16 count;
};

// A bound element: where its buffer starts in the layout's memory, its size, its stride and format.
struct UnkVertexElement_l161fd0 {
    u8 pad_0x0[0x10];
    u32 offset;  // 0x10
    u32 size;    // 0x14
    u32 stride;  // 0x18: 0 when the format gives it
    s32 format;  // 0x1c: the NVN format
    u8 pad_0x20[0x8];
    UnkVertexFormat_l161fd0 layout;  // 0x28
};

struct UnkVertexLayout_l161fd0 {
    u8 pad_0x0[0x1c];
    u32 total_size;  // 0x1c
    u8 pad_0x20[0x4];
    u8 flags;  // 0x24: 4, each buffer runs to the end of the memory
    u8 pad_0x25[0x7];
    u32 stream_count;                         // 0x2c
    u32 max_location;                         // 0x30
    u8 pad_0x34[0x4];
    UnkVertexElement_l161fd0* elements[16];  // 0x38
    UnkNvnVertexAttribState attribs[16];      // 0xb8
    UnkNvnVertexStreamState streams[16];      // 0xf8
    u8 memory[0x8];                           // 0x178
};
static_assert(__builtin_offsetof(UnkVertexLayout_l161fd0, attribs) == 0xb8, "layout");
static_assert(__builtin_offsetof(UnkVertexLayout_l161fd0, streams) == 0xf8, "layout");
static_assert(__builtin_offsetof(UnkVertexLayout_l161fd0, memory) == 0x178, "layout");

// Rebuilds the layout's NVN attribute and stream states from its elements.
void fn_7100161fd0(UnkVertexLayout_l161fd0* self);
