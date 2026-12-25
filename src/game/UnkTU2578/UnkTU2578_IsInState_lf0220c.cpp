// Unit 2578 (no reflected class): the sound-id manager's check of the state of the instance playing under an id
// (the list at +0x80), read while the instance is held.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSoundIdInstance.h"
#include "game/UnkSoundIdListNode.h"
#include "game/UnkSoundIdRef.h"
#include "game/UnkTU2578.h"
#include "types.h"

struct UnkSoundIdList_lf0220c {
    u32 count;
    UnkSoundIdListNode* head;
    UnkSoundIdListNode* tail;
};

// The part of the manager (UnkStruct_0x128, game/UnkTU2578.h) this function reads.
struct UnkSoundIdOwner_lf0220c {
    u8 pad_0x0[0x80];
    UnkSoundIdList_lf0220c field_0x80;
};

bool fn_7100f0220c(UnkStruct_0x128* self, u32 id) {
    auto* owner = reinterpret_cast<UnkSoundIdOwner_lf0220c*>(self);
    for (UnkSoundIdListNode* n = owner->field_0x80.head; n; n = n->next) {
        if (n->key == id) {
            UnkSoundIdRef ref = n->ref;
            return ref.ptr->state == 0xd;
        }
    }
    return false;
}
