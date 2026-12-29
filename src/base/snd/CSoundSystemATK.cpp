// The sound system of unit 99 (base::snd::CSoundSystemATK): the command queue its setters feed, the
// sound files and the voices (finding, starting, counting, pausing and fading them), the stop command
// (fn_71000ffa68), the set-up (fn_71000f7800), the listener's matrix (fn_71000f88b8) and a voice's
// start (fn_71000f4ebc). Every function that tests the file's own g_unk_7108b6ab60 belongs here.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <string.h>

#include <new>

#include "base/AudioOut.h"
#include "base/AudioOutParameter.h"
#include "base/UnkAtExit.h"
#include "base/UnkAtkHeap.h"
#include "base/UnkDefaultAllocator.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkAtkStatics_7108b6abc8.h"
#include "base/snd/UnkSound.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/snd/UnkSoundVoiceDesc.h"
#include "base/tunable/CTunable.h"
#include "game/UnkAtkListNode.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkMutexLock.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkSndChannelFade_l0ff4e4.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU101.h"
#include "game/UnkTU104.h"
#include "game/UnkTU27.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU57.h"
#include "game/UnkTU58.h"
#include "game/UnkTU99.h"
#include "game/UnkUnit2771Obj.h"
#include "game/operator_new.h"

using base::snd::UnkSoundSystemATK;

// Set for good when the sound system cannot start (fn_71000f7800): the sound functions then do nothing.
// It is this file's own, only ever set to true, so the compiler keeps it as a single bit.
static bool g_unk_7108b6ab60 = false;

// The payload size of each command.
extern const s32 g_unk_7101647a0c[] __attribute__((visibility("hidden")));

void fn_71000faac4(UnkSoundSystemATK* self, s32 command, const void* payload) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    s32 size = g_unk_7101647a0c[command];
    nn::os::MutexType* mutex = &self->field_0x400528;
    fn_710006691c(mutex);
    while (size + 4 + self->field_0x508 >= 0x100000) {
        fn_7100066920(mutex);
        nn::os::SleepThread(nn::TimeSpan::FromNanoSeconds(1000000));
        fn_710006691c(mutex);
    }
    u8* buffer = self->field_0x520[self->field_0x500];
    *reinterpret_cast<s32*>(buffer + self->field_0x508) = command;
    self->field_0x508 += 4;
    s32 sequence = self->field_0x400520++;
    *reinterpret_cast<s32*>(buffer + self->field_0x508) = sequence;
    self->field_0x508 += 4;
    memcpy(buffer + self->field_0x508, payload, size);
    self->field_0x508 += size;
    fn_7100066920(mutex);
}

// ---- fn_71000f63b0: the sanitised file-path id ----

using base::global::CFilePathStrId;
using base::global::CRntString;

// A string with 0x80 bytes of inline storage (as in src/game/GUI/CIngameMenu/fn_7100b2de48.cpp).
struct UnkInlineString_CSoundSystemATK {
    u8 str[0x30];
    void** vtable;
    u8 buffer[0x80];
    u64 field_0xb8;
    u32 field_0xc0;

    UnkInlineString_CSoundSystemATK() {
        CRntString_InitWithAllocator(reinterpret_cast<CRntString*>(this), reinterpret_cast<base::IAllocator*>(&vtable));
        field_0xb8 = 0;
        field_0xc0 = 0;
        vtable = &g_unk_7101a1b750[2];
    }
    // The second string's order of stores differs in the original.
    explicit UnkInlineString_CSoundSystemATK(int) {
        CRntString_InitWithAllocator(reinterpret_cast<CRntString*>(this), reinterpret_cast<base::IAllocator*>(&vtable));
        field_0xb8 = 0;
        vtable = &g_unk_7101a1b750[2];
        field_0xc0 = 0;
    }
    ~UnkInlineString_CSoundSystemATK() {
        CRntString_Clear(reinterpret_cast<CRntString*>(this));
        CRntString_Destroy(reinterpret_cast<CRntString*>(this));
    }
};
static_assert(sizeof(UnkInlineString_CSoundSystemATK) == 0xc8, "UnkInlineString_CSoundSystemATK layout");

// The id map: sanitised ids by the hash of the id they were made from.
struct UnkIdMap : base::global::CRntDictionary<u64, CFilePathStrId> {};
using UnkIdNode = UnkIdMap::TNode;

// The scratch buffer the sanitised name is built in.
extern char g_unk_7108b6b910[] __attribute__((visibility("hidden")));

// NON_MATCHING(minor): same behaviour; the original builds the new id in a stack slot and moves it into the
// result with a plain store (no count update, no destructor) where ours copy-constructs it and destroys the
// local, and swaps two registers (key and old head) in the insertion.
// The local's destructor is one more call than the original has, of the release fn_71000803a4; it cannot run,
// since the result holds the same id and its count is at least one after the decrement.
CFilePathStrId fn_71000f63b0(const CFilePathStrId& id) {
    fn_7100132cd0();
    if (g_unk_7108b6ab60)
        return g_empty_file_path_id;
    if (id.data == &g_file_path_pool->empty)
        return id;
    UnkIdMap* map = g_unk_7101d685c8;
    if (map && map->buckets.count) {
        u32 key32 = id.data->Key();
        u64 key = id.data->Key();
        UnkIdNode** bucket = key32 % map->buckets.capacity + map->buckets.data;
        if (bucket) {
            UnkIdNode* head = *bucket;
            for (UnkIdNode* n = head; n; n = n->bucket_next) {
                if (n->key == key) {
                    UnkIdNode* found = head;
                    while (found->key != key)
                        found = found->bucket_next;
                    return found->value;
                }
            }
        }
    }
    ++id.data->reads;
    char lower[128];
    const CRntString* source_name = &id.data->string;
    UnkInlineString_CSoundSystemATK text;
    CRntString_Assign(reinterpret_cast<CRntString*>(&text), source_name);
    lower[0] = 0;
    u64 full_length = __builtin_strlen(*reinterpret_cast<const char**>(&text));
    if (static_cast<int>(full_length) != 0) {
        u64 length = full_length & 0xffffffff;
        u64 i = 0;
        do {
            u8 c = (*reinterpret_cast<const u8**>(&text))[i];
            lower[i] = static_cast<u32>(c - 'A') < 26u ? c + 32 : c;
        } while (++i != length);
        lower[length] = 0;
    }
    {
        UnkInlineString_CSoundSystemATK other(0);
        CRntString_AssignCString(reinterpret_cast<CRntString*>(&other), lower);
        CRntString_Assign(reinterpret_cast<CRntString*>(&text), reinterpret_cast<CRntString*>(&other));
    }
    u64 remaining = *reinterpret_cast<u32*>(&text.str[8]);
    const char* source = "";
    if (*reinterpret_cast<const char**>(&text))
        source = *reinterpret_cast<const char**>(&text);
    strcpy(g_unk_7108b6b910, source);
    if (remaining != 0) {
        u8* p = reinterpret_cast<u8*>(g_unk_7108b6b910);
        do {
            if (0x19 < static_cast<u32>(*p - 0x61) && 9 < (static_cast<u32>(*p - 0x30) & 0xff))
                *p = '_';
            ++p;
            --remaining;
        } while (remaining != 0);
    }
    CFilePathStrId made(g_unk_7108b6b910, true);
    if (UnkIdMap* m = g_unk_7101d685c8) {
        u64 key = id.data->Key();
        m->Insert(key, made);
    }
    return made;
}

// ---- the voices and the sound files ----

using base::global::CRntVector;
using base::global::CStrId;
using base::snd::SoundHandle;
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

    // The handle on a voice of the pool.
    SoundHandle HandleOf(UnkSoundVoice* voice) const {
        u32 index = BlockFreeList_IndexOf(
            reinterpret_cast<UnkVoicePool_b56*>(const_cast<u8*>(pool)), reinterpret_cast<UnkSoundVoice2_b56*>(voice));
        SoundSlot* slot = slots + index;
        return {slot, slot->serial};
    }
};
static_assert(__builtin_offsetof(UnkSoundSystemVoices, slots) == 0x3c0, "UnkSoundSystemVoices placeholder layout");
static_assert(__builtin_offsetof(UnkSoundSystemVoices, files) == 0x4c8, "UnkSoundSystemVoices placeholder layout");
static_assert(__builtin_offsetof(UnkSoundSystemVoices, mutex) == 0x400568, "UnkSoundSystemVoices placeholder layout");

// The key of the file `path` names, by its sanitised path.
static inline u64 FileKey(const CFilePathStrId& path) {
    CFilePathStrId clean = fn_71000f63b0(path);
    return clean.data->Key();
}

// ---- fn_71000ffe2c: the voice commands ----

// Runs `set` on the first voice of the list with the payload's id (its first word).
template <class F>
static inline void ForVoice(const CRntVector<UnkSoundVoice*>& voices, const s32* payload, F set) {
    for (UnkSoundVoice* voice : voices) {
        if (voice->id == payload[0]) {
            set(voice);
            break;
        }
    }
}

// Voice command 1: turns on a voice's flag (payload[1] picks the list) when the payload asks for it
// and it is not on yet.
void fn_7100100088(UnkSoundSystemATK* self, const s32* payload) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* voices = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&voices->mutex);
    auto set = [payload](UnkSoundVoice* voice) {
        bool enable = payload[2] != 0;
        if (voice->field_0x121 != enable && enable)
            fn_7100105034(voice);
    };
    if (payload[1])
        ForVoice(voices->plain, payload, set);
    else
        ForVoice(voices->flagged, payload, set);
}

// Applies a voice command (a payload of words, the voice's id first) under the voice mutex: 0 sets
// a voice's flag at +0x119 (payload[1] picks the list), 1 is fn_7100100088's, 2 sets a slot's three
// words, 3 a voice's +0xc8 (payload[2] picks the list) and 4 a voice's +0x114 in the second list.
// Nothing happens while the global flag g_unk_7108b6ab60 is set.
void fn_71000ffe2c(UnkSoundSystemATK* self, u32 command, const s32* payload) {
    if (!payload)
        return;
    UnkSoundSystemVoices* voices = reinterpret_cast<UnkSoundSystemVoices*>(self);
    switch (command) {
    case 0: {
        if (g_unk_7108b6ab60)
            return;
        fn_7100132cd0();
        UnkMutexLock lock(&voices->mutex);
        auto set = [payload](UnkSoundVoice* voice) { voice->field_0x119 = payload[2] != 0; };
        if (payload[1])
            ForVoice(voices->plain, payload, set);
        else
            ForVoice(voices->flagged, payload, set);
        return;
    }
    case 1:
        fn_7100100088(self, payload);
        return;
    case 2: {
        if (g_unk_7108b6ab60)
            return;
        fn_7100132cd0();
        UnkMutexLock lock(&voices->mutex);
        s32* slot = voices->field_0x214[payload[0]];
        slot[0] = payload[1];
        slot[1] = payload[2];
        slot[2] = payload[3];
        return;
    }
    case 3: {
        if (g_unk_7108b6ab60)
            return;
        fn_7100132cd0();
        UnkMutexLock lock(&voices->mutex);
        auto set = [payload](UnkSoundVoice* voice) { voice->field_0xc8 = payload[1]; };
        if (payload[2])
            ForVoice(voices->plain, payload, set);
        else
            ForVoice(voices->flagged, payload, set);
        return;
    }
    case 4: {
        if (g_unk_7108b6ab60)
            return;
        fn_7100132cd0();
        UnkMutexLock lock(&voices->mutex);
        ForVoice(voices->plain, payload, [payload](UnkSoundVoice* voice) { voice->field_0x114 = payload[1]; });
        return;
    }
    }
}

// ---- the sound files' users ----

