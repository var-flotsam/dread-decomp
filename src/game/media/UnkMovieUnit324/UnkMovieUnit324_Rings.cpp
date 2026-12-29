// media unit 324 (a movie stream like media::CMovieStreamNx): the same fixed rings of 64 words
// (a vtable, the read and write positions, the count and the entries) as that class; taking a word
// from the front (fn_71002202e0) or the back (fn_710022034c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/media/UnkMedia324.h"
#include "types.h"

struct UnkMovieWordRing_71002202e0;

u32 fn_71002202e0(UnkMovieWordRing_71002202e0* self) {
    return reinterpret_cast<UnkMovieWordRing324*>(self)->PopFront();
}

u32 fn_710022034c(UnkMovieWordRing_71002202e0* self) {
    UnkMovieWordRing324* ring = reinterpret_cast<UnkMovieWordRing324*>(self);
    u32* prev = ring->write == ring->entries ? ring->entries + 63 : ring->write - 1;
    u32 value = *prev;
    ring->write = prev;
    --ring->count;
    return value;
}
