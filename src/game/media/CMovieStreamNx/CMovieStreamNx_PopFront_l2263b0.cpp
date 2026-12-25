// media::CMovieStreamNx: pops the front entry of a ring of 64 three-word entries and returns it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMovieEntry2263b0 {
    u64 first;
    u64 second;
    u64 third;
};

struct UnkMovieRing2263b0 {
    void* field_0x0;
    UnkMovieEntry2263b0* head;  // 0x8
    UnkMovieEntry2263b0* tail;  // 0x10
    u64 count;                  // 0x18
    UnkMovieEntry2263b0 entries[64];  // 0x20
};

UnkMovieEntry2263b0 fn_71002263b0(UnkMovieRing2263b0* self) {
    UnkMovieEntry2263b0* e = self->head;
    UnkMovieEntry2263b0 value = *e;
    ++e;
    self->head = e == self->entries + 64 ? self->entries : e;
    --self->count;
    return value;
}
