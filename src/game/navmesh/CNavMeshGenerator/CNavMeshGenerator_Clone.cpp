// The clone of a callable a std::function wraps in the CNavMeshGenerator unit (a vtable, a
// captured pointer and two 16-byte captures, allocated with operator new); the vtable symbol is
// its address point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkTU365.h"
#include "types.h"

struct UnkNavGenCapture {
    struct Pair {
        u64 a, b;
    };
    void* owner;
    Pair first;
    Pair second;
};

struct UnkNavGenCallable {
    char* vtable;
    UnkNavGenCapture capture;
    explicit UnkNavGenCallable(const UnkNavGenCapture& c) : vtable(g_unk_7101a21080), capture(c) {}
};

UnkNavGenCallable* fn_71002a7d54(const UnkNavGenCallable* self) {
    return new UnkNavGenCallable(self->capture);
}
