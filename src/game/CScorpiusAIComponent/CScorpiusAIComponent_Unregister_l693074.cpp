// CScorpiusAIComponent's unit: unregisters the component from its manager, then removes its entity's id
// from the id list of the game manager's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

struct UnkScorpiusEntity_l693074 {
    u8 pad_0x0[0x2a0];
    u64 id;  // 0x2a0
};

struct UnkScorpiusAI_l693074 {
    u8 pad_0x0[0x30];
    UnkScorpiusEntity_l693074* entity;  // 0x30
};

// A fixed-capacity array of ids in raw storage, its count first.
struct UnkIdArray_l693074 {
    u32 count;
    u8 storage[32 * sizeof(u64)];  // the capacity is a guess

    u64* Begin() { return reinterpret_cast<u64*>(&storage); }
    u64* End() { return Begin() + count; }

    u64* Find(const u64& id) {
        u64* it = Begin();
        for (u64* end = End(); it != end; ++it) {
            if (*it == id)
                break;
        }
        return it;
    }
    // Sets the count, clearing the ids it adds.
    void Resize(u32 size) {
        for (u32 i = count; i < size; ++i)
            Begin()[i] = 0;
        count = size;
    }
    // Moves the ids after `it` down by one place.
    void MoveDown(u64* it) {
        for (u64* next = it + 1; next != End(); ++next)
            next[-1] = *next;
    }
    void Erase(u64* it) {
        MoveDown(it);
        Resize(count - 1);
    }
};

struct UnkIdList_l693074 {
    u8 pad_0x0[0x848];
    UnkIdArray_l693074 ids;  // 0x848
};

struct UnkIdOwner_l693074 {
    u8 pad_0x0[0x2b0];
    UnkIdList_l693074* list;  // 0x2b0
};

void fn_7100693074(UnkScorpiusAI_l693074* self) {
    fn_7101199818(g_unk_7101d47330, self);
    UnkIdOwner_l693074* owner = reinterpret_cast<UnkIdOwner_l693074*>(fn_7100defcd4(g_unk_7101d47310));
    if (!owner)
        return;
    if (UnkIdList_l693074* list = owner->list) {
        u64* it = list->ids.Find(self->entity->id);
        if (it != list->ids.End())
            list->ids.Erase(it);
    }
}