// The text of a file-path id's pooled data (a CRntString at +0x10), with the count of its reads at
// +0x44 (a word that may alias the id: the original reloads it after each increment).
static inline const CRntString& PathString(const CFilePathStrId& id) {
    ++id.data->reads;
    return id.data->string;
}
static inline const char* PathChars(const CFilePathStrId& id) {
    const char* s = PathString(id).data;
    return s ? s : g_empty_text;
}

// Releases the sound file `path` names (made absolute with a leading '/', then sanitised by
// fn_71000f63b0): when the map knows it, the sound thread is told (command 30 with its key), and
// the file's last user also takes its key off the list. Whether the map knew it; true while the
// global flag g_unk_7108b6ab60 is set.
bool fn_7100100b1c(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return true;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    CRntString name(PathString(path));
    if (path.data != &g_file_path_pool->empty && PathChars(path)[0] != '/') {
        CRntString_AssignCString(&name, "/");
        CRntString_AppendCString(&name, PathChars(path));
    }
    CFilePathStrId clean = fn_71000f63b0(UnkPathId_ovb0109(name).id);
    u64 key = clean.data->Key();
    if (!system->files.Find(key))
        return false;
    u64 payload = key;
    fn_71000faac4(self, 0x1e, &payload);
    if (--system->files.At(key)->users == 0)
        system->used_keys.Remove(key);
    return true;
}

// Takes a use of the sound file `path` names, found as in fn_7100100b1c: the sound thread is told
// (command 29 with its key) and the file's first user puts its key on the list. The same result.
bool fn_7100100804(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return true;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    CRntString name(PathString(path));
    if (path.data != &g_file_path_pool->empty && PathChars(path)[0] != '/') {
        CRntString_AssignCString(&name, "/");
        CRntString_AppendCString(&name, PathChars(path));
    }
    CFilePathStrId clean = fn_71000f63b0(UnkPathId_ovb0109(name).id);
    u64 key = clean.data->Key();
    if (!system->files.Find(key))
        return false;
    u64 payload = key;
    fn_71000faac4(self, 0x1d, &payload);
    UnkSoundFile* file = system->files.At(key);
    if (file->users == 0)
        system->used_keys.PushBack(key);
    ++file->users;
    return true;
}

// Queues command 4 for the loaded file `path` names and counts one more user of it, whose key goes on
// the list with the first one. Whether the file is loaded.
bool fn_71000fc18c(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    CFilePathStrId clean = fn_71000f63b0(path);
    u64 key = clean.data->Key();
    if (!system->files.Find(key))
        return false;
    u64 payload = key;
    fn_71000faac4(self, 4, &payload);
    UnkSoundFile* file = system->files.At(key);
    if (file->users == 0)
        system->file_keys.PushBack(key);
    ++file->users;
    return true;
}

// Command 5's payload: a file's key and a flag.
struct UnkFileReleasePayload {
    u64 key;
    u32 flag;
};

// The reverse of fn_71000fc18c: queues command 5 and counts one user less; the last one takes the key
// off the list.
bool fn_71000fc3c0(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    CFilePathStrId clean = fn_71000f63b0(path);
    u64 key = clean.data->Key();
    if (!system->files.Find(key))
        return false;
    UnkFileReleasePayload payload = {key, 0};
    fn_71000faac4(self, 5, &payload);
    if (--system->files.At(key)->users == 0)
        system->file_keys.Remove(key);
    return true;
}

// Whether the file `name` names is loaded.
bool fn_7100100170(UnkSoundSystemATK* self, const char* name) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    CFilePathStrId clean = fn_71000f63b0(CFilePathStrId(name, true));
    return system->files.Find(clean.data->Key()) != nullptr;
}

// ---- the voices by path and by name ----

// The second list's voices of the file `path` names are looked up by its key (FileKey).

// Applies a value to the first voice of the path. Whether there is one.
bool fn_71000fdfd8(UnkSoundSystemATK* self, const CFilePathStrId& path, f32 value) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key) {
            fn_7100105a80(reinterpret_cast<UnkSound*>(voice), value, 0.0f);
            return true;
        }
    }
    return false;
}

void fn_7100105b90(UnkSoundVoice* voice);

// As fn_71000fdfd8, or with `by_voice` through fn_7100105b90 on the voice.
bool fn_71000fe0dc(UnkSoundSystemATK* self, const CFilePathStrId& path, bool by_voice, f32 value) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    if (!by_voice)
        return fn_71000fdfd8(self, path, value);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key) {
            fn_7100105b90(voice);
            return true;
        }
    }
    return false;
}

// Fades the first voice of the path out (`on`) or in over `time`. Whether there is one.
bool fn_71000fe2f8(UnkSoundSystemATK* self, const CFilePathStrId& path, bool on, f32 time) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key) {
            if (on)
                fn_7100105bac(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            else
                fn_7100105c00(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            return true;
        }
    }
    return false;
}

// The same with the voice's second fade.
bool fn_71000fe774(UnkSoundSystemATK* self, const CFilePathStrId& path, bool on, f32 time) {
    if (g_unk_7108b6ab60)
        return false;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key) {
            if (on)
                fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            else
                fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            return true;
        }
    }
    return false;
}

// Moves the first voice of the path to `value` over `time`.
void fn_71000fe56c(UnkSoundSystemATK* self, const CFilePathStrId& path, f32 time, f32 value) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key) {
            fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(voice), value, false, time);
            break;
        }
    }
}

// The value at +0xec of the first voice of the path, 0 without one.
f32 fn_71000fe680(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return 0.0f;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key)
            return voice->field_0xec;
    }
    return 0.0f;
}

// How many voices of the first list play the path.
u32 fn_71000fd308(void* member, const CFilePathStrId* path) {
    if (g_unk_7108b6ab60)
        return 0;
    UnkSoundSystemVoices* system = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(*path);
    u32 count = 0;
    for (UnkSoundVoice* voice : system->flagged) {
        if (voice->path.data->Key() == key)
            ++count;
    }
    return count;
}

// The handle of the first voice of the path: the empty handle with the sound off, no sound (null, -1)
// without one.
SoundHandle fn_71000fd778(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return g_unk_7108b6c460;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(path);
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() == key)
            return system->HandleOf(voice);
    }
    return {nullptr, -1};
}

// The same for the first voice of the path that is requested and not stopped, with its value at
// +0x104 below zero.
UnkPlayingHandle_ovb0074 fn_71000fe418(void* member, base::global::StringPoolEntry** path, u32 flags) {
    if (g_unk_7108b6ab60)
        return {reinterpret_cast<UnkPlayingRef_ovb0074*>(g_unk_7108b6c460.ref),
                static_cast<u64>(g_unk_7108b6c460.serial)};
    UnkSoundSystemVoices* system = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    u64 key = FileKey(*reinterpret_cast<const CFilePathStrId*>(path));
    for (UnkSoundVoice* voice : system->plain) {
        if (voice->path.data->Key() != key)
            continue;
        if (!(voice->field_0x118 || voice->field_0x11b || voice->field_0x11a))
            continue;
        if (voice->field_0x104 < 0.0f) {
            SoundHandle handle = system->HandleOf(voice);
            return {reinterpret_cast<UnkPlayingRef_ovb0074*>(handle.ref), static_cast<u64>(handle.serial)};
        }
    }
    return {nullptr, ~0ull};
}

// The handle of the first list's voice named `id`: the first one, or with `lowest` the one of the
// lowest priority. The empty handle without one or with the sound off.
SoundHandle fn_71000fcd10(UnkSoundSystemATK* self, const CStrId& id, bool lowest) {
    if (g_unk_7108b6ab60)
        return g_unk_7108b6c460;
    UnkSoundSystemVoices* system = reinterpret_cast<UnkSoundSystemVoices*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);
    UnkSoundVoice* found = nullptr;
    f32 best = FLT_MAX;
    for (u32 i = 0; i < system->flagged.count; ++i) {
        UnkSoundVoice* voice = system->flagged[i];
        if (voice->name.data != &g_string_pool->empty && voice->name.data == id.data) {
            if (!lowest) {
                found = voice;
                break;
            }
            f32 priority = voice->priority;
            if (best > priority) {
                best = priority;
                found = voice;
            }
        }
    }
    if (!found)
        return g_unk_7108b6c460;
    return system->HandleOf(found);
}

// ---- fn_71000fe1f8: a playing stream's position ----

// A stream the sound system plays (placeholder name): fn_71000f4e44 gives the hash of its file's
// id (0 while it has none), fn_71000f4b14 how far it has played (its position over its rate).
struct UnkSoundStream;
u64 fn_71000f4e44(UnkSoundStream* stream);
f32 fn_71000f4b14(UnkSoundStream* stream);

// A node of the sound system's list of streams.
struct UnkSoundStreamNode {
    u8 pad_0x0[0x8];
    UnkSoundStream* stream;
    UnkSoundStreamNode* next;
};

struct UnkSoundSystemStreams {
    u8 pad_0x0[0x400810];
    UnkSoundStreamNode* field_0x400810;  // the first node
};

// How far the first stream of the file `path` names (sanitised by fn_71000f63b0) has played,
// under the voice mutex; 0 when no stream plays it or while the global flag g_unk_7108b6ab60 is set.
f32 fn_71000fe1f8(UnkSoundSystemATK* self, const CFilePathStrId& path) {
    if (g_unk_7108b6ab60)
        return 0.0f;
    fn_7100132cd0();
    UnkMutexLock lock(&reinterpret_cast<UnkSoundSystemVoices*>(self)->mutex);
    u64 key = FileKey(path);
    for (UnkSoundStreamNode* node = reinterpret_cast<UnkSoundSystemStreams*>(self)->field_0x400810; node;
         node = node->next) {
        UnkSoundStream* stream = node->stream;
        if (stream && fn_71000f4e44(stream) == key)
            return fn_71000f4b14(stream);
    }
    return 0.0f;
}

// ---- fn_71000f68bc: the sound system's constructor ----

#include "base/BlockFreeList.h"
#include "base/UnkChainedMap.h"
#include "base/global/CRntVector.h"

// A sub-object at 0x278 whose constructor (fn_71001045c0) builds the array at its +8.
struct UnkSoundSub_0x278 {
    u8 pad_0x0[0x30];
    s32 field_0x30[0x13];
    s32 field_0x7c[8];
    s32 field_0x9c[11];
};
void fn_71001045c0(UnkSoundSub_0x278* self);

// An array of words with a growth step and the room for `n` of them reserved.
static inline void UnkInitWords(base::global::CRntVector<u64>* v, u32 step, u32 n) {
    v->data = nullptr;
    v->count = 0;
    v->capacity = 0;
    v->step = step;
    v->grow_on_access = true;
    v->flags = 0xb;
    v->allocator = GetDefaultAllocator();
    v->Reserve(n);
}

// The members from 0x388: a word, the block free list and an array.
struct UnkSoundSub_0x388 {
    u64 field_0x0;
    u8 pad_0x8[8];
    BlockFreeList list;
    base::global::CRntVector<u64> field_0x38;
};

