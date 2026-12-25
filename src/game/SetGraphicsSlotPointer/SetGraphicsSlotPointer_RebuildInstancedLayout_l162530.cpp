// Unit 182 (the device layer): rebuilds a vertex layout's NVN states from its own elements (per vertex) and a second
// layout's elements (per instance, divisor 1); without a second layout it rebuilds as fn_7100161fd0 does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU181.h"
#include "game/UnkVertexLayout_l161fd0.h"
#include "types.h"

// NVN entry points (reached through the GOT).
extern void (*g_unk_716e29b6f0)(UnkNvnVertexAttribState* state);  // set defaults
extern void (*g_unk_716e29b6f8)(UnkNvnVertexAttribState* state, s32 format, s64 offset);
extern void (*g_unk_716e29b700)(UnkNvnVertexAttribState* state, s32 stream);
extern void (*g_unk_716e29b718)(UnkNvnVertexStreamState* state);  // set defaults
extern void (*g_unk_716e29b720)(UnkNvnVertexStreamState* state, s64 stride);
extern void (*g_unk_716e29b728)(UnkNvnVertexStreamState* state, s32 divisor);

// Through a wrapper: the arguments are evaluated before the entry point is loaded.
template <class R, class... A, class... B>
static inline R CallNvn(R (*&fn)(A...), B... args) {
    return fn(args...);
}

// The size of an element of a format: its component count times the size of one.
static inline u32 FormatSize(UnkVertexFormat_l161fd0 format) {
    switch (format.type) {
    case 2:
    case 3:
        return format.count * 4;
    case 1:
        return format.count * 2;
    default:
        return 0;
    }
}

// An element's stride: its own, or else the size of its format.
static inline u32 Stride(const UnkVertexElement_l161fd0* element) {
    return element->stride ? element->stride : FormatSize(element->layout);
}

// Gives each bound element of `source` with an attribute location its attribute and a stream of its own, from
// stream `streams` on. Returns the number of the next stream.
static inline u32 BindElements(UnkVertexLayout_l161fd0* self, UnkVertexLayout_l161fd0* source, u32 streams,
                               s32 divisor) {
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
                CallNvn(g_unk_716e29b720, stream, (s64)Stride(element));
                CallNvn(g_unk_716e29b728, stream, divisor);
                ++streams;
            }
        }
    }
    return streams;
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
    u32 streams = BindElements(self, self, 0, 0);
    streams = BindElements(self, instances, streams, 1);
    self->stream_count = streams;
}
