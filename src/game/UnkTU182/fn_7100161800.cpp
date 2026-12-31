// Unit 182 of tools/tu_map.py (the graphics device layer): makes `object` the current one. Unless it
// already is, it is prepared, each of its 16 buffers in use is bound through a callback at the next
// binding index, and its two blocks are passed on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/SetGraphicsSlotPointer.h"
#include "game/UnkTU172.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkVertexLayout_l161fd0.h"
#include "types.h"
#include "game/UnkTU176.h"

// The device's calls, through the pointers loaded for them.
static inline u64 BufferAddress(void* buffer) {
    return g_unk_716e29b088(buffer);
}
static inline void BindVertexBuffer(void* context, u32 binding, u64 address, u64 size) {
    g_unk_716e29b818(context, binding, address, size);
}
static inline void BindAttribState(void* context, u32 count, void* attribs) {
    g_unk_716e29b800(context, count, attribs);
}
static inline void BindStreamState(void* context, u32 count, void* streams) {
    g_unk_716e29b808(context, count, streams);
}

// Binds each buffer in use of `layout` at the next binding index.
static inline void BindBuffers(UnkVertexLayout_l161fd0* layout) {
    u64 base = BufferAddress(layout->memory);
    for (u32 i = 0; i < 16; ++i) {
        UnkVertexElement_l161fd0* buffer = layout->elements[i];
        if (buffer && fn_710015e950(i) >= 0) {
            if (!(layout->flags & 4)) {
                BindVertexBuffer(fn_7100153d50(), g_unk_716e34ae0c, base + buffer->offset, buffer->size);
            } else {
                u32 size = layout->total_size - buffer->offset;
                BindVertexBuffer(fn_7100153d50(), g_unk_716e34ae0c, base + buffer->offset, size);
            }
            ++g_unk_716e34ae0c;
        }
    }
}

void fn_7100161800(void* object) {
    UnkVertexLayout_l161fd0* self = static_cast<UnkVertexLayout_l161fd0*>(object);
    if (self) {
        if (reinterpret_cast<UnkVertexLayout_l161fd0*>(g_unk_716e34ae10) == self)
            return;
        fn_7100161fd0(self);
        g_unk_716e34ae0c = 0;
        BindBuffers(self);
        BindAttribState(fn_7100153d50(), self->max_location + 1, self->attribs);
        BindStreamState(fn_7100153d50(), g_unk_716e34ae0c, self->streams);
        g_unk_716e34ae10 = reinterpret_cast<u64>(self);
    } else {
        g_unk_716e34ae10 = 0;
    }
}
