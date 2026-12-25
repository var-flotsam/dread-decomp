// Unit 2525 (base::reflection): the environment manager's sound setter. A new sound replaces the
// current one (same stream: only the levels change) and its name is kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkMask.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

using UnkPathMember_ovb0138 = base::UnkStrIdMemberOf<g_file_path_pool>;

// The file path of a string id's text (its use count at +0x44 goes up first).
struct UnkStreamPath_ovb0138 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamPath_ovb0138(const CStrId& id) {
        StringPoolEntry* entry = id.data;
        ++entry->reads;
        fn_710001a270(reinterpret_cast<base::global::FilePathStrIdBase*>(this), entry->string, true);
    }
    ~UnkStreamPath_ovb0138() { reinterpret_cast<UnkPathMember_ovb0138*>(this)->~UnkPathMember_ovb0138(); }
    void operator=(const UnkPathMember_ovb0138& other) { *reinterpret_cast<UnkPathMember_ovb0138*>(this) = other; }
};

// A string id copied from another (retained) and released in two steps.
struct UnkStreamName_ovb0138 {
    base::global::StringPoolEntry* data;

    explicit UnkStreamName_ovb0138(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkStreamName_ovb0138() {
        using base::UnkStrIdMember;
        reinterpret_cast<UnkStrIdMember*>(this)->~UnkStrIdMember();
    }
};

// What the sound system plays, kept in a static here; its destructor is out of line.
struct UnkEnvStreamDesc_d8db30 {
    s32 group;
    UnkStreamPath_ovb0138 path;  // 0x8
    UnkStreamName_ovb0138 name;  // 0x10
    s32 direction;               // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 variant;                 // 0x24
    u32 field_0x28;
    f32 volume;                  // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkEnvStreamDesc_d8db30()
        : group(0), path(g_empty_str_id), name(g_empty_str_id),
          direction(1), field_0x1c(0), field_0x20(0xffffffff), variant(0), volume(1.0f), field_0x30(0.0f),
          field_0x34(0.0f), field_0x38(-1.0f) {}
    ~UnkEnvStreamDesc_d8db30();  // fn_7100d8ef0c
};

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkPlayingRef_ovb0074;
struct UnkPlayingHandle_ovb0074 {
    UnkPlayingRef_ovb0074* ref;
    u64 serial;
};

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);

// The environment sound: its name, stream path, levels and the sound kind it mutes.
struct UnkEnvSound_d8db30 {
    CStrId name;                 // 0x0
    UnkPathMember_ovb0138 path;  // 0x8
    u8 unk_0x10[0x8];
    f32 field_0x18;
    f32 fade_time;  // 0x1c
    f32 field_0x20;
    f32 field_0x24;
    u32 kind;  // 0x28
};
static_assert(__builtin_offsetof(UnkEnvSound_d8db30, kind) == 0x28, "layout");

// The environment manager as the setter sees it.
struct UnkEnvManager_d8db30 {
    u8 unk_0x0[0x478];
    CStrId sound_name;          // 0x478
    UnkEnvSound_d8db30* sound;  // 0x480
    u8 unk_0x488[0x4a2 - 0x488];
    bool sound_paused;  // 0x4a2
    bool muting;        // 0x4a3
    u8 unk_0x4a4[0x4c2 - 0x4a4];
    bool mute_blocked;  // 0x4c2
};
static_assert(__builtin_offsetof(UnkEnvManager_d8db30, mute_blocked) == 0x4c2, "layout");

// The sound channels: none, and all eight.
inline const UnkMask& UnkEnvChannelsNone_d8db30() {
    static UnkMask s_none asm("g_unk_7108b6ab30");
    return s_none;
}
inline const UnkMask& UnkEnvChannelsAll_d8db30() {
    static UnkMask s_all asm("g_unk_7108b6ab50")(~UnkEnvChannelsNone_d8db30().bits & 0xff);
    return s_all;
}

// Stops the current sound (fading it out); with none, the sound kind 5.
static inline void StopCurrent_ld8db30(UnkEnvSound_d8db30* current) {
    if (current) {
        if (current->path.data == g_empty_file_path_id.data)
            return;
        fn_7100108abc(reinterpret_cast<UnkMgr*>(g_unk_7101d4d820), reinterpret_cast<UnkHandle_7100fdd2b4*>(&current->path),
                      current->fade_time, 0.0f);
        return;
    }
    fn_7100108ae8(g_unk_7101d4d820, 5, 3.0f, 0.0f, false);
}

// Mutes one sound kind on the first channel.
inline void MuteKind_ld8db30(UnkSoundMgr* sounds, u32 kind) {
    alignas(8) u32 channel = 1;
    fn_7100108b90(reinterpret_cast<char*>(sounds), kind, *reinterpret_cast<const UnkSoundHandle_b46a1*>(&channel),
                  0.0f);
}

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x30];
alignas(8) char unk_statics_1[0x30];
alignas(8) char unk_statics_2[0x30];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100d8db30(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten statics between the guard and the descriptor
void fn_7100d8db30(UnkUnit2525_b51* manager, void* resource, bool force) {
    UnkEnvManager_d8db30* self = reinterpret_cast<UnkEnvManager_d8db30*>(manager);
    UnkEnvSound_d8db30* sound = static_cast<UnkEnvSound_d8db30*>(resource);
    UnkEnvSound_d8db30* current = self->sound;
    const CStrId* name;  // the name to keep: the new sound's, or none
    if (!sound) {
        StopCurrent_ld8db30(current);
        if (self->muting && !self->mute_blocked) {
            UnkSoundMgr* sounds = g_unk_7101d4d820;
            alignas(8) u32 channels = UnkEnvChannelsAll_d8db30().bits;
            fn_7100108be8(sounds, &channels, 0.0f);
        }
        self->sound = nullptr;
        name = &g_empty_str_id;
    } else {
        if (current && current->path == sound->path && !force) {
            fn_7100108abc(reinterpret_cast<UnkMgr*>(g_unk_7101d4d820),
                          reinterpret_cast<UnkHandle_7100fdd2b4*>(&sound->path), sound->field_0x18,
                          sound->field_0x24);
        } else {
            StopCurrent_ld8db30(current);
            if (self->sound_paused && sound->path.data != &g_file_path_pool->empty) {
                static UnkEnvStreamDesc_d8db30 s_desc asm("g_unk_71727b8d98");
                s_desc.volume = sound->field_0x24;
                s_desc.direction = -1;
                s_desc.field_0x30 = sound->field_0x18;
                s_desc.field_0x34 = sound->field_0x20;
                s_desc.group = 5;
                s_desc.path = sound->path;
                CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                                                reinterpret_cast<UnkSoundDesc_ovb0074*>(&s_desc));
            }
        }
        if (self->muting && !self->mute_blocked)
            MuteKind_ld8db30(g_unk_7101d4d820, sound->kind);
        self->sound = sound;
        name = &sound->name;
    }
    self->sound_name = *name;
}
