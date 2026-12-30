// Destructor of a class (vtable unk_7101a1aeb0) with a string id at 8, a member at 0x18
// (destroyed by fn_71000853b8) and one at 0xb0 (cleared by fn_7100085d8c, then destroyed by
// fn_7100085d68); it has no base destructor. Called only through the vtable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDestructors.h"
#include "base/file/CFileCacheDevice.h"
#include "base/file/UnkObject_7101a1aeb0.h"
#include "types.h"

extern char unk_7101a1aeb0[];

struct UnkObject_7100086d7c;

void CFileCacheDevice_Destroy(UnkObject_7100086d7c* object) {
    auto* self = reinterpret_cast<UnkObject_7101a1aeb0*>(object);
    self->vtable = unk_7101a1aeb0 + 0x10;
    fn_7100085d8c(self->member_0xb0);
    fn_7100085d68(self->member_0xb0);
    fn_71000853b8(self->member_0x18);
    using Id = base::UnkStrIdMember;
    self->id.~Id();
}