// What the constructor and fn_71000f7800 set (placeholder names; the command queue of
// base/snd/UnkSoundSystemATK.h lies between 0x500 and 0x400788 and the constructor leaves it alone).
struct UnkSoundSystemMembers {
    UnkChainedMap field_0x0;
    void* field_0x48;
    void* field_0x50;
    void* field_0x58;
    void* field_0x60;
    void* field_0x68;
    u8 pad_0x70[8];
    void* field_0x78;
    void* field_0x80;
    void* field_0x88;
    void* field_0x90;
    void* field_0x98;
    f32 field_0xa0[3];
    f32 field_0xac[3];
    f32 field_0xb8[3];
    f32 field_0xc4[3];
    bool field_0xd0;
    bool field_0xd1;
    u8 pad_0xd2[2];
    f32 field_0xd4;
    f32 field_0xd8;
    u32 field_0xdc;
    f32 field_0xe0;
    f32 field_0xe4;
    u32 field_0xe8;
    u8 pad_0xec[4];
    u32 field_0xf0;
    UnkSndChannelFade_l0ff4e4 field_0xf4[8];
    f32 field_0x194[8];
    f32 field_0x1b4[8];
    f32 field_0x1d4[8];
    f32 field_0x1f4[8];
    u8 pad_0x214[0x64];
    UnkSoundSub_0x278 field_0x278;
    bool field_0x340[7];
    bool field_0x347;
    u32 field_0x348;
    s32 field_0x34c[8];
    bool field_0x36c;
    u8 pad_0x36d[3];
    u32 field_0x370;
    u8 pad_0x374[4];
    f32 field_0x378;
    u8 pad_0x37c[4];
    u32 field_0x380;
    u8 pad_0x384[4];
    UnkSoundSub_0x388 field_0x388;
    u8 pad_0x3e8[8];
    base::global::CRntVector<u64> field_0x3f0;
    base::global::CRntVector<u64> field_0x418;
    base::global::CRntVector<u64> field_0x440;
    base::global::CRntVector<u64> field_0x468;
    base::global::CRntVector<u64> field_0x490;
    UnkChainedMap field_0x4b8;
    s32 field_0x500;
    s32 field_0x504;
    s32 field_0x508;
    s32 field_0x50c;
    s32 field_0x510;
    s32 field_0x514;
    s32 field_0x518;
    s32 field_0x51c;
    u8 pad_0x520[0x400000];
    u32 field_0x400520;
    u32 field_0x400524;
    nn::os::MutexType field_0x400528;
    nn::os::MutexType field_0x400548;
    nn::os::MutexType field_0x400568;
    void* field_0x400588[0x40];
    UnkChainedMap field_0x400788;
    UnkChainedMap field_0x4007d0;  // the streams (fn_71000fe1f8 walks it)
    base::global::CRntVector<u64> field_0x400818;
    base::global::CRntVector<u64> field_0x400840;
    u8 pad_0x400868[8];
    u64 field_0x400870;
    u64 field_0x400878;
};
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x278) == 0x278, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x388) == 0x388, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x4b8) == 0x4b8, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x400818) == 0x400818, "UnkSoundSystemMembers layout");
static_assert(__builtin_offsetof(UnkSoundSystemMembers, field_0x400870) == 0x400870, "UnkSoundSystemMembers layout");

// Builds the sound system's maps (11 buckets each), arrays (four reserved: three for 32 words
// growing by 16, one for 0x800 growing by 0x200, and one more of those at the end), the block free
// list at 0x398 and the sub-object at 0x278, and sets its scalar members (1.0 scales, a 4).
// NON_MATCHING(minor): the same stores and calls; the original addresses the arrays at 0x3c0-0x468
// and the maps at 0x4b8 and 0x400788 through a register holding the member's address (and merges the
// maps' zeroed words into other store pairs), so the instructions from 0x3c0's array on are scheduled
// and registered differently.
void fn_71000f68bc(UnkSoundSystemATK* object) {
    UnkSoundSystemMembers* self = reinterpret_cast<UnkSoundSystemMembers*>(object);
    new (&self->field_0x0) UnkChainedMap();
    self->field_0x0.ResizeBuckets(11);
    for (u32 i = 0; i < 3; ++i)
        self->field_0xa0[i] = 0.0f;
    for (u32 i = 0; i < 3; ++i)
        self->field_0xac[i] = 0.0f;
    for (u32 i = 0; i < 3; ++i)
        self->field_0xb8[i] = 0.0f;
    for (u32 i = 0; i < 3; ++i)
        self->field_0xc4[i] = 0.0f;
    self->field_0xd1 = true;
    self->field_0xd4 = 1.0f;
    self->field_0xd8 = 1.0f;
    self->field_0xdc = 4;
    self->field_0xe0 = 1.0f;
    self->field_0xe4 = 1.0f;
    self->field_0xe8 = 0;
    self->field_0xf0 = 0;
    for (UnkSndChannelFade_l0ff4e4& fade : self->field_0xf4) {
        fade.current = 0;
        fade.from = 0;
        fade.to = 0;
        fade.time = 0.0f;
        fade.elapsed = 0.0f;
    }
    fn_71001045c0(&self->field_0x278);
    self->field_0x348 = 0;
    self->field_0x36c = false;
    self->field_0x370 = 0;
    for (u32 i = 0; i < 7; ++i)
        self->field_0x340[i] = false;
    self->field_0x378 = 1.0f;
    self->field_0x380 = 1;
    UnkSoundSub_0x388* sub = &self->field_0x388;
    sub->field_0x0 = 0;
    BlockFreeList_Construct(&sub->list);
    new (&sub->field_0x38) base::global::CRntVector<u64>(0xf);
    UnkInitWords(&self->field_0x3f0, 0x10, 0x20);
    UnkInitWords(&self->field_0x418, 0x10, 0x20);
    UnkInitWords(&self->field_0x440, 0x10, 0x20);
    UnkInitWords(&self->field_0x468, 0x200, 0x800);
    new (&self->field_0x490) base::global::CRntVector<u64>(0xf);
    new (&self->field_0x4b8) UnkChainedMap();
    self->field_0x4b8.ResizeBucketsPtrFirst(11);
    new (&self->field_0x400788) UnkChainedMap();
    self->field_0x400788.ResizeBucketsPtrFirst(11);
    new (&self->field_0x4007d0) UnkChainedMap();
    self->field_0x4007d0.ResizeBucketsPtrFirst(11);
    UnkInitWords(&self->field_0x400818, 0x200, 0x800);
    new (&self->field_0x400840) base::global::CRntVector<u64>(0xf);
    self->field_0x400870 = 0;
    self->field_0x400878 = 0;
}

// ---- fn_71000ffa68: stopping a sound ----

// The game's handle on a playing sound, as the stop command reads it: the voice's id, a second
// id sent after the stop and whether the voice has one.
struct UnkSoundHandle_0faac4 {
    u8 pad_0x0[0xc4];
    s32 id;
    u8 pad_0xc8[0x24];
    s32 field_0xec;
    u8 pad_0xf0[0x30];
    bool field_0x120;
};
static_assert(__builtin_offsetof(UnkSoundHandle_0faac4, field_0x120) == 0x120, "UnkSoundHandle_0faac4 placeholder layout");

// What the stop commands send: the voice's id, whether to skip the fade-out and the fade's length.
struct UnkSoundStop {
    s32 id;
    u32 immediate;
    f32 fade;
};

// The fade, at least 0.06 s (a NaN stays).
static inline f32 StopFade(f32 fade) { return !(fade <= 0.06f) ? fade : 0.06f; }

// Stops `sound` (command 0x17 when it has the second id, else 10). Unless `immediate` is set, a
// voice with the second id is then sent command 0x18.
// The early return keeps the 0x18 and 10 calls apart until the branch folder merges them, which
// gives the original's schedule (a shared call block from the start schedules their stores early).
void fn_71000ffa68(UnkSoundSystemATK* self, UnkSoundHandle_0faac4* sound, bool immediate, f32 fade) {
    fn_7100132cd0();
    if (!sound)
        return;
    if (sound->field_0x120) {
        UnkSoundStop stop = {sound->id, immediate, StopFade(fade)};
        fn_71000faac4(self, 0x17, &stop);
        if (immediate)
            return;
        s32 next[2] = {sound->id, sound->field_0xec};
        fn_71000faac4(self, 0x18, next);
        return;
    }
    UnkSoundStop stop = {sound->id, immediate, StopFade(fade)};
    fn_71000faac4(self, 10, &stop);
}

// ---- fn_71000f7800: setting up the sound system ----

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/math/UnkZeroVector3.h"

// The audio output types the check at the start uses. The matching build's SDK headers have no
// audio output; the port's runtime has neither these nor nn::os::SystemEvent, so those are spelled
// out here with the console's layout (an event and its state byte at +0x28).
namespace nn::audio {
void InitializeAudioOutParameter(AudioOutParameter* parameter);
void CloseAudioOut(AudioOut* out);
}  // namespace nn::audio
#ifdef NNSDK
#include <nn/audio/audio_Common.h>
#else
namespace nn::os {
struct SystemEvent {
    u8 storage[0x28];
    u8 state;
};
}  // namespace nn::os
namespace nn::audio {
struct AudioDeviceName {
    char raw_name[0x100];
};
}  // namespace nn::audio
#endif
namespace nn::os {
void DestroySystemEvent(SystemEventType* event);
}  // namespace nn::os
namespace nn::audio {
s32 OpenDefaultAudioOut(AudioOut* out, nn::os::SystemEvent* event, const AudioOutParameter& parameter);
s32 SetAudioDeviceOutputVolume(const AudioDeviceName* device, f32 volume);
}  // namespace nn::audio

// An event the opener may set up, destroyed with the scope.
struct UnkScopedSystemEvent {
    nn::os::SystemEvent event;
    UnkScopedSystemEvent() { reinterpret_cast<u8*>(&event)[0x28] = 0; }
    ~UnkScopedSystemEvent() {
        if (reinterpret_cast<u8*>(&event)[0x28])
            nn::os::DestroySystemEvent(reinterpret_cast<nn::os::SystemEventType*>(&event));
    }
};

// Whether the console has an audio output to open (it is opened and closed again).
static inline bool CanOpenAudioOut() {
    nn::audio::AudioOut out;
    UnkScopedSystemEvent event;
    nn::audio::AudioOutParameter parameter;
    nn::audio::InitializeAudioOutParameter(&parameter);
    parameter.sample_rate = 0;
    parameter.channel_count = 0;
    s32 result = nn::audio::OpenDefaultAudioOut(&out, &event.event, parameter);
    if (result == 0)
        nn::audio::CloseAudioOut(&out);
    return result == 0;
}

static_assert(__builtin_offsetof(UnkAtkHeap, field_0x68) == 0x68, "UnkAtkHeap placeholder layout");

static inline void* Allocate(UnkAtkHeap* heap, u64 size, u64 align) {
    heap->last = fn_71000813e4(&heap->allocator, size, align, 0xb);
    if (heap->hook)
        heap->hook(heap->hook_arg, heap);
    return heap->last;
}

// The sub-allocator for the engine's work buffers and the two engine heaps, with their memory
// (0x600000, 0x800000 and 0x6000000 bytes). The sound system is published in g_unk_7101d685c8.
extern char g_unk_7101d69000[];
extern char g_unk_7102369000[];
extern char g_unk_7102b69000[];
void fn_7100081500(base::UnkSubAllocator* self);  // shuts the sub-allocator down

// The nn::atk objects this sets up (static, in the library's data) and the library functions
// used, all of them the statically linked library's (status L); names are placeholders.
extern u8 g_unk_7108b6acf8[] __attribute__((visibility("hidden")));  // the listeners and effects
extern u8 g_unk_7108b6ad30[] __attribute__((visibility("hidden")));  // the sound category's registry record
extern u8 g_unk_7108b6b1c8[] __attribute__((visibility("hidden")));  // the async thread
void fn_710120a2c0(void* params);
u64 fn_710120a344(void* params);
bool fn_710120ade0(void* params, void* buffer, u64 size);
void fn_7101229134(void* self, void (*callback)(), void* arg);
void fn_710120b108(void (*callback)(), void* arg);
void fn_710120b148(void (*callback)(), void* arg);
bool fn_7101204810(void* archive, void* path);
u32 fn_710120fa40(void* object);
void fn_7101204aa8(void* archive, void* buffer, u64 size);
u64 fn_7101208d84(void* manager, void* archive);
void fn_7101208db0(void* manager, void* archive, void* buffer, u64 size);
u64 fn_71012079b0(void* player, void* archive);
s32 fn_71012079b8(void* player, void* archive);
u64 fn_7101207818(void* archive);
void fn_7101207598(void* player, void* archive, void* data_manager, void* buffer, u64 size, void* stream_buffer,
                   u64 stream_size, u64 x7);
