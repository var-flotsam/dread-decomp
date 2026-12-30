// Deleting destructor of an object (vtable 0x7101a9cb48) holding a reference at 0xf0, over a
// base (vtable 0x7101a9c8e0) with two strings (at 0x28, and one with inline storage at 0x70).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkBufferString.h"
#include "base/global/CRntString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU1689.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

// Laid out as src/game/UnkTU1689/UnkTU1689_Ctor_lb37c90.cpp has it.
struct UnkNamedText_b47f30 {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    base::global::CRntString name;  // 0x18
    u32 field_0x48;
    alignas(8) f32 scale[3];                        // 0x50
    UnkBufferString<0x20, g_unk_7101a1b5a0> label;  // 0x60
    u32 field_0xc8;
    alignas(8) u32 field_0xd0;
    bool field_0xd4;
    bool field_0xd5;
};
static_assert(sizeof(UnkNamedText_b47f30) == 0xd8, "UnkNamedText_b47f30 layout");

struct UnkNamedBase_b47f30 {
    void** vtable;
    bool field_0x8;
    UnkNamedText_b47f30 text;  // 0x10
    u32 field_0xe8;
    bool field_0xec;

    ~UnkNamedBase_b47f30() { vtable = g_unk_7101a9c8e0 + 2; }
};
static_assert(sizeof(UnkNamedBase_b47f30) == 0xf0, "UnkNamedBase_b47f30 layout");

struct UnkStringHolder : UnkNamedBase_b47f30 {
    UnkRefObject* field_0xf0;

    ~UnkStringHolder() {
        vtable = g_unk_7101a9cb48 + 2;
        if (UnkRefObject* p = field_0xf0) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
static_assert(__builtin_offsetof(UnkStringHolder, field_0xf0) == 0xf0, "UnkStringHolder layout");

void fn_7100b47f30(UnkStringHolder* self) {
    self->~UnkStringHolder();
    operator delete(self);
}
