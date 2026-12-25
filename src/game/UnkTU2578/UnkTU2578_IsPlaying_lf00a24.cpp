// Unit 2578: the sound-id manager's test for whether the instance playing under an id has not finished yet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "game/UnkSoundIdListNode.h"
#include "game/UnkSoundIdRef.h"
#include "game/UnkTU2578.h"
#include "types.h"

// The manager's layout as this test reads it (UnkTU2578.h names it UnkStruct_0x128).
struct UnkSoundIds_lf00a24 {
    u8 pad_0x0[0x80];
    base::UnkLinkedList<UnkSoundIdListNode> field_0x80;
};

bool fn_7100f00a24(UnkStruct_0x128* self, u32 id) {
    UnkSoundIds_lf00a24* ids = reinterpret_cast<UnkSoundIds_lf00a24*>(self);
    for (UnkSoundIdListNode* n = ids->field_0x80.head; n; n = n->next) {
        if (n->key == id) {
            UnkSoundIdRef ref = n->ref;
            return ref.ptr->state != 0xa && ref.ptr->state != 0xc;
        }
    }
    return false;
}