u64 fn_7101206088(void* manager, void* archive);
void fn_71012060d8(void* manager, void* archive, void* buffer, u64 size);
void fn_710120621c(void* manager, void* player);
void fn_7101206010(void* listener, const void* matrix);
void fn_710120602c(void* listener, f32 value);
void fn_7101206034(void* listener, f32 value);
void fn_7101206024(void* listener, f32 value);
void fn_7101233798(void* effect, u32 value);
void fn_7101233c4c(void* effect, u32 value);
void fn_7101233cd4(void* effect, const u32* value, u32 x2);
void fn_7101233e14(void* effect, u64 value);
void fn_7101233e30(void* effect, u64 value);
void fn_7101233ebc(void* effect, f32 value);
void fn_7101234ad0(void* effect, u32 value);
void fn_7101234be0(void* effect, u32 value);
void fn_7101234c50(void* effect, u32 value);
void fn_7101234cc0(void* effect, f32 value);
void fn_7101234d28(void* effect, u64 value);
void fn_7101234470(void* effect, u32 value);
void fn_710120a0ac(void* player, u32 count);
void fn_7101214bd0(void* self, u32 mode, u32 x2);

// The engine's callbacks (game code) and the sound archive's path.
void fn_71000f6770();
void fn_71000f6880();
void fn_71000f6890();
extern void* g_unk_7101a1bb18;  // the archive's path

// This unit's other set-up steps.
void fn_71000f36f8(void* block);
void CSoundSystemATK_CreateBlockPool0x128(void* list, u64 count, u32 flags, base::UnkSubAllocator* allocator);  // base/UnkBlockArrayPool.h
void fn_71000f88b8(UnkSoundSystemATK* self);
struct UnkTunableSoundSystem_l0f8b30;
void fn_71000f8b30(UnkTunableSoundSystem_l0f8b30* self);
bool fn_71000f9450(UnkSoundSystemATK* self);
void fn_7100104600(void* self);
void fn_71000f95b0(void* arg);

// The resource registry's entry the sound category is added with (as src/game/UnkActorDefFactory.cpp
// lays it out: the category's record, no factory, three ids and two callbacks).
struct UnkSoundRegistryEntry {
    void* desc;
    void* factory;
    base::global::CStrId id;
    base::global::CFilePathStrId path_0x18;
    base::global::CFilePathStrId path_0x20;
    void* context_0x28;
    void (*function_0x30)();
    void* context_0x38;
    void (*function_0x40)();
};
static_assert(sizeof(UnkSoundRegistryEntry) == 0x48, "UnkSoundRegistryEntry layout");
struct UnkRegistry_7100d92158;
struct UnkEntry_7100d92158;

// A word set to zero on first use (two of them, header statics).
struct UnkZeroWord {
    u32 value;
    UnkZeroWord() { value = 0; }
};
inline UnkZeroWord& SoundZeroWordA() {
    static UnkZeroWord s_word;
    return s_word;
}
inline UnkZeroWord& SoundZeroWordB() {
    static UnkZeroWord s_word;
    return s_word;
}

// Sets up the sound system: checks that an audio output can be opened, creates the engine's heaps
// and objects (the sound archive, its player and data manager, the listener, four effects), the
// sound system's own tables and the async thread, and sets the output volumes (the TV at half).
// False, with sound turned off (g_unk_7108b6ab60), when there is no output or the engine fails.
// NON_MATCHING(major): written from the original's behaviour, not compared instruction by
// instruction. The listener's direction is nn::util::SinCosEst of 0 inlined in the original; with
// a zero angle its polynomial gives exactly 0 and 1, which are written here directly.
bool fn_71000f7800(UnkSoundSystemATK* object) {
    UnkSoundSystemMembers* self = reinterpret_cast<UnkSoundSystemMembers*>(object);
    if (!CanOpenAudioOut()) {
        g_unk_7108b6ab60 = true;
        return false;
    }
    fn_7100081330(&g_unk_7108b69000, g_unk_7101d69000, g_unk_7101d69000 + 0x600000, "DLM", 0);
    u8 params[0x98];
    fn_710120a2c0(params);
    u64 size = fn_710120a344(params);
    void* work = fn_71000813e4(&g_unk_7108b69000, size, 4, 0xb);
    self->field_0x48 = work;
    if (!fn_710120ade0(params, work, size))
        goto fail;
    {
        UnkAtkHeap* heap = &g_unk_7108b69038;
        fn_7100081330(&heap->allocator, g_unk_7102369000, g_unk_7102369000 + 0x800000, "ATKHeap", 0);
        fn_710120b198(heap->heap, g_unk_7102369000, 0x800000);
        heap->field_0x60 = 0;
        heap->field_0x68 = 0;
        heap->hook_arg = nullptr;
        heap->last = nullptr;
        heap->hook = nullptr;
        UnkAtkHeap* big = &g_unk_7108b690a8;
        fn_7100081330(&big->allocator, g_unk_7102b69000, g_unk_7102b69000 + 0x6000000, "ATKHeap", 0);
        fn_710120b198(big->heap, g_unk_7102b69000, 0x6000000);
        big->last = nullptr;
        big->field_0x60 = 0;
        big->field_0x68 = 0;
        big->hook = nullptr;
        big->hook_arg = nullptr;
        for (u64 i = 0; i < 0x40; ++i) {
            void* block = Allocate(heap, 0x80, 8);
            fn_71000f36f8(block);
            self->field_0x400588[i] = block;
        }
        CSoundSystemATK_CreateBlockPool0x128(&self->field_0x388, 0x80, 0xb, &heap->allocator);
        fn_7101229134(fn_7101228d6c(), fn_71000f6770, nullptr);
        fn_710120b108(fn_71000f6880, nullptr);
        fn_710120b148(fn_71000f6890, nullptr);
        {
            UnkSoundRegistryEntry entry{g_unk_7108b6ad30,
                                        nullptr,
                                        base::global::CStrId::Empty(),
                                        g_empty_file_path_id,
                                        base::global::CFilePathStrId(base::global::StrIdInline(), nullptr, true),
                                        nullptr,
                                        reinterpret_cast<void (*)()>(fn_71000204c4),
                                        nullptr,
                                        reinterpret_cast<void (*)()>(fn_71000204cc)};
            fn_710002002c(g_unk_7101d4bbc0, *reinterpret_cast<const UnkEntry_7100d92158*>(&entry));
        }
        auto* archive = reinterpret_cast<UnkUnit2771Obj*>(g_unk_7108b6bd10);
        if (!fn_7101204810(archive, g_unk_7101a1bb18))
            goto fail;
        auto* block = reinterpret_cast<UnkAtkStatics_7108b6abc8*>(g_unk_7108b6abc8);
        u32 archive_size = fn_710120fa40(archive->field_0x2a0);
        void* buffer = fn_71000813e4(&g_unk_7108b69000, archive_size, 0x1000, 0xb);
        self->field_0x58 = buffer;
        fn_7101204aa8(archive, buffer, archive_size);
        u8* data_manager = block->field_0x108.data_manager;
        u64 dm_size = fn_7101208d84(data_manager, archive);
        void* dm_buffer = fn_71000813e4(&g_unk_7108b69000, dm_size, 8, 0xb);
        self->field_0x68 = dm_buffer;
        fn_7101208db0(data_manager, archive, dm_buffer, dm_size);
        u8* player = block->field_0x108.player;
        u64 stream_unit = fn_71012079b0(player, archive);
        s32 stream_count = fn_71012079b8(player, archive);
        u64 stream_size = stream_unit * stream_count;
        self->field_0x60 = Allocate(heap, stream_size, 0x1000);
        u64 player_size = fn_7101207818(archive);
        void* player_buffer = fn_71000813e4(&g_unk_7108b69000, player_size, 0x1000, 0xb);
        self->field_0x50 = player_buffer;
        fn_7101207598(player, archive, data_manager, player_buffer, player_size, self->field_0x60,
                      stream_size, 0);
        auto* manager = reinterpret_cast<UnkArchiveManager_7108b6acd0*>(block->field_0x108.manager);
        u64 manager_size = fn_7101206088(manager, archive);
        void* manager_buffer = fn_71000813e4(&g_unk_7108b69000, manager_size, 0x1000, 0xb);
        self->field_0x78 = manager_buffer;
        fn_71012060d8(manager, archive, manager_buffer, manager_size);
        fn_710120621c(manager, block);
        manager->field_0x40 = 0x20;
        manager->field_0x48 = 5.6666665f;

        // The listener: at (0, 0, -3), up (0, 1, 0), facing along -z.
        self->field_0xa0[0] = 0.0f;
        self->field_0xa0[1] = 1.0f;
        self->field_0xa0[2] = 0.0f;
        self->field_0xac[0] = 0.0f;
        self->field_0xac[1] = 0.0f;
        self->field_0xac[2] = -3.0f;
        self->field_0xb8[1] = 0.0f;
        self->field_0xb8[0] = -0.0f;  // -sin(0)
        self->field_0xb8[2] = -1.0f;  // -cos(0)
        self->field_0xc4[0] = g_unk_710164779c.x;
        self->field_0xc4[1] = g_unk_710164779c.y;
        self->field_0xc4[2] = g_unk_710164779c.z;
        self->field_0xd0 = true;
        fn_71000f88b8(object);
        u8* listeners = g_unk_7108b6acf8;
        u8* listener = listeners + 0x1c8;
        {
            f32 position[4] = {self->field_0xc4[0], self->field_0xc4[1], self->field_0xc4[2], 0.0f};
            fn_7101206010(listener, position);
        }
        fn_710120602c(listener, 5.0f);
        fn_7101206034(listener, 5.0f);
        fn_7101206024(listener, 5.0f);
        // Exchanges the `prev` links of two intrusive list nodes (at +0x248 and +0) and repairs the `next` links.
        {
            auto* head_a = reinterpret_cast<UnkAtkListNode*>(listeners + 0x248);
            auto* head_b = reinterpret_cast<UnkAtkListNode*>(listeners);
            UnkAtkListNode* a = head_a->prev;
            head_a->prev = head_b->prev;
            a->next = head_b;
            head_a->prev->next = head_a;
            head_b->prev = a;
        }
        fn_7100104600(&self->field_0x278);
        for (u64 i = 0; i < 8; ++i)
            self->field_0x194[i] = 0.0f;
        for (u64 i = 0; i < 8; ++i)
            self->field_0x1b4[i] = 2.0f;
        for (u64 i = 0; i < 8; ++i)
            self->field_0x1d4[i] = 1.0f;
        for (u64 i = 0; i < 8; ++i)
            self->field_0x1f4[i] = 1.0f;

        // The four effects, each with a buffer from the engine heap.
        u8* effect = listeners + 0xb8;
        fn_7101233798(effect, 1);
        fn_7101233c4c(effect, 1);
        fn_7101233e14(effect, 3000000000u);
        fn_7101233ebc(effect, 0.6f);
        fn_7101233f2c(effect, 0);
        self->field_0x80 = Allocate(heap, fn_7101233880(effect), 0x40);
        effect = listeners + 0x140;
        fn_7101233798(effect, 1);
        u32 one = 1;
        fn_7101233cd4(effect, &one, 0);
        fn_7101233e14(effect, 3000000000u);
        fn_7101233e30(effect, 400000000);
        fn_7101233ebc(effect, 0.6f);
        fn_7101233f2c(effect, 0);
        self->field_0x88 = Allocate(heap, fn_7101233880(effect), 0x40);
        effect = listeners + 0x258;
        fn_7101233798(effect, 1);
        fn_7101234ad0(effect, 1);
        fn_7101234be0(effect, 3);
        fn_7101234c50(effect, 3);
        fn_7101234cc0(effect, 0.6f);
        fn_7101234d28(effect, 3000000000u);
        fn_7101234dcc(effect, 0);
        self->field_0x90 = Allocate(heap, fn_71012346b8(effect), 0x40);
        effect = listeners + 0x2f0;
        fn_7101233798(effect, 1);
        fn_7101234470(effect, 3);
        fn_7101234588(effect, 0);
        self->field_0x98 = Allocate(heap, fn_7101234068(effect), 0x40);

        self->field_0x348 = SoundZeroWordA().value;
        for (u64 i = 0; i < 8; ++i)
            self->field_0x34c[i] = 0;
        self->field_0xf0 = SoundZeroWordB().value;
        for (u64 i = 0; i < 8; ++i) {
            self->field_0xf4[i].current = 16000;
            self->field_0xf4[i].from = 16000;
            self->field_0xf4[i].to = 16000;
        }
        fn_71000f8b30(reinterpret_cast<UnkTunableSoundSystem_l0f8b30*>(self));
        fn_71000f9450(object);

        // The voice counts (the first eight handed to the player by sound kind), then zeroed tallies.
        static const s32 kCounts[0x13] = {0x20, 6,    8,    0x10, 0x10, 8,    0x10, 0x10, 0x20, 0x10,
                                          0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10};
        for (u64 i = 0; i < 0x13; ++i)
            self->field_0x278.field_0x30[i] = kCounts[i];
        for (u64 i = 0; i < 8; ++i)
            self->field_0x278.field_0x7c[i] = 0;
        for (u64 i = 0; i < 11; ++i)
            self->field_0x278.field_0x9c[i] = 0;
        u8* sound_player = g_unk_7108b6b1c8 + 0x438;
        for (u32 i = 0; i < 8; ++i)
            fn_710120a0ac(fn_710120806c(sound_player, 0x4000000 + i), self->field_0x278.field_0x30[i]);

        fn_71000668f8(&self->field_0x400528);
        fn_71000668f8(&self->field_0x400548);
        fn_71000668f8(&self->field_0x400568);
        self->field_0x500 = 0;
        self->field_0x504 = 1;
        self->field_0x508 = 0;
        self->field_0x50c = 0;
        self->field_0x510 = 0;
        self->field_0x514 = 1;
        self->field_0x518 = 0;
        self->field_0x51c = 0;
        self->field_0x400520 = 0;
        self->field_0x400524 = 0xffffffff;
        fn_7100066744(g_unk_7108b6b1c8, "Sound Async Thread", fn_71000f95b0, 1, 4, nullptr);
        fn_7100066828(g_unk_7108b6b1c8, 0);
        self->field_0x347 = true;
        g_unk_7101d685c8 = reinterpret_cast<UnkIdMap*>(self);

        nn::audio::AudioDeviceName tv, jack, speaker, usb;
        strcpy(tv.raw_name, "AudioTvOutput");
        strcpy(jack.raw_name, "AudioStereoJackOutput");
        strcpy(speaker.raw_name, "AudioBuiltInSpeakerOutput");
        strcpy(usb.raw_name, "AudioUsbDeviceOutput");
        nn::audio::SetAudioDeviceOutputVolume(&tv, 0.5f);
        nn::audio::SetAudioDeviceOutputVolume(&jack, 1.0f);
        nn::audio::SetAudioDeviceOutputVolume(&speaker, 1.0f);
        nn::audio::SetAudioDeviceOutputVolume(&usb, 1.0f);
        if (self->field_0xdc != 2) {
            self->field_0xdc = 2;
            fn_7101214bd0(fn_71001039f8(), 2, 0);
        }
        return true;
    }
fail:
    g_unk_7108b6ab60 = true;
    fn_7100081500(&g_unk_7108b69000);
    g_unk_7101d685c8 = nullptr;
    return false;
}

