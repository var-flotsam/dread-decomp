// Unit 182 of tools/tu_map.py (the graphics device layer): makes `layout` current together with a second
// layout whose buffers are bound after its own. Names and layouts are placeholders.
#include "game/UnkTU172.h"
#include "game/UnkTU176.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkVertexLayout_l161fd0.h"
#include "types.h"

extern void (*g_unk_716e29b818)(void* context, u32 binding, u64 address, u64 size);
extern void (*g_unk_716e29b800)(void* context, u32 count, void* block);
extern void (*g_unk_716e29b808)(void* context, u32 count, void* block);

extern UnkVertexLayout_l161fd0* g_unk_716e34ae10;  // the current layout
extern u32 g_unk_716e34ae0c;                        // the next binding index

// Rebuilds the states of `self` for use together with `other`.
void fn_7100162530(UnkVertexLayout_l161fd0* self, UnkVertexLayout_l161fd0* other);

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

void fn_7100162330(UnkVertexLayout_l161fd0* self, UnkVertexLayout_l161fd0* other) {
    if (!other)
        fn_7100161800(self);
    if (self) {
        fn_7100162530(self, other);
        g_unk_716e34ae0c = 0;
        BindBuffers(self);
        BindBuffers(other);
        BindAttribState(fn_7100153d50(), self->max_location + 1, self->attribs);
        BindStreamState(fn_7100153d50(), g_unk_716e34ae0c, self->streams);
    }
    g_unk_716e34ae10 = self;
}
