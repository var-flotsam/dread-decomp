// sound::CMusicManager::CTunableMusicManager's unit: sets a second value (0x14 of each request, 0x3c of each
// tune) on every active request and every tune that plays the given file path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkMusicMgr_b0019.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;

// The head of a request: the second value sits at +0x14.
struct UnkMusicEntryHead_fdc7e0 {
    u8 pad_0x0[0x14];
    f32 value;  // 0x14
};

static inline f32& ValueOf(UnkMusicEntry_b0019& e) {
    return reinterpret_cast<UnkMusicEntryHead_fdc7e0*>(&e)->value;
}

struct UnkTuneItem_lfdc7e0 {
    CFilePathStrId path;
    u8 pad_0x8[0x10];
};

struct UnkTune_lfdc7e0 {
    u8 pad_0x0[0x8];
    UnkTuneItem_lfdc7e0* items;  // 0x8
    u32 count;                   // 0x10
    u8 pad_0x14[0x28];
    f32 value;  // 0x3c
    u8 pad_0x40[0x10];
};
static_assert(sizeof(UnkTune_lfdc7e0) == 0x50, "UnkTune_lfdc7e0 layout");

struct UnkTuneArray_lfdc7e0 {
    UnkTune_lfdc7e0* data;
    u32 count;
};

struct UnkTuneNode_lfdc7e0 {
    u8 pad_0x0[0x8];
    UnkTuneArray_lfdc7e0* array;  // 0x8
    UnkTuneNode_lfdc7e0* next;    // 0x10
};

struct UnkTuneView_lfdc7e0 {
    u8 pad_0x0[0x170];
    UnkTuneNode_lfdc7e0* tunes;  // 0x170
};

bool fn_7100fdc7e0(void* music, const CFilePathStrId* path, f32 value) {
    UnkMusicMgr_b0019* self = static_cast<UnkMusicMgr_b0019*>(music);
    for (u64 i = 0; i < self->entries.count; ++i) {
        if (self->entries.data[i].paths.count == 0)
            continue;
        if (PathAt(self->entries[i].paths, 0).id.data == path->data)
            ValueOf(self->entries[i]) = value;
    }
    for (UnkTuneNode_lfdc7e0* n = static_cast<UnkTuneView_lfdc7e0*>(music)->tunes; n; n = n->next) {
        UnkTuneArray_lfdc7e0& a = *n->array;
        u32 count = a.count;
        for (u64 i = 0; i < count; ++i) {
            UnkTune_lfdc7e0& t = a.data[i];
            if (t.count == 0)
                continue;
            for (u64 j = 0; j < t.count; ++j) {
                if (t.items[j].path == *path)
                    a.data[i].value = value;
            }
            count = a.count;
        }
    }
    return false;
}