// ---- fn_71000f88b8: the listener's matrix ----

#include "base/math/UnkSimd.h"

// Hands the listener its view matrix (nn::atk's Sound3DListener, a 4x3 matrix as four rows of four
// floats).
void fn_7101205f54(void* listener, const f32 (*matrix)[4]);
// The listener (inside the listeners and effects at g_unk_7108b6acf8, at +0x1c8), addressed directly.
extern u8 g_unk_7108b6aec0[] __attribute__((visibility("hidden")));

// Two rows of a matrix from the interleaved halves of two vectors: {a.x, b.x, a.y, b.y}.
static inline base::math::simd::Vec4 Interleave(base::math::simd::Vec2 a,
                                                                                base::math::simd::Vec2 b) {
    return __builtin_shufflevector(a, b, 0, 2, 1, 3);
}

// When the listener moved (+0xd0), rebuilds its view matrix: a right-handed look-at from the
// position at +0xac to the target at +0xb8 (both in centimetres, so scaled by 0.01) with the up
// vector at +0xa0, and hands it to the engine's listener. The axes are the matrix's columns, each
// with its translation (the dot product with the negated position) in its w.
void fn_71000f88b8(UnkSoundSystemATK* object) {
    using namespace base::math::simd;
    UnkSoundSystemMembers* self = reinterpret_cast<UnkSoundSystemMembers*>(object);
    if (!self->field_0xd0)
        return;
    Vec4 position = Make3(self->field_0xac[0] * 0.01f, self->field_0xac[1] * 0.01f,
                          self->field_0xac[2] * 0.01f);
    Vec4 up = Make3(self->field_0xa0[0], self->field_0xa0[1], self->field_0xa0[2]);
    Vec4 target = Make3(self->field_0xb8[0] * 0.01f, self->field_0xb8[1] * 0.01f,
                        self->field_0xb8[2] * 0.01f);
    up = Normalize(up);
    Vec4 neg_position = -position;
    Vec4 z = Normalize(position - target);
    Vec4 x = Normalize(Cross(up, z));
    Vec4 y = Cross(z, x);
    y.w = Dot(y, neg_position).y;
    z.w = Dot(z, neg_position).y;
    x.w = Dot(x, neg_position).y;
    Vec4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
    Vec4 xz_lo = __builtin_shufflevector(x, z, 0, 4, 1, 5);
    Vec4 y0_lo = __builtin_shufflevector(y, zero, 0, 4, 1, 5);
    Vec4 m[4];
    Vec4 xz_hi = __builtin_shufflevector(x, z, 2, 6, 3, 7);
    Vec4 y0_hi = __builtin_shufflevector(y, zero, 2, 6, 3, 7);
    m[0] = Interleave(Low(xz_lo), Low(y0_lo));
    m[1] = Interleave(High(xz_lo), High(y0_lo));
    m[2] = Interleave(Low(xz_hi), Low(y0_hi));
    m[3] = Interleave(High(xz_hi), High(y0_hi));
    fn_7101205f54(g_unk_7108b6aec0, reinterpret_cast<const f32(*)[4]>(m));
    self->field_0xd0 = false;
}

// ---- fn_71000f4ebc: starting a voice ----

// The engine's start (the archive player, the handle, the sound id, and the start info) and the
// handle's sound's setters (nn::atk, stubbed on the port).
struct UnkAtkHandle;
s32 fn_710120a274(u8* player, UnkAtkHandle* handle, u32 sound, void* x3, const u8* info);
f32 fn_710120e5c8(void* sound);
void fn_710120e648(void* sound, u32 value);
void fn_710120e650(void* sound, f32 value);
bool fn_7100132d20();

// A sound the engine plays (nn::atk's handle at +0x28's target), as the start reads and sets it: a
// level copied over, the engine's player at +0x30 (its +0xb0 takes the level), the per-sound entries
// at +0x3c (32 bytes each, grown on demand) and the start's arguments at +0x15c.
struct UnkSoundEntry {
    u32 id;  // the sound archive's id
    u8 pad_0x4[0xc];
    s32 field_0x10;
    s32 field_0x14;  // halved for the start
    u32 field_0x18;
    u8 pad_0x1c[0x4];
};
static_assert(sizeof(UnkSoundEntry) == 0x20, "UnkSoundEntry placeholder layout");

// The entries, held in place.
struct UnkSoundEntries {
    u32 count;
    UnkSoundEntry data[8];

    void Clear(u64 from, u64 to) {
        for (u64 i = from; i < to; ++i)
            data[i] = UnkSoundEntry();
    }
    // Adds zeroed entries up to `n`.
    void Resize(u64 n) {
        Clear(count, n);
        count = n;
    }
};

// The engine's handle of a sound that plays.
struct UnkAtkHandle {
    void* sound;

    void SetFade(f32 value) {
        if (sound)
            fn_710120e650(sound, value);
    }
    void SetVolume(f32 value) {
        if (sound)
            fn_710120e5d0(sound, value, 0);
    }
};

// The engine's player, as far as the level the start gives it.
struct UnkAtkPlayer_lf4ebc {
    u8 pad_0x0[0xb0];
    f32 level;  // 0xb0
};

struct UnkSoundStart {
    f32 level;  // copied to +0x4 and the player
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    u32 field_0x10;
    u8 pad_0x14[0x14];
    UnkAtkHandle* handle;  // 0x28
    u8* player;     // 0x30
    UnkSoundEntries entries;  // 0x38
    s32 entry;                 // 0x13c, the one to start
    u32 field_0x140;
    u8 pad_0x144[0x4];
    u64 field_0x148;
    u64 field_0x150;
    bool field_0x158;
    u8 pad_0x159[0x3];
    u32 start_id;    // 0x15c
    f32 start_a;     // 0x160
    f32 start_b;     // 0x164
    u32 start_c;     // 0x168
    bool enabled;    // 0x16c
};
static_assert(__builtin_offsetof(UnkSoundStart, entry) == 0x13c, "UnkSoundStart placeholder layout");
static_assert(__builtin_offsetof(UnkSoundStart, enabled) == 0x16c, "UnkSoundStart placeholder layout");

// nn::atk's start info (0x168 bytes), as the start's inlined constructor sets it: only the fields
// below are written (the rest stay as the stack had them). The lib/nnsdk headers have no audio
// toolkit, so the layout is read off the original's stores; names are placeholders.

// One track of a streamed sound.
struct UnkAtkTrack {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
    u8 field_0x3;  // not set
    u8 main_send;
    u8 fx_send[3];
    u8 field_0x8;
    u8 field_0x9;
    u8 field_0xa;
    u8 channel_count;
    s8 channels[2];  // -1: none

    UnkAtkTrack()
        : field_0x0(0), field_0x1(0), field_0x2(0), main_send(0x7f), field_0x8(0x40), field_0x9(0), field_0xa(0),
          channel_count(0) {
        for (s8& channel : channels)
            channel = -1;
        for (u8& send : fx_send)
            send = 0;
    }
};
static_assert(sizeof(UnkAtkTrack) == 0xe, "UnkAtkTrack layout");

// A streamed sound's part of the start info.
struct UnkAtkStreamInfo {
    u64 field_0x0;
    u32 field_0x8;
    f32 field_0xc;
    u8 main_send;
    u8 fx_send[3];
    UnkAtkTrack tracks[8];  // 0x14
    u32 field_0x84;
    u32 field_0x88;
    s32 field_0x8c;
    u64 field_0x90;

    UnkAtkStreamInfo()
        : field_0x0(0), field_0x8(0), field_0xc(1.0f), main_send(0x7f), field_0x84(0), field_0x88(0), field_0x8c(-1),
          field_0x90(0) {
        for (u8& send : fx_send)
            send = 0;
    }
};
static_assert(sizeof(UnkAtkStreamInfo) == 0x98, "UnkAtkStreamInfo layout");

