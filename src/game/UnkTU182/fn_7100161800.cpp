// Unit 182 of tools/tu_map.py (the graphics device layer): makes `object` the current one. Unless it
// already is, it is prepared, each of its 16 buffers in use is bound through a callback at the next
// binding index, and its two blocks are passed on. Names and layouts are placeholders.
#include "game/UnkTU172.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkVertexLayout_l161fd0.h"
#include "types.h"
#include "game/UnkTU176.h"

extern void (*g_unk_716e29b818)(void* context, u32 binding, u64 address, u64 size);
extern void (*g_unk_716e29b800)(void* context, u32 count, void* block);
extern void (*g_unk_716e29b808)(void* context, u32 count, void* block);

extern UnkVertexLayout_l161fd0* g_unk_716e34ae10;  // the current layout
extern u32 g_unk_716e34ae0c;                        // the next binding index

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100161800(void* object) {
    UnkVertexLayout_l161fd0* self = static_cast<UnkVertexLayout_l161fd0*>(object);
    if (self) {
        if (g_unk_716e34ae10 == self)
            return;
        fn_7100161fd0(self);
        g_unk_716e34ae0c = 0;
        u64 base = g_unk_716e29b088(self->memory);
        for (u64 i = 0; i < 16; ++i) {
            UnkVertexElement_l161fd0* buffer = self->elements[i];
            if (buffer && fn_710015e950(i) >= 0) {
                if (self->flags & 4) {
                    u32 size = self->total_size - buffer->offset;
                    void* context = fn_7100153d50();
                    g_unk_716e29b818(context, g_unk_716e34ae0c, base + buffer->offset, size);
                } else {
                    void* context = fn_7100153d50();
                    g_unk_716e29b818(context, g_unk_716e34ae0c, base + buffer->offset, buffer->size);
                }
                ++g_unk_716e34ae0c;
            }
        }
        void* context = fn_7100153d50();
        g_unk_716e29b800(context, self->max_location + 1, self->attribs);
        context = fn_7100153d50();
        g_unk_716e29b808(context, g_unk_716e34ae0c, self->streams);
    }
    g_unk_716e34ae10 = self;
}
