// Stops every active entry in the list at the given slot (growing the slot array on demand),
// then frees the list's nodes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicSlotArray.h"
#include "types.h"

struct UnkHandle_7100fdd2b4;
struct UnkMgr;

struct UnkNode_0x68 {
    u8 pad_0x0[0x28];
    UnkHandle_7100fdd2b4* field_0x28;
    u32 field_0x30;
    u8 pad_0x34[0x2c];
    UnkNode_0x68* next;
};

struct UnkSoundMgr;

struct UnkNodeList_0x38 {
    char* vtable;
    u32 count;
    UnkNode_0x68* head;
    UnkNode_0x68* tail;
    u32 flags;
    base::IAllocator* allocator;
    u64 field_0x30;

    UnkNode_0x68* Begin() { return head; }
    UnkNode_0x68* End() { return nullptr; }

    void Clear() {
        for (UnkNode_0x68* n = head; n;) {
            UnkNode_0x68* next = n->next;
            fn_7100fde6c4(n);
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkMusicSlotOwner_fd8720 {
    u8 pad_0x0[0xe0];
    UnkMusicSlotArray field_0xe0;
};

static inline UnkNodeList_0x38& List(UnkMusicSlot_0x38& slot) { return reinterpret_cast<UnkNodeList_0x38&>(slot); }

void fn_7100fd8720(UnkMusicSlotOwner_fd8720* self, u32 index) {
    for (UnkNode_0x68* n = List(self->field_0xe0[index]).Begin(); n != List(self->field_0xe0[index]).End(); n = n->next) {
        if (n->field_0x30)
            fn_7100108a84(reinterpret_cast<UnkMgr*>(g_unk_7101d4d820), n->field_0x28, 0.0f);
    }
    List(self->field_0xe0[index]).Clear();
}