struct UnkAtkWaveInfo {
    u64 field_0x0;
    u8 field_0x8;
    u8 pad_0x9[0x3];
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[0x3];

    UnkAtkWaveInfo() : field_0x0(0), field_0x8(0), field_0xc(0), field_0x10(0x7f), field_0x14(0) {}
};

// Whether a sound loops.
struct UnkAtkLoopInfo {
    u32 flags;  // which of the fields below apply
    bool looped;
    u8 pad_0x5[0x3];

    UnkAtkLoopInfo() : flags(0) {}
    void SetLooped(bool on) {
        looped = on;
        flags |= 1;
    }
};

struct UnkAtkStartInfo {
    u32 flags;  // 0x0, which of the fields below apply
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x8];
    u64 field_0x18;
    u64 field_0x20;
    s64 field_0x28;
    s64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
    u64 field_0x48;
    u64 field_0x50;
    u64 field_0x58;
    u64 field_0x60;
    u8 field_0x68;
    u8 pad_0x69[0x7];
    UnkAtkStreamInfo stream;  // 0x70
    u8 field_0x108;
    u8 pad_0x109[0x3];
    s32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x4];
    UnkAtkWaveInfo wave;  // 0x118
    UnkAtkLoopInfo loop;  // 0x130
    u8 field_0x138;
    u8 pad_0x139[0x7];
    u64 field_0x140;
    u64 field_0x148;
    u64 field_0x150;
    u64 field_0x158;
    u8 field_0x160;
    u8 pad_0x161[0x7];

    UnkAtkStartInfo()
        : flags(0), field_0x18(0), field_0x20(0), field_0x28(-1), field_0x30(-1), field_0x38(0),
          field_0x40(0), field_0x48(0), field_0x50(0), field_0x58(0), field_0x60(0), field_0x68(0),
          field_0x138(0), field_0x140(0), field_0x148(0), field_0x150(0), field_0x158(0), field_0x160(1) {}
};
static_assert(sizeof(UnkAtkStartInfo) == 0x168, "UnkAtkStartInfo layout");
static_assert(__builtin_offsetof(UnkAtkStartInfo, stream) == 0x70, "UnkAtkStartInfo layout");
static_assert(__builtin_offsetof(UnkAtkStartInfo, loop) == 0x130, "UnkAtkStartInfo layout");

static inline f32 NotBelowZero(f32 value) { return !(value < 0.0f) ? value : 0.0f; }

// Starts the voice's current entry (when the voice is enabled and has one): records the arguments,
// grows the entries to it, fills the engine's start info, starts the sound and sets its volumes;
// then a fade of 0.2 for start id 1 off the sound thread, else of -2. Whether the start succeeded;
// false when there is no sound afterwards.
// NON_MATCHING(minor): the same instructions in another order: the original computes the entry's address
// before it fills the start info, ours halfway through, and the registers after it follow.
bool fn_71000f4ebc(UnkSoundStart* self, u32 id, u32 c, f32 a, f32 b) {
    if (!self->enabled)
        return false;
    s32 index = self->entry;
    if (index < 0)
        return false;
    self->start_id = id;
    self->start_a = a;
    self->start_b = b;
    self->start_c = c;
    u64 slot = (u32)index;
    if (slot >= self->entries.count)
        self->entries.Resize(slot + 1);
    self->field_0x140 = 0;
    self->field_0x148 = 0;
    self->field_0x158 = false;

    const UnkSoundEntry& entry = self->entries.data[slot];
    UnkAtkStartInfo info;
    info.flags |= 3;
    info.field_0x4 = 2;
    info.field_0x8 = c;
    info.field_0xc = id + 0x4000000;
    self->field_0x4 = self->level;
    self->field_0x8 = b;
    self->field_0xc = a;
    self->field_0x10 = 0;
    reinterpret_cast<UnkAtkPlayer_lf4ebc*>(self->player)->level = NotBelowZero(self->level);
    bool looped = entry.field_0x18 > 1;
    info.field_0x108 = 0;
    info.field_0x10c = entry.field_0x10 < 0 ? 0 : entry.field_0x10;
    info.field_0x110 = (u32)((f32)entry.field_0x14 * 0.5f);
    info.flags |= 0x20800;
    info.loop.SetLooped(looped);
    bool ok = fn_710120a274(self->player, self->handle, entry.id, nullptr, reinterpret_cast<const u8*>(&info)) == 0;
    void* sound = self->handle->sound;
    if (!sound)
        return false;
    fn_710120e5d0(sound, b, 0);
    if (fn_710120e5c8(sound) > 0.1f) {
        f32 volume = fn_710120e5c8(sound);
        if (self->enabled)
            self->handle->SetVolume(NotBelowZero(volume));
    }
    fn_710120e5d0(sound, 1.0f, 0);
    fn_710120e5b8(sound, 1.0f);
    if (self->handle->sound)
        fn_710120e648(self->handle->sound, 0);
    bool on_thread = fn_7100132d20();
    UnkAtkHandle handle = *self->handle;
    if (!on_thread && self->start_id == 1)
        handle.SetFade(0.2f);
    else
        handle.SetFade(-2.0f);
    return ok;
}

// ---- the voices of the groups in a mask ----

// The bit of the voice's group in a mask of groups.
static inline u32 GroupBit(const UnkSoundVoice* voice) { return 1u << voice->group; }

// The vector's element at `index` (its GrowAt, out of line).
UnkSoundVoice** fn_710010039c(void* vector, u32 index);

// Applies a value to the first list's voices.
void fn_71001002c0(UnkSoundSystemVoices* self, const u32* mask, f32 value) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (u32 i = 0; i < self->flagged.count; ++i) {
        UnkSoundVoice* voice = *fn_710010039c(&self->flagged, i);
        s32 group = voice->group;
        if (*mask & (1u << group))
            fn_7100105a80(reinterpret_cast<UnkSound*>(voice), value, 0.0f);
    }
}

// Applies a value to the second list's voices.
void fn_71000fea74(void* member, u32 mask, f32 fade) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->plain) {
        if (mask & GroupBit(voice))
            fn_7100105a80(reinterpret_cast<UnkSound*>(voice), fade, 0.0f);
    }
}

// Moves the first list's voices to 0 over `fade`.
void fn_71000fd1d4(void* member, f32 fade, const u32* mask) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->flagged) {
        s32 group = voice->group;
        if (*mask & (1u << group))
            fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(voice), 0.0f, false, fade);
    }
}

// Moves the second list's voices to `value` over `time`.
void fn_71000fe9a0(UnkSoundSystemVoices* self, u32 mask, f32 time, f32 value, bool flag) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->plain) {
        if (mask & GroupBit(voice))
            fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(voice), value, flag, time);
    }
}

// Fades the first list's voices out (`on`) or in.
void fn_71000fbce0(UnkSoundSystemATK* system, bool on, const s32* mask) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = reinterpret_cast<UnkSoundSystemVoices*>(system);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->flagged) {
        s32 group = voice->group;
        if (*mask & (1u << group)) {
            if (on)
                fn_7100105bac(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.2f);
            else
                fn_7100105c00(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.2f);
        }
    }
}

// The same with the voices' second fade.
void fn_71000fd0cc(void* member, bool on, const u32* mask) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->flagged) {
        s32 group = voice->group;
        if (*mask & (1u << group)) {
            if (on)
                fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.2f);
            else
                fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), 0.2f);
        }
    }
}

// Fades the second list's voices out (`on`) or in over `time`.
void fn_71000feb3c(UnkSoundSystemVoices* self, u32 mask, bool on, f32 time) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->plain) {
        if (mask & GroupBit(voice)) {
            if (on)
                fn_7100105bac(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            else
                fn_7100105c00(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
        }
    }
}

// The same with the voices' second fade; the groups become the muted ones, or none (new voices of a
// muted group are only flagged).
void fn_71000fe894(UnkSoundSystemVoices* self, u32 mask, bool on, f32 time) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    self->muted_groups = on ? mask : 0;
    for (UnkSoundVoice* voice : self->plain) {
        if (mask & GroupBit(voice)) {
            if (on)
                fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
            else
                fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(voice), time);
        }
    }
}

// How many voices of the second list are in the groups.
u32 fn_71000fef18(void* member, u32 mask) {
    if (g_unk_7108b6ab60)
        return 0;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    u32 count = 0;
    for (UnkSoundVoice* voice : self->plain) {
        if (mask & GroupBit(voice))
            ++count;
    }
    return count;
}

// How many voices the first list has.
u32 fn_71000fd2a4(UnkSoundSystemVoices* self) {
    if (g_unk_7108b6ab60)
        return 0;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    return self->flagged.count;
}

// The handles fn_71000fee1c collects: a count, then room for the handles right after it.
struct UnkSoundHandleList {
    u32 count;
    u8 storage[8 * sizeof(SoundHandle)];

    SoundHandle* Handles() { return reinterpret_cast<SoundHandle*>(storage); }
    void PushBack(const SoundHandle& handle) {
        Handles()[count] = handle;
        ++count;
    }
};

// Appends to `out` the handle of every requested voice of a group in the second list.
void fn_71000fee1c(UnkSoundSystemVoices* self, s32 group, UnkSoundHandleList* out) {
    if (g_unk_7108b6ab60)
        return;
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    for (UnkSoundVoice* voice : self->plain) {
        if (voice->group == group && voice->field_0x118)
            out->PushBack(self->HandleOf(voice));
    }
}

// ---- pausing and fading the channels in a mask ----

// The level values, by index.
extern const f32 g_unk_71016479f8[] __attribute__((visibility("hidden")));

// The payload of commands 0x1f (pause) and 0x20 (resume).
struct UnkGroupFadePayload {
    u32 kind;
    f32 time;
};

static inline void ResumeGroupsIn(const CRntVector<UnkSoundVoice*>& voices, const u32* mask, f32 time) {
    for (UnkSoundVoice* voice : voices) {
        s32 group = voice->group;
        if (*mask & (1u << group))
            fn_7100105ef4(voice, 0.0f, time, false);
    }
}

// The groups leave the paused mask, every voice of both lists in them is unpaused over `time` seconds,
// and once nothing is paused the global resume command 0x20 is queued.
void fn_71000f9d20(void* player, UnkSoundHandle_b46a1 mask, f32 time) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(player);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    self->paused_channels = self->paused_channels & ~mask.value;
    ResumeGroupsIn(self->plain, &mask.value, time);
    ResumeGroupsIn(self->flagged, &mask.value, time);
    if (self->paused_channels == 0) {
        UnkGroupFadePayload payload = {2, time};
        fn_71000faac4(reinterpret_cast<UnkSoundSystemATK*>(self), 0x20, &payload);
    }
}

// A channel's level, addressed from raw bytes (the original forms the address again each time).
static inline s32 LevelOf(UnkSoundSystemVoices* self, s32 channel) {
    return *reinterpret_cast<s32*>(reinterpret_cast<u8*>(self) + static_cast<s64>(channel) * 4 + 0x34c);
}

