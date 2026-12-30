// Destructors of a small class family: the base (vtable 0x7101a9c8e0) holds a text at 0x10 with two strings
// (at 0x28, and one with inline storage at 0x70). One derived class (0x7101a9ca40) adds a string id at 0xf8,
// another (0x7101a9cb48) a reference-counted pointer at 0xf0, and two classes derived from that
// (0x7101a9c938 and 0x7101a9c888) a string id at 0xf8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkRefSlot_b49a3.h"
#include "game/UnkTU1689.h"
#include "types.h"

using base::global::CRntString;

extern void* g_unk_7101a9c938[];

static inline void SetVtable(void* self, void** vtable) {
    *reinterpret_cast<void***>(self) = vtable + 2;
}

// Laid out as src/game/UnkTU1689/UnkTU1689_Ctor_lb37c90.cpp has it.
struct UnkNamedText_b395fc {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    CRntString name;  // 0x18
    u32 field_0x48;
    alignas(8) f32 scale[3];                        // 0x50
    UnkBufferString<0x20, g_unk_7101a1b5a0> label;  // 0x60
    u32 field_0xc8;
    alignas(8) u32 field_0xd0;
    bool field_0xd4;
    bool field_0xd5;
};
static_assert(sizeof(UnkNamedText_b395fc) == 0xd8, "UnkNamedText_b395fc layout");

struct UnkNamedBase_b395fc {
    void** vtable;
    bool field_0x8;
    UnkNamedText_b395fc text;  // 0x10
    u32 field_0xe8;
    bool field_0xec;

    ~UnkNamedBase_b395fc() { SetVtable(this, g_unk_7101a9c8e0); }
};
static_assert(sizeof(UnkNamedBase_b395fc) == 0xf0, "UnkNamedBase_b395fc layout");

struct UnkNamedWithId : UnkNamedBase_b395fc {
    u64 field_0xf0;
    UnkStrIdTwoStep id;

    ~UnkNamedWithId() { SetVtable(this, g_unk_7101a9ca40); }
};

struct UnkNamedWithRef : UnkNamedBase_b395fc {
    UnkRefSlot_b49a3 ref;

    ~UnkNamedWithRef() { SetVtable(this, g_unk_7101a9cb48); }
};

// The two classes with the pointer and a string id: the same members, each its own vtable.
template <void** Vtable>
struct UnkNamedWithRefIdT : UnkNamedWithRef {
    UnkStrIdTwoStep id;

    inline ~UnkNamedWithRefIdT() { SetVtable(this, Vtable); }
};
using UnkNamedWithRefId = UnkNamedWithRefIdT<g_unk_7101a9c938>;
using UnkNamedWithRefId2 = UnkNamedWithRefIdT<g_unk_7101a9c888>;

void fn_7100b395fc(UnkNamedBase_b395fc* self) { self->~UnkNamedBase_b395fc(); }
void fn_7100b3955c(UnkNamedWithId* self) { self->~UnkNamedWithId(); }
void fn_7100b47eb8(UnkNamedWithRef* self) { self->~UnkNamedWithRef(); }
void fn_7100b39640(UnkNamedWithRefId* self) { self->~UnkNamedWithRefId(); }
void fn_7100b39714(UnkNamedWithRefId2* self) { self->~UnkNamedWithRefId2(); }

// Deleting destructors of the base (four copies).
void fn_7100b4797c(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
void fn_7100b479ec(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
void fn_7100b47a38(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
void fn_7100b47b2c(UnkNamedBase_b395fc* self) {
    self->~UnkNamedBase_b395fc();
    operator delete(self);
}
void fn_7100b47a84(UnkNamedWithId* self) {
    self->~UnkNamedWithId();
    operator delete(self);
}
