// Unit 99 (CTunableSoundSystemATK): updates every sound of the id map by the frame time, collects the
// ones that are done (each sound and id once), releases them and tells the sound thread their ids.
// Names and layouts are placeholders.
#include <new>

#include <nn/os.h>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "types.h"

struct UnkSoundUpdate98;
void fn_71000f38bc(UnkSoundUpdate98* self, f32 dt, bool rising);
void fn_71000f3768(char* p0);
bool fn_71000f3ba8(char* p0);
char* fn_71000f3eb4(char* p0);
void fn_7100100dfc(char* p0);
void fn_7100100e38(char* p0);

// A node of the system's map of ids to sounds.
struct UnkSoundNode_lfb040 {
    u32 id;
    char* sound;
    UnkSoundNode_lfb040* next;
};

// What the hash map of sounds keeps per key: a use count at +0x14.
struct UnkSoundUse_lfb040 {
    u8 pad_0x0[0x14];
    u32 uses;
};

struct UnkUseNode_lfb040 {
    u64 key;
    UnkSoundUse_lfb040* value;
    u8 pad_0x10[0x10];
    UnkUseNode_lfb040* next;  // 0x20
};

struct UnkUseMap_lfb040 {
    u8 pad_0x0[0x10];
    UnkUseNode_lfb040** buckets;  // 0x10
    u32 size;                     // 0x18
    u32 bucket_count;             // 0x1c
};

static inline UnkUseNode_lfb040** Bucket(UnkUseMap_lfb040* map, u64 key) {
    return &map->buckets[(u32)key % map->bucket_count];
}

static inline bool Contains(UnkUseMap_lfb040* map, u64 key) {
    if (map->size == 0)
        return false;
    UnkUseNode_lfb040** bucket = Bucket(map, key);
    if (!bucket)
        return false;
    for (UnkUseNode_lfb040* node = *bucket; node; node = node->next)
        if (node->key == key)
            return true;
    return false;
}

static inline UnkSoundUse_lfb040* At(UnkUseMap_lfb040* map, u64 key) {
    UnkUseNode_lfb040* node = *Bucket(map, key);
    while (node->key != key)
        node = node->next;
    return node->value;
}

struct UnkSoundList_lfb040 {
    UnkSoundNode_lfb040* nodes;  // 0x0
    u8 pad_0x8[0xa8];
    UnkUseMap_lfb040* uses;  // 0xb0
};

struct UnkSoundSys_lfb040 {
    u8 pad_0x0[0x4007c8];
    UnkSoundList_lfb040 list;  // 0x4007c8
};

// A sound as this reads it.
struct UnkSoundState_lfb040 {
    u8 pad_0x0[0x48];
    u64 key;  // 0x48
    u8 pad_0x50[0x29];
    bool done;  // 0x79
};

static inline UnkSoundState_lfb040* State(char* sound) {
    return reinterpret_cast<UnkSoundState_lfb040*>(sound);
}

struct UnkIdPayload_lfb040 {
    u32 id;
    u32 a;
    u32 b;
};

template <class T>
static inline void PushUnique(base::global::CRntVector<T>& v, T value) {
    for (u32 i = 0; i < v.count; ++i)
        if (v.data[i] == value)
            return;
    v.PushBack(value);
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local statics (the finished sounds and their ids) and their guards.
struct UnkFinishedStatics_lfb040 {
    u64 sounds_guard;
    u64 ids_guard;
    u8 pad_0x10[0xb8];
    base::global::CRntVector<char*> sounds;  // 0xc8
    base::global::CRntVector<u32> ids;       // 0xf0
};
static_assert(__builtin_offsetof(UnkFinishedStatics_lfb040, sounds) == 0xc8, "sounds");
static_assert(__builtin_offsetof(UnkFinishedStatics_lfb040, ids) == 0xf0, "ids");
extern UnkFinishedStatics_lfb040 g_unk_7108b6abb8 __attribute__((visibility("hidden")));

void fn_71000fb040(UnkSoundSys_lfb040* self, f32 dt, bool flag) {
    base::snd::UnkSoundSystemATK* atk = reinterpret_cast<base::snd::UnkSoundSystemATK*>(self);
    nn::os::GetCurrentThread();
    UnkFinishedStatics_lfb040* state = &g_unk_7108b6abb8;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->sounds_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->sounds_guard)) {
            new (&state->sounds) base::global::CRntVector<char*>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100100e38), &state->sounds, g_unk_7101a19000);
            __cxa_guard_release(&state->sounds_guard);
        }
    }
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->ids_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->ids_guard)) {
            new (&state->ids) base::global::CRntVector<u32>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100100dfc), &state->ids, g_unk_7101a19000);
            __cxa_guard_release(&state->ids_guard);
        }
    }
    base::global::CRntVector<char*>& sounds = state->sounds;
    base::global::CRntVector<u32>& ids = state->ids;
    sounds.Clear();
    ids.Clear();

    UnkSoundNode_lfb040* node = self->list.nodes;
    if (!node)
        return;
    while (node) {
        u32 id = node->id;
        if (!node->sound) {
            nn::os::GetCurrentThread();
            UnkIdPayload_lfb040 payload = {id, 0, 1};
            CSoundSystemATK_PushCommandToSecondQueue(atk, 0, &payload);
            node = node->next;
            continue;
        }
        fn_71000f38bc(reinterpret_cast<UnkSoundUpdate98*>(node->sound), dt, flag);
        bool finished = State(node->sound)->done || !fn_71000f3ba8(node->sound);
        UnkSoundNode_lfb040* next = node->next;
        if (finished) {
            fn_71000f3eb4(node->sound);
            PushUnique(sounds, node->sound);
            PushUnique(ids, id);
            node->sound = nullptr;
        }
        node = next;
    }

    for (char* sound : sounds) {
        nn::os::GetCurrentThread();
        if (!sound)
            continue;
        UnkUseMap_lfb040* uses = self->list.uses;
        u64 key = State(sound)->key;
        UnkSoundUse_lfb040* use = nullptr;
        if (Contains(uses, key))
            use = At(uses, key);
        fn_71000f3768(sound);
        nn::os::GetCurrentThread();
        if (use && use->uses >= 2)
            use->uses--;
    }
    for (u32 id : ids) {
        UnkIdPayload_lfb040 payload = {id, 0, 1};
        CSoundSystemATK_PushCommandToSecondQueue(atk, 1, &payload);
    }
}
