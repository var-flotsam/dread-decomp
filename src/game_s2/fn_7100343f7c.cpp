// Points the weak reference at +0x970 of `self` at `other`'s weak handle (created on first use) and
// copies the value `name` refers to into +0x978; without an `other`, drops the reference and stores
// the hash of the empty string (fn_7100001570, the CRC64 of a string) instead. The word is kept
// pointer-typed: as a u64 its store gets other alias info and the code changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_343f7c {
    u8 pad_0x0[0x970];
    WeakHandle* field_0x970;
    void* field_0x978;
};

void fn_7100343f7c(UnkSelf_343f7c* self, UnkWeakTarget* other, void* const* name) {
    if (!other) {
        ResetRef(&self->field_0x970);
        self->field_0x978 = reinterpret_cast<void*>(StringCrc64("", 0));
        return;
    }
    WeakHandle* handle = GetWeakHandle(other);
    AssignRef(&self->field_0x970, handle);
    self->field_0x978 = *name;
}