// The groups join the paused mask with the level `id`, every voice of both lists in them moves to that
// level's value, and the sound thread is told (command 0x1f) while any group is paused.
void SetSoundChannelLevelsByMask(void* player, u32 id, UnkSoundHandle_b46a1 handle, f32 value) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(player);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    // read through a plain pointer: the original reads the handle bits again after each level store
    const u32* bits = &handle.value;
    u32 mask = self->paused_channels;
    self->paused_channels = *bits | mask;
    if (*bits & 0x01)
        self->levels[0] = id;
    if (*bits & 0x02)
        self->levels[1] = id;
    if (*bits & 0x04)
        self->levels[2] = id;
    if (*bits & 0x08)
        self->levels[3] = id;
    if (*bits & 0x10)
        self->levels[4] = id;
    if (*bits & 0x20)
        self->levels[5] = id;
    if (*bits & 0x40)
        self->levels[6] = id;
    if (*bits & 0x80)
        self->levels[7] = id;
    for (UnkSoundVoice* voice : self->plain) {
        s32 channel = voice->group;
        if (*bits & (1u << channel))
            fn_7100105ef4(voice, g_unk_71016479f8[LevelOf(self, channel)], value, true);
    }
    for (UnkSoundVoice* voice : self->flagged) {
        s32 channel = voice->group;
        if (*bits & (1u << channel))
            fn_7100105ef4(voice, g_unk_71016479f8[LevelOf(self, channel)], value, true);
    }
    if (self->paused_channels) {
        alignas(8) u32 payload = 2;
        fn_71000faac4(reinterpret_cast<UnkSoundSystemATK*>(self), 0x1f, &payload);
    }
}

// Fades every voice on a channel of the mask to `level` over `time`.
static inline void FadeChannels(const CRntVector<UnkSoundVoice*>& voices, const u32* bits, s32 level, f32 time) {
    for (UnkSoundVoice* voice : voices) {
        s32 channel = fn_710010aae0(voice->group);
        if (*bits & (1u << channel))
            fn_7100105f94(reinterpret_cast<UnkInterp_7100105f94*>(voice), level, time);
    }
}

// The same for the channels' own fades: starts each named one towards `level` (they join the mask at
// +0xf0) and fades the voices of both lists on them.
void fn_71000ff25c(void* player, UnkSoundHandle_b46a1 handle, s32 level, f32 time) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(player);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    const u32* bits = &handle.value;
    u32 mask = self->fading_channels;
    self->fading_channels = *bits | mask;
    if (*bits & 0x01)
        self->fades[0].Start(level, time);
    if (*bits & 0x02)
        self->fades[1].Start(level, time);
    if (*bits & 0x04)
        self->fades[2].Start(level, time);
    if (*bits & 0x08)
        self->fades[3].Start(level, time);
    if (*bits & 0x10)
        self->fades[4].Start(level, time);
    if (*bits & 0x20)
        self->fades[5].Start(level, time);
    if (*bits & 0x40)
        self->fades[6].Start(level, time);
    if (*bits & 0x80)
        self->fades[7].Start(level, time);
    FadeChannels(self->flagged, bits, level, time);
    FadeChannels(self->plain, bits, level, time);
}

// Fades the channels back to level 0; they leave the mask.
void fn_71000ff4e4(void* player, UnkSoundHandle_b46a1 handle, f32 time) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(player);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    const u32* bits = &handle.value;
    u32 mask = self->fading_channels;
    self->fading_channels = mask & ~*bits;
    if (*bits & 0x01)
        self->fades[0].Start(0, time);
    if (*bits & 0x02)
        self->fades[1].Start(0, time);
    if (*bits & 0x04)
        self->fades[2].Start(0, time);
    if (*bits & 0x08)
        self->fades[3].Start(0, time);
    if (*bits & 0x10)
        self->fades[4].Start(0, time);
    if (*bits & 0x20)
        self->fades[5].Start(0, time);
    if (*bits & 0x40)
        self->fades[6].Start(0, time);
    if (*bits & 0x80)
        self->fades[7].Start(0, time);
    FadeChannels(self->flagged, bits, 0, time);
    FadeChannels(self->plain, bits, 0, time);
}

// ---- fn_71000f9e84: running the queued commands ----

// The members of the sound system the second queue uses.
struct UnkSoundQueue {
    u8 pad_0x0[0x510];
    s32 current;
    s32 other;
    s32 used;
    s32 pending;
    u8 field_0x520[2 * 0x100000];
    u8 field_0x200520[2 * 0x100000];  // this queue's two buffers
    u8 pad_0x400520[0x28];
    nn::os::MutexType mutex;
};
static_assert(__builtin_offsetof(UnkSoundQueue, mutex) == 0x400548, "UnkSoundQueue placeholder layout");

// Runs the queued voice commands of the finished buffer, then swaps the buffers under the mutex.
void fn_71000f9e84(UnkSoundSystemATK* self) {
    fn_7100132cd0();
    if (g_unk_7108b6ab60)
        return;
    UnkSoundQueue* queue = reinterpret_cast<UnkSoundQueue*>(self);
    if (queue->used > 0) {
        const u8* buffer = &queue->field_0x200520[queue->current * 0x100000];
        s32 offset = 0;
        do {
            s32 command = *reinterpret_cast<const s32*>(buffer + offset);
            offset += 4;
            const s32* payload = reinterpret_cast<const s32*>(buffer + offset);
            offset += g_unk_7101647aa8[command];
            fn_71000ffe2c(self, command, payload);
        } while (offset < queue->used);
    }
    UnkMutexLock lock(&queue->mutex);
    queue->current = queue->current == 0;
    queue->other = queue->other == 0;
    queue->used = queue->pending;
    queue->pending = 0;
}

// ---- fn_71000fce40: start a voice of the flagged list from its description ----

// A voice is taken from the pool at +0x398 (none when no slot is free), constructed with the next
// sequence number, announced to the sound thread (command 0 with its id), added to the flagged list
// at +0x3f0 and set up from the description; its group's and channel's counters go up. The
// declarations are those of src/base/snd/UnkSoundVoiceList_b56.cpp.
struct UnkSoundVoice2_b56;
struct UnkVoicePool_b56;

struct UnkSoundStartedVoice {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    u8 pad_0xc[0x30];
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    u8 pad_0x48[0x40];
    base::global::CStrId name;  // +0x88
    u8 pad_0x90[0x8];
    u32 field_0x98;
    u32 field_0x9c;
    u32 field_0xa0;
    u8 pad_0xa4[0xc];
    s32 voice_group;  // +0xb0
    u32 key;      // +0xb4
    s32 group;    // +0xb8
    s32 channel;  // +0xbc
    u8 pad_0xc0[0x4];
    u32 id;  // +0xc4
    u8 pad_0xc8[0x1c];
    f32 field_0xe4[7];  // +0xe4
    u8 pad_0x100[0x10];
    f32 countdown;  // +0x110
    u8 pad_0x114[0x8];
    u8 field_0x11c;
    u8 pad_0x11d[0x2];
    u8 field_0x11f;
    u8 field_0x120;
};
static_assert(__builtin_offsetof(UnkSoundStartedVoice, field_0x120) == 0x120, "");

struct UnkSoundSystemStarts {
    u8 pad_0x0[0x2f4];
    s32 groups[8];      // +0x2f4
    s32 channels[0x1b]; // +0x314
    u32 next_seq;  // +0x380
    u8 pad_0x384[0x14];
    u8 pool[0x28];       // +0x398
    u8 stats[0x28];      // +0x3c0
    u64 released;        // +0x3e8
    base::global::CRntVector<UnkSoundStartedVoice*> flagged;  // +0x3f0
};
static_assert(__builtin_offsetof(UnkSoundSystemStarts, flagged) == 0x3f0, "");

UnkSoundStartedVoice* fn_71000fce40(UnkSoundSystemStarts* self, const UnkSoundVoiceDesc* desc) {
    fn_7100132cd0();
    void* mem = nullptr;
    if (self->released != 0) {
        self->released--;
        mem = BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(self->pool));
    }
    fn_7100104f08(mem);
    UnkSoundStartedVoice* voice = static_cast<UnkSoundStartedVoice*>(mem);
    if (!voice)
        return nullptr;
    fn_710010519c(reinterpret_cast<UnkSoundVoice2_b56*>(voice), self, self->next_seq++, false);
    u32 id = voice->id;
    voice->field_0x120 = 0;
    u32 payload[2];
    payload[0] = id;
    fn_71000faac4(reinterpret_cast<UnkSoundSystemATK*>(self), 0, payload);
    self->flagged.PushBack(voice);
    voice->voice_group = desc->voice_group;
    voice->group = desc->group;
    voice->channel = desc->channel;
    voice->name = desc->name;
    voice->field_0x11f = desc->field_0x6d;
    voice->field_0x98 = desc->field_0x28;
    voice->field_0x9c = desc->field_0x2c;
    voice->field_0xa0 = desc->field_0x30;
    voice->field_0xe4[2] = desc->volume;
    voice->field_0xe4[3] = desc->volume;
    voice->field_0x0 = voice->field_0x4 = voice->field_0x8 = desc->volume;
    voice->field_0xe4[1] = desc->field_0x3c;
    voice->field_0xe4[0] = desc->field_0x40;
    voice->field_0xe4[5] = desc->field_0x48;
    voice->field_0xe4[4] = desc->field_0x44;
    voice->field_0x3c = voice->field_0x40 = voice->field_0x44 = desc->field_0x44;
    voice->field_0xe4[6] = desc->fade_time;
    voice->key = desc->key;
    voice->field_0x11c = desc->field_0x6c;
    voice->countdown = desc->countdown;
    self->groups[desc->group]++;
    self->channels[desc->channel]++;
    return voice;
}

// ---- starting a sound on a voice ----

struct UnkSoundSystemVoices_b56;
struct UnkVoiceStats_b56;
struct UnkVoiceStat_b56 {
    u64 field_0x0;
    u64 released;
};
UnkVoiceStat_b56& fn_7100103da0(UnkVoiceStats_b56* self, u32 index);
UnkSoundVoice2_b56* fn_71000fd89c(UnkSoundSystemVoices_b56* self);

// The handle on a voice, its slot found out of line (HandleOf does the same inline).
static inline SoundHandle SlotHandle(UnkSoundSystemVoices* self, UnkSoundVoice* voice) {
    u32 index = BlockFreeList_IndexOf(reinterpret_cast<UnkVoicePool_b56*>(self->pool),
                                      reinterpret_cast<UnkSoundVoice2_b56*>(voice));
    UnkVoiceStat_b56& stat = fn_7100103da0(reinterpret_cast<UnkVoiceStats_b56*>(&self->slots), index);
    return {reinterpret_cast<SoundSlot*>(&stat), static_cast<s64>(stat.released)};
}

// The voice a handle is on, null once it is gone.
static inline UnkSoundVoice* VoiceOf(const SoundHandle& handle) {
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial)
        return reinterpret_cast<UnkSoundVoice*>(handle.ref->object);
    return nullptr;
}

// The handle as base::snd::CSoundSystem's functions take it.
static inline UnkPlayingHandle_ovb0074 Playing(const SoundHandle& handle) {
    return {reinterpret_cast<UnkPlayingRef_ovb0074*>(handle.ref), static_cast<u64>(handle.serial)};
}

// The sanitised form of a sound's file path.
static inline CFilePathStrId SoundPath(const CFilePathStrId& path) {
    fn_7100132cd0();
    return fn_71000f63b0(path);
}

struct UnkSoundDesc_ovb0074;

// What a sound of the second list is started from (UnkSoundDesc_ovb0074 to its callers).
struct UnkSoundStartDesc {
    s32 group;
    u8 pad_0x4[4];
    CFilePathStrId path;  // 0x8
    CStrId name;          // 0x10
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;  // 0x24
    u32 field_0x28;
    f32 volume;  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 countdown;  // 0x38
};
static_assert(__builtin_offsetof(UnkSoundStartDesc, countdown) == 0x38, "UnkSoundStartDesc placeholder layout");

