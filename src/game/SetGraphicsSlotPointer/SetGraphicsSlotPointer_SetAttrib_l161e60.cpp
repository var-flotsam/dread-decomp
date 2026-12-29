// Unit 182 (tools/tu_map.py): sets one attribute slot of a graphics buffer, taking a slot record from the shared pool
// the first time; copies the data into the buffer's mapping and derives the slot's type from the format.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "game/UnkTU182.h"
#include "types.h"

struct UnkGfxBufferAttrib {
    u32 kind;
    u8 pad_0x4[4];
    const void* data;
    u32 offset;
    u32 size;
    u32 field_0x18;
    u32 type;
    u64 field_0x20;
    u32 format;
    u32 index;
};

struct UnkGfxBuffer252 {
    const u8* base;
    u8* mapping;
    u8 pad_0x10[8];
    u32 attrib_count;
    u8 pad_0x1c[8];
    u32 flags;
    u32 attrib_mask;
    u8 pad_0x2c[0xc];
    UnkGfxBufferAttrib* attribs[16];
};

extern UnkGfxBufferAttrib* g_unk_716e2cae08[];  // the pool's records
extern u32 g_unk_716e34ae08;                    // how many are in use

// CLEANUP(steering): barrier: keeps the load of buffer->base after its store on both paths
void fn_7100161e60(UnkGfxBuffer252* buffer, u32 kind, u32 a, u32 offset, u32 format, const void* data, u32 size,
                   u32 b) {
    if (!buffer)
        return;
    UnkGfxBufferAttrib* attrib = buffer->attribs[kind];
    if (!attrib) {
        attrib = g_unk_716e2cae08[g_unk_716e34ae08];
        attrib->kind = kind;
        attrib->data = nullptr;
        attrib->offset = 0;
        attrib->size = 0;
        attrib->field_0x18 = 0;
        attrib->type = 0x16;
        attrib->field_0x20 = 0;
        attrib->format = 0;
        const u32 index = g_unk_716e34ae08;
        attrib->index = index;
        buffer->attribs[kind] = attrib;
        g_unk_716e34ae08 = index + 1;
        ++buffer->attrib_count;
        buffer->attrib_mask = buffer->attrib_mask | 1 << kind;
    }
    attrib->offset = offset;
    attrib->size = size;
    if (buffer->flags & 1) {
        if (buffer->flags & 4) {
            if (data)
                buffer->base = static_cast<const u8*>(data);
            // The original reads the base again on both paths.
            asm volatile("" ::: "memory");
            attrib->data = buffer->base + (offset & ~3u);
        } else {
            attrib->data = data;
        }
        if (buffer->mapping && attrib->data)
            memcpy(buffer->mapping + offset, attrib->data, size);
    }
    attrib->field_0x18 = a;
    attrib->format = format;
    if ((format & 0xffff) == 4) {
        attrib->type = 0x25;
        return;
    }
    switch (format >> 16) {
    case 1:
        attrib->type = 0xa;
        break;
    case 2:
        attrib->type = 0x16;
        break;
    case 3:
        attrib->type = 0x22;
        break;
    case 4:
        attrib->type = 0x2e;
        break;
    }
}
