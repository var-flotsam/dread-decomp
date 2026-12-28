// Unit 182 (the device layer): rebuilds a vertex layout's NVN states from its own elements (per vertex)
// and a second layout's elements (per instance, divisor 1); without a second layout it rebuilds as
// fn_7100161fd0 does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU181.h"
#include "game/UnkVertexLayout_l161fd0.h"
#include "types.h"

// NVN entry points (reached through the GOT).
extern void (*g_unk_716e29b6f0)(UnkNvnVertexAttribState* state);  // set defaults
extern void (*g_unk_716e29b6f8)(UnkNvnVertexAttribState* state, s32 format, s64 offset);
extern void (*g_unk_716e29b700)(UnkNvnVertexAttribState* state, s32 stream);
extern void (*g_unk_716e29b718)(UnkNvnVertexStreamState* state);  // set defaults
extern void (*g_unk_716e29b720)(UnkNvnVertexStreamState* state, s32 stride);
extern void (*g_unk_716e29b728)(UnkNvnVertexStreamState* state, s32 divisor);

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// An element's stride: its own, or else the size of its components (their count times their size).
static inline u32 Stride(const UnkVertexElement_l161fd0* element) {
    u32 stride = element->stride;
    if (stride != 0)
        return stride;
    UnkVertexFormat_l161fd0 format = element->layout;
    if (format.type == 2 || format.type == 3)
        return format.count << 2;
    if (format.type == 1)
        return format.count << 1;
    return 0;
}

// Gives each bound element of `source` with an attribute location its attribute and a stream of its own.
static inline void BindElements(UnkVertexLayout_l161fd0* self, UnkVertexLayout_l161fd0* source,
                                u32& streams, s32 divisor) {
    for (u32 i = 0; i < 16; ++i) {
        if (UnkVertexElement_l161fd0* element = source->elements[i]) {
            s32 location = fn_710015e950(i);
            if (location >= 0) {
                UnkNvnVertexAttribState* attrib = &self->attribs[location];
                CallNvn(g_unk_716e29b6f0, attrib);
                CallNvn(g_unk_716e29b700, attrib, (s32)streams);
                CallNvn(g_unk_716e29b6f8, attrib, element->format, (s64)0);
                if (self->max_location < (u32)location)
                    self->max_location = location;
                UnkNvnVertexStreamState* stream = &self->streams[streams];
                CallNvn(g_unk_716e29b718, stream);
                u32 stride = Stride(element);
                CallNvn(g_unk_716e29b720, stream, (s32)stride);
                CallNvn(g_unk_716e29b728, stream, divisor);
                ++streams;
            }
        }
    }
}

void fn_7100162530(UnkVertexLayout_l161fd0* self, UnkVertexLayout_l161fd0* instances) {
    if (!instances) {
        fn_7100161fd0(self);
        return;
    }
    for (u32 i = 0; i < 16; ++i) {
        CallNvn(g_unk_716e29b6f0, &self->attribs[i]);
        CallNvn(g_unk_716e29b718, &self->streams[i]);
    }
    self->max_location = 0;
    u32 streams = 0;
    BindElements(self, self, streams, 0);
    BindElements(self, instances, streams, 1);
    self->stream_count = streams;
}