// Starts a sound: its file must be loaded, and the voice already on its path is used again unless it is
// going away (+0x121, +0x122), else a new one is taken. In a muted group the voice is only flagged.
// The voice's handle, or the empty one.
UnkPlayingHandle_ovb0074 fn_71000fd43c(void* member, UnkSoundDesc_ovb0074* description) {
    if (g_unk_7108b6ab60)
        return Playing(g_unk_7108b6c460);
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    const UnkSoundStartDesc* desc = reinterpret_cast<const UnkSoundStartDesc*>(description);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    CFilePathStrId path = fn_71000f63b0(desc->path);
    UnkSoundVoice* voice = nullptr;
    if (self->files.Find(path.data->Key())) {
        voice = VoiceOf(fn_71000fd778(static_cast<UnkSoundSystemATK*>(member), desc->path));
        if (!voice || voice->field_0x122 || voice->field_0x121)
            voice = reinterpret_cast<UnkSoundVoice*>(fn_71000fd89c(static_cast<UnkSoundSystemVoices_b56*>(member)));
    }
    if (!voice)
        return Playing(g_unk_7108b6c460);
    if (self->muted_groups & (1u << desc->group)) {
        voice->field_0x119 = true;
    } else {
        voice->path = path;
        voice->name = desc->name;
        voice->field_0x120 = true;
        voice->group = desc->group;
        voice->field_0x11c = desc->field_0x18 > 1;
        voice->field_0xd4 = desc->field_0x18;
        voice->field_0xcc = desc->field_0x1c;
        voice->field_0xd0 = desc->field_0x20;
        voice->variant = desc->variant;
        voice->field_0xdc = desc->field_0x28;
        voice->field_0xec = desc->volume;
        voice->volume[0] = voice->volume[1] = voice->volume[2] = desc->volume;
        voice->field_0xfc = desc->field_0x30;
        voice->field_0x100 = desc->field_0x34;
        voice->countdown = desc->countdown;
        fn_71001059f0(reinterpret_cast<UnkInterp_7100105d34*>(voice), desc->field_0x30);
        voice->field_0x119 = false;
        s32 group = desc->group;
        if (self->paused_channels & (1u << group))
            fn_7100105ef4(voice, g_unk_71016479f8[self->levels[group]], 0.0f, true);
    }
    return Playing(SlotHandle(self, voice));
}

// A track to start a sound with, and the list of them.
struct UnkTrackDesc {
    CFilePathStrId path;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
};
struct UnkTrackList {
    UnkTrackDesc* data;
    u32 count;
};

// Command 0x13's payload: the voice's settings and the tracks, each by its file's key.
struct UnkSoundTrack {
    u64 key;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
};
struct UnkTracksPayload {
    s32 id;
    s32 group;
    f32 field_0x8;
    f32 volume;
    u32 variant;
    u32 track_count;
    UnkSoundTrack tracks[8];
};

// Starts a sound made of up to eight tracks, on the path's voice or a new one as fn_71000fd43c does,
// and sends them to the sound thread. The voice's handle; the empty one when a file is not loaded.
UnkPlayingHandle_ovb0074 fn_71000fdb1c(void* member, UnkSoundDesc_ovb0074* description, void* tracks) {
    if (g_unk_7108b6ab60)
        return Playing(g_unk_7108b6c460);
    UnkSoundSystemATK* atk = static_cast<UnkSoundSystemATK*>(member);
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    const UnkSoundStartDesc* desc = reinterpret_cast<const UnkSoundStartDesc*>(description);
    const UnkTrackList* list = static_cast<const UnkTrackList*>(tracks);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    CFilePathStrId path = g_empty_file_path_id;
    u32 count = list->count;
    if (count == 0)
        return Playing(g_unk_7108b6c460);
    path = SoundPath(desc->path);
    if (!self->files.Find(path.data->Key()))
        return Playing(g_unk_7108b6c460);
    UnkSoundVoice* voice = VoiceOf(fn_71000fd778(atk, desc->path));
    if (!voice || voice->field_0x122)
        voice = reinterpret_cast<UnkSoundVoice*>(fn_71000fd89c(static_cast<UnkSoundSystemVoices_b56*>(member)));
    if (!voice)
        return Playing(g_unk_7108b6c460);
    if (self->muted_groups & (1 << desc->group)) {
        voice->field_0x119 = true;
        return Playing(SlotHandle(self, voice));
    }
    voice->path = path;
    voice->field_0x120 = true;
    voice->group = desc->group;
    voice->field_0xec = desc->volume;
    voice->volume[0] = voice->volume[1] = voice->volume[2] = desc->volume;
    voice->field_0xfc = desc->field_0x30;
    voice->field_0x100 = desc->field_0x34;
    voice->countdown = desc->countdown;
    voice->priority = 0.0f;
    voice->field_0x118 = true;
    UnkTracksPayload payload = {voice->id, desc->group, desc->field_0x30, desc->volume, desc->variant, count};
    for (u32 i = 0; i < count; ++i) {
        CFilePathStrId track_path = fn_71000f63b0(list->data[i].path);
        u64 key = track_path.data->Key();
        if (!self->files.Find(key))
            return Playing(g_unk_7108b6c460);
        payload.tracks[i].key = key;
        payload.tracks[i].field_0x8 = list->data[i].field_0x8;
        payload.tracks[i].field_0xc = list->data[i].field_0xc;
        payload.tracks[i].field_0x10 = list->data[i].field_0x10;
    }
    fn_71000faac4(atk, 0x13, &payload);
    voice->field_0x119 = false;
    s32 group = desc->group;
    if (self->paused_channels & (1 << group))
        fn_7100105ef4(voice, g_unk_71016479f8[self->levels[group]], 0.0f, true);
    return Playing(SlotHandle(self, voice));
}

struct UnkUnit100Table;
struct UnkCounters_ovb0259;
struct UnkInterp_7100105f1c;
bool fn_7100104a94(UnkUnit100Table* self, const u32* key);
bool fn_7100104940(UnkCounters_ovb0259* self, const u32* key);
void fn_7100105f1c(UnkInterp_7100105f1c* self, s32 value, f32 time);

// No group or channel.
static const s32 kNone = 0x7fffffff;

// The members of the sound system that limit how many voices play at once.
struct UnkSoundSystemLimits {
    u8 pad_0x0[0x278];
    u8 key_uses[0x30];       // 0x278
    s32 group_limits[8];     // 0x2a8
    s32 channel_limits[11];  // 0x2c8
    s32 groups[8];           // 0x2f4, the voices of each
    s32 channels[11];        // 0x314
};
static_assert(__builtin_offsetof(UnkSoundSystemLimits, channels) == 0x314, "UnkSoundSystemLimits placeholder layout");

// Starts a voice of the first list from its description (fn_71000fce40), when its group, channel and
// key have room, it is not silent, no voice of its name has a lower priority value and its file is
// loaded; then sets its path, its fade and the level of its group. The voice's handle, or the empty one.
SoundHandle fn_71000fc98c(void* member, const UnkSoundVoiceDesc* desc) {
    if (g_unk_7108b6ab60)
        return g_unk_7108b6c460;
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    UnkSoundSystemLimits* limits = static_cast<UnkSoundSystemLimits*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    if (desc->group == kNone || limits->groups[desc->group] >= limits->group_limits[desc->group])
        return g_unk_7108b6c460;
    if (desc->channel == kNone || limits->channels[desc->channel] >= limits->channel_limits[desc->channel])
        return g_unk_7108b6c460;
    if (desc->volume <= 0.0f)
        return g_unk_7108b6c460;
    const u32* key = &desc->key;
    if (!fn_7100104a94(reinterpret_cast<UnkUnit100Table*>(limits->key_uses), key))
        return g_unk_7108b6c460;
    if (desc->priority > 0.0f) {
        UnkSoundVoice* playing = VoiceOf(fn_71000fcd10(static_cast<UnkSoundSystemATK*>(member), desc->name, true));
        if (playing && playing->priority < desc->priority)
            return g_unk_7108b6c460;
    }
    CFilePathStrId path = fn_71000f63b0(desc->path);
    if (!self->files.Find(path.data->Key()))
        return g_unk_7108b6c460;
    s32 group = desc->voice_group;
    if (group == kNone)
        group = desc->group;
    UnkSoundVoice* voice =
        reinterpret_cast<UnkSoundVoice*>(fn_71000fce40(static_cast<UnkSoundSystemStarts*>(member), desc));
    voice->path = path;
    fn_7100104940(reinterpret_cast<UnkCounters_ovb0259*>(limits->key_uses), key);
    if (!voice)
        return g_unk_7108b6c460;
    if (desc->volume > 0.0f) {
        fn_71001059f0(reinterpret_cast<UnkInterp_7100105d34*>(voice), desc->fade_time);
        voice->field_0x119 = false;
    }
    bool paused = self->paused_channels & (1 << group);
    s64 index = group;
    if (paused)
        fn_7100105ef4(voice, g_unk_71016479f8[self->levels[index]], 0.0f, true);
    bool faded = false;
    if (self->fading_channels & (1 << group)) {
        s32 level = self->fades[index].to;
        if (level != fn_710010aaa0(0) && (desc->fade_level == 0 || level > fn_710010aaa0(desc->fade_level))) {
            fn_7100105f1c(reinterpret_cast<UnkInterp_7100105f1c*>(voice), level, 0.0f);
            faded = true;
        }
    }
    if (!faded && desc->fade_level != 0)
        fn_7100105f94(reinterpret_cast<UnkInterp_7100105f94*>(voice), desc->fade_level, 0.0f);
    return SlotHandle(self, voice);
}

// ---- stopping the idle voices ----

struct UnkSoundSystemVoices_b56;
bool fn_71000fbf2c(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice, bool flag);
bool fn_71000fc074(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice);
void fn_71000f76d4(char* p0);

// Whether the voice's flag at +0x119 is set and its countdown is over.
static inline bool IsIdle(const UnkSoundVoice* voice) { return voice->field_0x119 && voice->countdown <= 0.0f; }

using UnkVoiceList_l0f9700 = CRntVector<UnkSoundVoice*>;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the scratch list of voices to stop) and its guard.
struct UnkStoppedStatic_l0f9700 {
    u64 guard;
    u8 pad_0x8[0x40];
    UnkVoiceList_l0f9700 stopped;  // 0x48
};
extern UnkStoppedStatic_l0f9700 g_unk_7108b6ab98 __attribute__((visibility("hidden")));

// Stops the voices of the two lists that are idle, or all of a list, and with `release` queues command 5 for
// every file key and empties their list.
void fn_71000f9700(void* member, bool all_flagged, bool release, bool all_plain) {
    if (g_unk_7108b6ab60)
        return;
    UnkSoundSystemATK* atk = static_cast<UnkSoundSystemATK*>(member);
    UnkSoundSystemVoices* self = static_cast<UnkSoundSystemVoices*>(member);
    UnkSoundSystemVoices_b56* voices = static_cast<UnkSoundSystemVoices_b56*>(member);
    fn_7100132cd0();
    UnkMutexLock lock(&self->mutex);
    fn_71000f9e84(atk);

    UnkStoppedStatic_l0f9700* state = &g_unk_7108b6ab98;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->stopped) UnkVoiceList_l0f9700(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71000f76d4), &state->stopped, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    UnkVoiceList_l0f9700& stopped = state->stopped;

    stopped.Clear();
    for (UnkSoundVoice* const& voice : self->flagged) {
        if (all_flagged || IsIdle(voice))
            stopped.PushBack(voice);
    }
    for (UnkSoundVoice* voice : stopped)
        fn_71000fbf2c(voices, reinterpret_cast<UnkSoundVoice2_b56*>(voice), release);

    stopped.Clear();
    for (UnkSoundVoice* const& voice : self->plain) {
        if (all_plain || IsIdle(voice))
            stopped.PushBack(voice);
    }
    for (UnkSoundVoice* voice : stopped)
        fn_71000fc074(voices, reinterpret_cast<UnkSoundVoice2_b56*>(voice));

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
