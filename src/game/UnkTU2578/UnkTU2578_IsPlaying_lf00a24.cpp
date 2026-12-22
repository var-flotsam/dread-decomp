// Unit 2578: the sound-id manager's test for whether the instance playing under an id has not finished yet.
// Names and layouts are placeholders.
#include "base/UnkLinkedList.h"
#include "game/UnkSoundIdListNode.h"
#include "game/UnkSoundIdRef.h"
#include "game/UnkTU2578.h"
#include "types.h"

struct UnkStruct_0x128 {
    u8 pad_0x0[0x80];
    base::UnkLinkedList<UnkSoundIdListNode> field_0x80;
};

bool fn_7100f00a24(UnkStruct_0x128* self, u32 id) {
    for (UnkSoundIdListNode* n = self->field_0x80.head; n; n = n->next) {
        if (n->key == id) {
            UnkSoundIdRef ref = n->ref;
            return ref.ptr->state != 0xa && ref.ptr->state != 0xc;
        }
    }
    return false;
}
