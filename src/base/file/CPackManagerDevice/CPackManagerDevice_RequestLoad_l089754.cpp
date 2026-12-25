// base::file::CPackManagerDevice's unit (tools/tu_map.py unit 66): puts a load request in the next slot of the pack
// sets object's request ring, over the oldest one when the ring is full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::file::UnkFileDevice;
using base::file::UnkPathRequestArgs;
using base::file::UnkPathSlot;
using base::global::CFilePathStrId;

// Takes the slot for the next request.
static inline UnkPathSlot* NextSlot(UnkFileDevice* self) {
    const u32 index = self->next;
    UnkPathSlot* slot = &self->slots[index];
    self->next = (index + 1) & 0x7f;
    ++self->queued;
    return slot;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100089754(UnkFileDevice* self, const CFilePathStrId* path, bool a, u32 b, const UnkFileRequestArgs* args) {
    fn_710006691c(&self->mutex);
    UnkPathSlot* slot = NextSlot(self);
    reinterpret_cast<CFilePathStrId&>(slot->path) = *path;
    slot->args = *reinterpret_cast<const UnkPathRequestArgs*>(args);
    slot->field_0x8 = a;
    slot->field_0xc = b;
    fn_7100066920(&self->mutex);
    return true;
}
