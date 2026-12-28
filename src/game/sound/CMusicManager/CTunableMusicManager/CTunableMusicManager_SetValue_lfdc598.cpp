// sound::CMusicManager::CTunableMusicManager's unit: sets a value (0x8 of each request, 0x38 of each tune) on
// every active request and every tune that plays the given file path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkMusicMgr_b0019.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;

// The head of a request: the value sits at +0x8.
struct UnkMusicEntryHead_fdc598 {
    u8 pad_0x0[0x8];
    f32 value;  // 0x8
};

static inline f32& ValueOf(UnkMusicEntry_b0019& e) {
    return reinterpret_cast<UnkMusicEntryHead_fdc598*>(&e)->value;
}

struct UnkTuneItem_lfdc598 {
    CFilePathStrId path;
    u8 pad_0x8[0x10];
};

struct UnkTune_lfdc598 {
    u8 pad_0x0[0x8];
    UnkTuneItem_lfdc598* items;  // 0x8
    u32 count;                   // 0x10
    u8 pad_0x14[0x24];
    f32 value;  // 0x38
    u8 pad_0x3c[0x14];
};
static_assert(sizeof(UnkTune_lfdc598) == 0x50, "UnkTune_lfdc598 layout");

struct UnkTuneArray_lfdc598 {
    UnkTune_lfdc598* data;
    u32 count;
};

struct UnkTuneNode_lfdc598 {
    u8 pad_0x0[0x8];
    UnkTuneArray_lfdc598* array;  // 0x8
    UnkTuneNode_lfdc598* next;    // 0x10
};

struct UnkTuneView_lfdc598 {
    u8 pad_0x0[0x170];
    UnkTuneNode_lfdc598* tunes;  // 0x170
};

bool fn_7100fdc598(void* manager, f32 value, const CFilePathStrId* id) {
    UnkMusicMgr_b0019* self = static_cast<UnkMusicMgr_b0019*>(manager);
    for (u64 i = 0; i < self->entries.count; ++i) {
        if (self->entries.data[i].paths.count == 0)
            continue;
        if (PathAt(self->entries[i].paths, 0).id.data == id->data)
            ValueOf(self->entries[i]) = value;
    }
    for (UnkTuneNode_lfdc598* n = static_cast<UnkTuneView_lfdc598*>(manager)->tunes; n; n = n->next) {
        UnkTuneArray_lfdc598& a = *n->array;
        u32 count = a.count;
        for (u64 i = 0; i < count; ++i) {
            UnkTune_lfdc598& t = a.data[i];
            if (t.count == 0)
                continue;
            for (u64 j = 0; j < t.count; ++j) {
                if (t.items[j].path == *id)
                    a.data[i].value = value;
            }
            count = a.count;
        }
    }
    return false;
}
