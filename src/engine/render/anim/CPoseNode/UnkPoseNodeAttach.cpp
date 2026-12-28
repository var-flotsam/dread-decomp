// In the animtree::CPoseNode unit: creates a 0x48-byte child object (its vtable, a cleared word and
// a member copied, by fn_7100014dfc, from a temporary built by fn_7100014d94 with 0), registers it
// with fn_71002dba54 and keeps what that returns at +0x28.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU23.h"
#include "types.h"

extern char g_unk_7101a220c8[];

struct UnkPoseChild {
    char* vtable;
    u64 field_0x8;
    alignas(8) u8 member[0x38];
};

struct UnkPoseNodeOwner {
    u8 unk_0x0[0x28];
    void* child;
};

void* fn_71002dba54(UnkPoseNodeOwner* self, UnkPoseChild* child);

void fn_71002e8310(UnkPoseNodeOwner* self) {
    UnkPoseChild* child = static_cast<UnkPoseChild*>(operator new(sizeof(UnkPoseChild)));
    alignas(8) u8 temp[0x38];
    fn_7100014d94(temp, 0);
    child->vtable = g_unk_7101a220c8 + 0x10;
    child->field_0x8 = 0;
    fn_7100014dfc(child->member, temp);
    self->child = fn_71002dba54(self, child);
    fn_7100014e88(temp);
}
