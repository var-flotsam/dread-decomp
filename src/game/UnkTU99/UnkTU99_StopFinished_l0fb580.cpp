// Unit 99 (CTunableSoundSystemATK): updates every sound of the id map by the frame time, reports each
// one's value to the sound thread, and frees the sounds that have stopped, telling the thread their ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include <nn/os.h>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU58.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkTunable_f4e5c;
f32 fn_71000f4e5c(UnkTunable_f4e5c* self);

void fn_71000f46b4(char* sound, f32 dt, bool flag);
void fn_71000f4dc0(char* p0, f32 f0);
bool fn_71000f4b8c(char* p0);
bool fn_71000f5378(char* p0);
char* fn_71000f53a0(char* p0);
void fn_7100100dc0(char* p0);
void fn_7100100dfc(char* p0);

// A node of the system's map of ids to sounds.
struct UnkSoundNode_lfb580 {
    u32 id;
    char* sound;
    UnkSoundNode_lfb580* next;
};

struct UnkSoundSys_lfb580 {
    u8 pad_0x0[0x400810];
    UnkSoundNode_lfb580* nodes;  // 0x400810
};

// A sound as this reads it: whether it is told to stop, at +0x16f.
struct UnkSoundState_lfb580 {
    u8 pad_0x0[0x16f];
    bool stop;
};

static inline bool IsToldToStop(char* sound) {
    return reinterpret_cast<UnkSoundState_lfb580*>(sound)->stop;
}

// The engine heap with the hook it calls before a free.
struct UnkHeapHook_lfb580 {
    u64 field_0x0;
    u8 sub[0x58];  // a base::UnkSubAllocator
    void (*on_free)(void* user, UnkHeapHook_lfb580* self);
    void* user;
};

struct UnkValuePayload_lfb580 {
    u32 id;
    f32 value;
};

struct UnkIdPayload_lfb580 {
    u32 id;
    u32 a;
    u32 b;
};

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local statics (the stopped sounds and their ids) and their guards.
struct UnkStopStatics_lfb580 {
    u64 sounds_guard;
    u64 ids_guard;
    u8 pad_0x10[0x78];
    base::global::CRntVector<char*> sounds;  // 0x88
    base::global::CRntVector<u32> ids;       // 0xb0
};
static_assert(__builtin_offsetof(UnkStopStatics_lfb580, sounds) == 0x88, "sounds");
static_assert(__builtin_offsetof(UnkStopStatics_lfb580, ids) == 0xb0, "ids");
extern UnkStopStatics_lfb580 g_unk_7108b6aba8 __attribute__((visibility("hidden")));

void fn_71000fb580(UnkSoundSys_lfb580* self, f32 dt, bool flag) {
    base::snd::UnkSoundSystemATK* atk = reinterpret_cast<base::snd::UnkSoundSystemATK*>(self);
    nn::os::GetCurrentThread();
    UnkStopStatics_lfb580* state = &g_unk_7108b6aba8;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->sounds_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->sounds_guard)) {
            new (&state->sounds) base::global::CRntVector<char*>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100100dc0), &state->sounds, g_unk_7101a19000);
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

    UnkSoundNode_lfb580* node = self->nodes;
    if (!node)
        return;
    for (; node; node = node->next) {
        if (!node->sound)
            continue;
        u32 id = node->id;
        fn_71000f46b4(node->sound, dt, flag);
        f32 value = fn_71000f4e5c(reinterpret_cast<UnkTunable_f4e5c*>(node->sound));
        nn::os::GetCurrentThread();
        UnkValuePayload_lfb580 payload = {id, value};
        CSoundSystemATK_PushCommandToSecondQueue(atk, 4, &payload);

        if (!IsToldToStop(node->sound) &&
            (fn_71000f5378(node->sound) || fn_71000f4b8c(node->sound))) {
            if (fn_71000f5378(node->sound) && !fn_71000f4b8c(node->sound))
                fn_71000f53a0(node->sound);
            continue;
        }
        fn_71000f4dc0(node->sound, 0.0f);
        sounds.PushBack(node->sound);
        ids.PushBack(id);
        node->sound = nullptr;
    }

    UnkHeapHook_lfb580* heap = reinterpret_cast<UnkHeapHook_lfb580*>(&g_unk_7108b69038);
    for (char* sound : sounds) {
        nn::os::GetCurrentThread();
        if (sound) {
            fn_71000f4414(sound);
            if (heap->on_free)
                heap->on_free(heap->user, heap);
            fn_7100081420(reinterpret_cast<base::UnkSubAllocator*>(heap->sub), sound);
        }
    }
    for (u32 id : ids) {
        UnkIdPayload_lfb580 payload = {id, 1, 1};
        CSoundSystemATK_PushCommandToSecondQueue(atk, 1, &payload);
    }
}
