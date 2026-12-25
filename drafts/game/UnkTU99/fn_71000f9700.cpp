// The sound system of unit 99 (base::snd::CSoundSystemATK): stops the idle voices and releases the
// files.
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
struct UnkSoundSystemVoices {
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

struct UnkSoundSystemVoices_b56;
void fn_71000f9e84(UnkSoundSystemATK* self);
bool fn_71000fbf2c(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice, bool flag);
bool fn_71000fc074(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice);

// Whether the voice is stopped and its countdown is over.
static inline bool IsIdle(const UnkSoundVoice* voice) { return voice->field_0x119 && voice->countdown <= 0.0f; }

struct UnkVoiceBatch : CRntVector<UnkSoundVoice*> {
    UnkVoiceBatch() : CRntVector(0xf) {}
    ~UnkVoiceBatch();
};

// Command 5's payload: a file's key and a flag.
struct UnkFileReleasePayload {
    u64 key;
    u32 flag;
};

// Stops the voices whose countdown is over, or all of a list, and with `release` gives every file
// back to the sound thread.
void fn_71000f9700(void* member, bool all_flagged, bool release, bool all_plain) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemATK* atk = static_cast<UnkSoundSystemATK*>(member);
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    UnkSoundSystemVoices_b56* lists = static_cast<UnkSoundSystemVoices_b56*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    fn_71000f9e84(atk);

    static UnkVoiceBatch s_batch;
    s_batch.Clear();
    for (UnkSoundVoice* const& voice : self->flagged) {
        if (all_flagged || IsIdle(voice))
            s_batch.PushBack(voice);
    }
    for (UnkSoundVoice* voice : s_batch)
        fn_71000fbf2c(lists, reinterpret_cast<UnkSoundVoice2_b56*>(voice), release);

    s_batch.Clear();
    for (UnkSoundVoice* const& voice : self->plain) {
        if (all_plain || IsIdle(voice))
            s_batch.PushBack(voice);
    }
    for (UnkSoundVoice* voice : s_batch)
        fn_71000fc074(lists, reinterpret_cast<UnkSoundVoice2_b56*>(voice));

    if (release) {
        for (u64* it = self->file_keys.begin(); self->file_keys.end() != it;) {
            u64 key = *it;
            UnkFileReleasePayload payload = {key, 1};
            fn_71000faac4(atk, 5, &payload);
            u32 index = static_cast<u32>(it - self->file_keys.data);
            self->file_keys.EraseAt(index);
            it = self->file_keys.data + index;
            if (UnkSoundFile* file = self->files.Find(key))
                file->users = 0;
        }
        self->file_keys.Clear();
    }
}
