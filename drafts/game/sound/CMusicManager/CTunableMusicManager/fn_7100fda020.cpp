// sound::CMusicManager::CTunableMusicManager's unit: the manager's update. It runs the state machine
// (up to ten state changes a frame), restarts the requests whose sound stopped and resumes the sounds
// no request owns. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/UnkSound.h"
#include "game/UnkSoundRef_A5_b76.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

struct UnkMusicSlots_b0019;
struct UnkEmitterList_b0188;

void fn_7100fd613c(UnkMusicSlots_b0019* self, u32 index, bool immediate);
void fn_7100108a7c(UnkSoundMgr* self, u32 kind, UnkEmitterList_b0188* out);

static const u32 kNoState = 0x7fffffff;

struct UnkMusicState_fda020 {
    virtual ~UnkMusicState_fda020();
    virtual void Enter(u32 previous_id);  // 0x10
    virtual void Exit();                  // 0x18
    virtual void Update(f32 dt);          // 0x20
    u8 pad_0x8[0x8];
    u32 id;  // 0x10
};

struct __attribute__((packed, aligned(4))) UnkMusicStateList_fda020 {
    u32 count;
    UnkMusicState_fda020* items[8];

    UnkMusicState_fda020* Find(u32 id) {
        for (UnkMusicState_fda020 **p = items, **end = items + count; p != end; ++p)
            if ((*p)->id == id)
                return *p;
        return nullptr;
    }
};

// A request (0x60 bytes): its file path, and a callback told when the request starts again.
struct UnkMusicEntry_fda020 {
    u32 state;
    u8 pad_0x4[0x21];
    bool keep;  // 0x25
    u8 pad_0x26[0x2];
    UnkPathVec_b0019 paths;            // 0x28
    void (*on_restart)(const char*);   // 0x50
    u64 owner;                         // 0x58
};
static_assert(sizeof(UnkMusicEntry_fda020) == 0x60, "UnkMusicEntry_fda020 layout");

struct UnkMusicSound_fda020 {
    u8 pad_0x0[0x88];
    u64 owner;  // 0x88
    u8 pad_0x90[0x70];
    f32 level;  // 0x100
    u8 pad_0x104[0x14];
    bool queued;  // 0x118
    u8 pad_0x119[0x2];
    bool paused;  // 0x11b
};

struct UnkSoundHandle_fda020 {
    UnkSoundEntry_A5_b76* entry;
    u64 id;

    UnkMusicSound_fda020* Get() const {
        if (entry && entry->id == id && id != (u64)-1)
            return static_cast<UnkMusicSound_fda020*>(entry->playing);
        return nullptr;
    }
};

struct __attribute__((packed, aligned(4))) UnkSoundList_fda020 {
    u32 count;
    UnkSoundHandle_fda020 items[16];
};

static inline bool IsPlaying(const UnkSoundRef_A5_b76& ref) {
    UnkSoundEntry_A5_b76* entry = ref.entry;
    if (!entry)
        return false;
    if (ref.id == (u64)-1 || entry->id != ref.id)
        return false;
    return entry->playing != nullptr;
}

static inline const char* Text(const UnkPathRecord_b0019& record) {
    ++record.id.data->reads;
    return record.id.data->string.data ? record.id.data->string.data : g_empty_text;
}

struct UnkTunableMusicManager_fda020 {
    virtual ~UnkTunableMusicManager_fda020();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkMusicState_fda020* previous, UnkMusicState_fda020* next);  // 0x20
    virtual void OnExit(UnkMusicState_fda020* current, UnkMusicState_fda020* next);    // 0x28
    u8 pad_0x8[0x8];
    UnkMusicState_fda020* current;   // 0x10
    UnkMusicState_fda020* previous;  // 0x18
    UnkMusicStateList_fda020 states;  // 0x20
    u8 pad_0x64[0x40];
    u32 pending;    // 0xa4
    bool updating;  // 0xa8
    u8 pad_0xa9;
    bool enabled;  // 0xaa
    u8 pad_0xab[0xd];
    UnkMusicEntry_fda020* entries;  // 0xb8
    u32 entry_count;                // 0xc0

    void SwitchTo(UnkMusicState_fda020* next) {
        if (current) {
            current->Exit();
            OnExit(current, next);
        }
        previous = current;
        current = next;
        if (next) {
            next->Enter(previous ? previous->id : kNoState);
            OnEnter(previous, next);
        }
    }

    void ChangeState(u32 id) {
        if (current && current->id == id)
            return;
        UnkMusicState_fda020* next = states.Find(id);
        if (!next && id != 0)
            return;
        SwitchTo(next);
    }

    void ApplyPending(u32 id) {
        if (id > 7)
            return;
        ChangeState(id);
        pending = kNoState;
    }
    void ApplyPending() { ApplyPending(pending); }

    bool IsOwned(const UnkMusicSound_fda020* sound) {
        bool owned = false;
        for (u64 i = 0; i < entry_count && !owned; ++i)
            owned = entries[i].owner == sound->owner;
        return owned;
    }
};
static_assert(__builtin_offsetof(UnkTunableMusicManager_fda020, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkTunableMusicManager_fda020, entries) == 0xb8, "layout");

void fn_7100fda750(UnkTunableMusicManager_fda020* self);

void fn_7100fda020(UnkTunableMusicManager_fda020* self, f32 dt) {
    if (!self->enabled)
        return;

    // The first pending id is read before the update flag is raised.
    u32 id = self->pending;
    self->updating = true;
    self->ApplyPending(id);
    for (s32 i = 0; i < 10; ++i) {
        if (!self->current)
            break;
        self->current->Update(dt);
        if (self->pending == kNoState)
            break;
        self->ApplyPending();
    }
    self->updating = false;

    for (u64 i = 0; i < self->entry_count; ++i) {
        UnkMusicEntry_fda020& e = self->entries[i];
        if (e.paths.count == 0)
            continue;
        UnkSoundRef_A5_b76 ref = fn_7100108aa4(
            g_unk_7101d4d820, reinterpret_cast<const base::global::CFilePathStrId*>(e.paths.data), true);
        if (IsPlaying(ref))
            continue;
        if (void (*on_restart)(const char*) = e.on_restart)
            on_restart(Text(PathAt(e.paths, 0)));
        for (u64 k = 0; k < e.paths.count; ++k)
            e.paths.data[k].~UnkPathRecord_b0019();
        e.paths.count = 0;
        e.state = 0;
        fn_7100fd613c(reinterpret_cast<UnkMusicSlots_b0019*>(self), i, !e.keep);
    }

    UnkSoundList_fda020 list;
    list.count = 0;
    fn_7100108a7c(g_unk_7101d4d820, 1, reinterpret_cast<UnkEmitterList_b0188*>(&list));
    for (UnkSoundHandle_fda020 *h = list.items, *end = list.items + list.count; h != end; ++h) {
        UnkMusicSound_fda020* sound = h->Get();
        if (!sound->queued || sound->paused)
            continue;
        if (!self->IsOwned(sound))
            fn_7100105a80(reinterpret_cast<UnkSound*>(sound), sound->level, 0.0f);
    }

    fn_7100fda750(self);
}
