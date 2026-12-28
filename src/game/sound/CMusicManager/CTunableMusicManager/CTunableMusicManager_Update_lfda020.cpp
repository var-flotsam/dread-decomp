// sound::CMusicManager::CTunableMusicManager's unit: the manager's update. It runs the state machine (up to ten
// state changes a frame), restarts the requests whose sound stopped and brings back the sounds that no request
// owns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSound.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkSoundRef_A5_b76.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::snd::SoundHandle;

struct UnkEmitterList_b0188;

struct UnkMusicSlots_b0019;
void fn_7100fd613c(UnkMusicSlots_b0019* self, u32 index, bool immediate);
void fn_7100108a7c(UnkSoundMgr* self, u32 kind, UnkEmitterList_b0188* out);

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 7, 0x7fffffff> UnkMusicStates_lfda020;

// A request (0x60 bytes): its file path, and a callback told when the request starts again.
struct UnkMusicEntry_lfda020 {
    u32 state;
    u8 pad_0x4[0x21];
    bool keep;  // 0x25
    u8 pad_0x26[0x2];
    UnkPathVec_b0019 paths;           // 0x28
    void (*on_restart)(const char*);  // 0x50
    u64 owner;                        // 0x58
};
static_assert(sizeof(UnkMusicEntry_lfda020) == 0x60, "UnkMusicEntry_lfda020 layout");

// A playing sound, as far as the update reads it.
struct UnkMusicSound_lfda020 {
    u8 pad_0x0[0x88];
    u64 owner;  // 0x88
    u8 pad_0x90[0x100 - 0x90];
    f32 level;  // 0x100
    u8 pad_0x104[0x118 - 0x104];
    bool queued;  // 0x118
    u8 pad_0x119[0x2];
    bool paused;  // 0x11b
};
static_assert(__builtin_offsetof(UnkMusicSound_lfda020, paused) == 0x11b, "UnkMusicSound_lfda020 layout");

typedef base::UnkCountedArray<SoundHandle, 16> UnkSoundList_lfda020;

struct UnkTunableMusicManager_lfda020 : UnkMusicStates_lfda020 {
    bool field_0xa9;
    bool enabled;  // 0xaa
    u8 pad_0xab[0xb8 - 0xab];
    UnkMusicEntry_lfda020* entries;  // 0xb8
    u32 entry_count;                 // 0xc0
};
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfda020, enabled) == 0xaa, "layout");
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfda020, entries) == 0xb8, "layout");

void fn_7100fda750(UnkTunableMusicManager_lfda020* self);

static inline bool IsPlaying(const UnkSoundRef_A5_b76& ref) {
    if (!ref.entry)
        return false;
    const bool valid = (ref.id != (u64)-1) & (ref.entry->id == ref.id);
    return valid && ref.entry->playing != nullptr;
}

static inline const char* Text(const UnkPathRecord_b0019& record) {
    ++record.id.data->reads;
    return record.id.data->string.data ? record.id.data->string.data : g_empty_text;
}

// CLEANUP(steering): empty barrier: the growable flag's address computed apart from its load
// Record `i`, growing a growable list to cover it first (PathAt of game/sound/UnkMusicPathVec.h).
static inline UnkPathRecord_b0019& GrownPathAt(UnkPathVec_b0019* v, u32 i) {
    const bool* growable = &v->field_0x14;
    // Keeps the address an instruction of its own; a build with debug information does it without this.
    asm("" : "+r"(growable));
    if (*growable && v->count <= i) {
        u32 n = v->capacity;
        if (v->capacity <= i && v->step != 0)
            n = (i / v->step + 1) * v->step;
        fn_7100456980(v, n);
        fn_7100456980(v, i + 1);
        for (u32 j = v->count; j < i + 1; ++j)
            fn_7100456ac0(reinterpret_cast<UnkPathRecord*>(&v->data[j]));
        v->count = i + 1;
    }
    return v->data[i];
}

// Drops the request's paths, keeping their storage.
static inline void ClearPaths(UnkPathVec_b0019& paths) {
    for (u64 i = 0; i < paths.count; ++i)
        paths.data[i].~UnkPathRecord_b0019();
    paths.count = 0;
}

// CLEANUP(steering): empty barrier: the growable flag's address computed apart from its load (GrownPathAt)
void fn_7100fda020(UnkTunableMusicManager_lfda020* self, f32 dt) {
    if (!self->enabled)
        return;

    self->busy = true;
    self->ApplyPending();
    for (u32 i = 0; i < 10 && self->current; ++i) {
        if (!self->UpdateCurrent(dt))
            break;
    }
    self->busy = false;

    for (u64 i = 0; i < self->entry_count; ++i) {
        UnkMusicEntry_lfda020& entry = self->entries[i];
        if (entry.paths.count == 0)
            continue;
        UnkSoundRef_A5_b76 ref = fn_7100108aa4(
            g_unk_7101d4d820, reinterpret_cast<const base::global::CFilePathStrId*>(entry.paths.data), true);
        if (IsPlaying(ref))
            continue;
        if (void (*on_restart)(const char*) = entry.on_restart)
            on_restart(Text(GrownPathAt(&entry.paths, 0)));
        ClearPaths(entry.paths);
        entry.state = 0;
        fn_7100fd613c(reinterpret_cast<UnkMusicSlots_b0019*>(self), i, !entry.keep);
    }

    UnkSoundList_lfda020 sounds;
    sounds.count = 0;
    fn_7100108a7c(g_unk_7101d4d820, 1, reinterpret_cast<UnkEmitterList_b0188*>(&sounds));
    if (sounds.count != 0) {
        for (SoundHandle *handle = sounds.begin(), *end = sounds.end(); handle != end; ++handle) {
            UnkMusicSound_lfda020* sound = reinterpret_cast<UnkMusicSound_lfda020*>(Resolve(*handle));
            if (!sound->queued || sound->paused)
                continue;
            bool owned = false;
            for (u64 i = 0; i < self->entry_count; ++i) {
                if (sound->owner == self->entries[i].owner) {
                    owned = true;
                    break;
                }
            }
            if (!owned)
                fn_7100105a80(reinterpret_cast<UnkSound*>(sound), sound->level, 0.0f);
        }
    }

    fn_7100fda750(self);
}
