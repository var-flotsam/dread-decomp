// The sound system of unit 99 (base::snd::CSoundSystemATK): fades the sounds of the second list out
// and in again.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkMutexLock.h"
#include "game/UnkSndChannelFade_l0ff4e4.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::snd::UnkSoundSystemATK;

// The unit's "queue off" flag, which src/base/snd/CSoundSystemATK.cpp owns; this belongs in that file,
// whose types are repeated here. The setter stands for its writer: without one the flag folds away.
static bool g_unk_7108b6ab60 = false;
void SetQueueOff() { g_unk_7108b6ab60 = true; }

bool fn_7100132cd0();

// ---- the voices and the sound files ----

using base::global::CRntVector;
using base::global::CStrId;
using base::snd::SoundSlot;

// A voice the sound system keeps (placeholder names): what it plays, its group and id, and its state.
struct UnkSoundVoice {
    f32 volume[3];  // 0x0
    u8 pad_0xc[0x88 - 0xc];
    CStrId name;          // 0x88
    CFilePathStrId path;  // 0x90
    u8 pad_0x98[0xb0 - 0x98];
    s32 group;  // 0xb0
    u8 pad_0xb4[0xc4 - 0xb4];
    s32 id;  // 0xc4
    s32 field_0xc8;
    u32 field_0xcc;
    u32 field_0xd0;
    u32 field_0xd4;
    u32 variant;  // 0xd8
    u32 field_0xdc;
    u8 pad_0xe0[0xec - 0xe0];
    f32 field_0xec;
    u8 pad_0xf0[0xfc - 0xf0];
    f32 field_0xfc;
    f32 field_0x100;
    f32 field_0x104;
    f32 priority;  // 0x108
    u8 pad_0x10c[4];
    f32 countdown;  // 0x110, runs while positive
    s32 field_0x114;
    bool field_0x118;
    bool field_0x119;
    bool field_0x11a;
    bool field_0x11b;
    bool field_0x11c;
    u8 pad_0x11d[3];
    bool field_0x120;
    bool field_0x121;
    bool field_0x122;
};
static_assert(__builtin_offsetof(UnkSoundVoice, countdown) == 0x110, "UnkSoundVoice placeholder layout");
static_assert(__builtin_offsetof(UnkSoundVoice, field_0x122) == 0x122, "UnkSoundVoice placeholder layout");

// A loaded file: its path's key, how many users it has, and the next file of its bucket.
struct UnkSoundFile {
    u64 key;
    s32 users;  // 0x8
    u8 pad_0xc[0x14];
    UnkSoundFile* next;  // 0x20
};

// The loaded files by key.
struct UnkSoundFileMap {
    UnkSoundFile** buckets;
    u32 count;     // 0x8
    u32 capacity;  // 0xc, the number of buckets

    // The file with this key, or null.
    UnkSoundFile* Find(u64 key) const {
        if (!count)
            return nullptr;
        UnkSoundFile** bucket = static_cast<u32>(key) % capacity + buckets;
        if (!bucket)
            return nullptr;
        UnkSoundFile* file = *bucket;
        while (file && file->key != key)
            file = file->next;
        return file;
    }

    // The file with this key, known to be there.
    UnkSoundFile* At(u64 key) const {
        UnkSoundFile* file = *(static_cast<u32>(key) % capacity + buckets);
        while (file->key != key)
            file = file->next;
        return file;
    }
};

// The members of the sound system the functions below touch (base/snd/UnkSoundSystemATK.h spells
// out the queue's): the channels' masks and levels, the lists of voices, the files and the mutex
// that guards them.
struct UnkSoundSystemVoices_l0fec3c {
    u8 pad_0x0[0xe8];
    u32 muted_groups;  // 0xe8
    u8 pad_0xec[4];
    u32 fading_channels;                 // 0xf0
    UnkSndChannelFade_l0ff4e4 fades[8];  // 0xf4
    u8 pad_0x194[0x214 - 0x194];
    s32 field_0x214[1][3];
    u8 pad_0x220[0x348 - 0x220];
    u32 paused_channels;  // 0x348
    s32 levels[8];        // 0x34c, each channel's index into the level values
    u8 pad_0x36c[0x398 - 0x36c];
    u8 pool[0x28];     // 0x398
    SoundSlot* slots;  // 0x3c0
    u8 pad_0x3c8[0x3f0 - 0x3c8];
    CRntVector<UnkSoundVoice*> flagged;  // 0x3f0
    CRntVector<UnkSoundVoice*> plain;    // 0x418
    CRntVector<UnkSoundVoice*> faded;    // 0x440
    CRntVector<u64> file_keys;           // 0x468
    CRntVector<u64> used_keys;           // 0x490
    u8 pad_0x4b8[0x4c8 - 0x4b8];
    UnkSoundFileMap files;  // 0x4c8
    u8 pad_0x4d8[0x400568 - 0x4d8];
    nn::os::MutexType mutex;  // 0x400568
};

static inline bool Contains(const CRntVector<UnkSoundVoice*>& voices, const UnkSoundVoice* voice) {
    for (u32 i = 0; i < voices.count; ++i) {
        if (voices[i] == voice)
            return true;
    }
    return false;
}

// Fades out every requested, not stopped voice of the second list and keeps it in the faded list, or
// (`on` false) fades the voices of that list in again and empties it.
void fn_71000fec3c(UnkSoundSystemVoices_l0fec3c* self, bool on) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    if (on) {
        for (UnkSoundVoice* const& voice : self->plain) {
            bool requested = voice->field_0x118;
            bool stopped = voice->field_0x11b;
            bool stopping = voice->field_0x11a;
            if (Contains(self->faded, voice))
                continue;
            if (stopped)
                continue;
            if (stopping || !requested)
                continue;
            fn_7100105bac(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.0f);
            self->faded.PushBack(voice);
        }
    } else {
        if (self->faded.count) {
            for (UnkSoundVoice* voice : self->faded)
                fn_7100105c00(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.0f);
        }
        self->faded.Clear();
    }
}
