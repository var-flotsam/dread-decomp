// sound::CMusicManager::CTunableMusicManager's unit: plays a slot's music request when it has one track (more go
// to fn_7100fd6438), sets the new sound's fade and mute, and keeps the request as the slot's entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkMask.h"
#include "game/UnkMusicMgr_b0019.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU57.h"
#include "game/UnkTU99.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "../../../../game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkId_71010182fc;
struct UnkRequest_7100fd16ec;

// The volume override of a music stream, or a negative number when it has none.
f32 fn_71010182fc(const UnkId_71010182fc& id);
void SetMusicStreamVolumeOverrideIfUnset(const UnkId_71010182fc& id, f32 volume);
void fn_7100fd6438(UnkMgr_0xf18* manager, u32 slot, const UnkRequest_7100fd16ec& request, const UnkMask& kind);
UnkPathVec_b0019* fn_7100fdd4fc(UnkPathVec_b0019* self, const UnkPathVec_b0019* other);

// A track of a request: its file and how it loops.
struct UnkMusicTrack_lfd4544 {
    CFilePathStrId path;
    s32 field_0x8;
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicTrack_lfd4544) == 0x18, "UnkMusicTrack_lfd4544 layout");

// A list of tracks, as the code that plays them reads it.
struct UnkMusicTracks_lfd4544 {
    UnkMusicTrack_lfd4544* data;
    u32 count;
};

// The request's list of tracks as the music entries keep it, assigned out of line.
struct UnkMusicPaths_lfd4544 {
    UnkPathRecord_b0019* data;
    u32 count;
    u8 pad_0xc[0x1c];

    UnkMusicPaths_lfd4544& operator=(const UnkMusicPaths_lfd4544& other) {
        fn_7100fdd4fc(reinterpret_cast<UnkPathVec_b0019*>(this), reinterpret_cast<const UnkPathVec_b0019*>(&other));
        return *this;
    }
};

// A music request (0x60 bytes).
struct UnkMusicRequest_lfd4544 {
    u32 channel;
    u32 field_0x4;
    f32 volume;        // 0x8
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    s32 field_0x1c;
    s32 field_0x20;
    u8 field_0x24;
    bool field_0x25;
    bool field_0x26;
    UnkMusicPaths_lfd4544 paths;          // 0x28
    void (*on_silent)(const char* path);  // 0x50: called in place of playing while the music is off
    CStrId name;                          // 0x58
};
static_assert(sizeof(UnkMusicRequest_lfd4544) == 0x60, "UnkMusicRequest_lfd4544 layout");

// The slots' requests, grown to hold an index past the end.
struct UnkMusicRequests_lfd4544 {
    UnkMusicRequest_lfd4544* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    UnkMusicRequest_lfd4544& operator[](u32 i) {
        if (autoGrow && count <= i) {
            u32 n = capacity;
            if (capacity <= i && step != 0)
                n = (i / step + 1) * step;
            fn_7100fddcb4(reinterpret_cast<base::global::CRntVector<UnkMusicEntry_0x60>*>(this), n);
            fn_7100fde4d8(reinterpret_cast<UnkArray_fdd2b4*>(this), i + 1);
        }
        return data[i];
    }
};

// The string of an id, counting the read.
template <class Id>
static inline const CRntString& StringOf(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}

// A file path built from a string's text.
struct UnkTextPath_lfd4544 : base::global::FilePathStrIdBase {
    explicit UnkTextPath_lfd4544(const CRntString& text) { fn_710001a270(this, text, true); }
    explicit UnkTextPath_lfd4544(const CStrId& id) { fn_710001a270(this, StringOf(id), true); }
    ~UnkTextPath_lfd4544() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return *reinterpret_cast<CFilePathStrId*>(this); }
};

// CSoundSystemATK's tunable.
struct UnkSoundTunable_lfd4544 {
    u8 pad_0x0[0x3c];
    f32 music_volume;  // 0x3c
};

// The sound manager and, behind its virtual table, its volume ramps.
struct UnkSoundManager_lfd4544 {
    void** vtable;
    u64 ramps[1];
};

// What the sound system plays (the shape of UnkSoundDesc_ovb0074).
struct UnkMusicDesc_lfd4544 {
    s32 group;
    UnkTextPath_lfd4544 path;  // 0x8
    CStrId name;               // 0x10
    s32 direction;             // 0x18
    s32 field_0x1c;
    s32 field_0x20;
    s32 field_0x24;
    s32 field_0x28;            // unset in the original
    f32 volume;                // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkMusicDesc_lfd4544()
        : group(0), path(CStrId::Empty()), name(CStrId::Empty()), direction(1), field_0x1c(0),
          field_0x20(-1), field_0x24(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f), field_0x38(-1.0f) {}
};

using UnkMusicText_lfd4544 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// Whether any of `bits` is set.
static inline bool Has(const UnkMask& mask, u32 bits) { return mask.bits & bits; }

// Whether the path's text contains `text` (the empty path contains nothing).
static inline bool Contains(const CFilePathStrId& path, const char* text) {
    ++path.data->reads;
    if (path.data == &g_file_path_pool->empty)
        return false;
    return CRntString_Contains(&path.data->String(), text);
}

// A limit, or -1 (none) when `unlimited`.
static inline s32 LimitOr(bool unlimited, s32 limit) { return unlimited ? -1 : limit; }

static inline f32 Max(f32 a, f32 b) { return a < b ? b : a; }

void fn_7100fd4544(UnkMgr_0xf18* manager, u32 slot, UnkRequest_7100fd16ec* new_request,
                   __attribute__((noescape)) const UnkMask* kind) {
    auto* self = reinterpret_cast<UnkMusicManager*>(manager);
    auto* state = reinterpret_cast<UnkMusicMgr_b0019*>(manager);
    auto& request = *reinterpret_cast<UnkMusicRequest_lfd4544*>(new_request);
    const auto& tracks = reinterpret_cast<const UnkMusicTracks_lfd4544&>(request.paths);
    if (tracks.count == 0)
        return;
    if (tracks.count != 1) {
        fn_7100fd6438(manager, slot, *new_request, *kind);
        return;
    }
    const UnkMusicTrack_lfd4544& track = tracks.data[0];
    if (track.path.data == &g_file_path_pool->empty)
        return;

    UnkMusicDesc_lfd4544 desc;
    desc.group = 1;
    desc.path.Id() = track.path;
    desc.name = request.name;
    if (self->field_0xf0a && Contains(track.path, "/music/")) {
        // The track of the same name under "no_music".
        UnkMusicText_lfd4544 text("streams/no_music/no_music_");
        u32 start = CRntString_FindLastChar(&StringOf(track.path), '/', -1) + 1;
        {
            const CRntString& path = StringOf(track.path);
            u32 length = path.length - start;
            const char* name = path.data + start;
            UnkMusicText_lfd4544 file;
            CRntString_AssignPrefix(file.Str(), name, length);
            CRntString_Append(text.Str(), file.Str());
        }
        desc.path.Id() = static_cast<CFilePathStrId&&>(UnkTextPath_lfd4544(*text.Str()).Id());
    }

    const auto& stream = reinterpret_cast<const UnkId_71010182fc&>(desc.path);
    f32 volume = fn_71010182fc(stream);
    if (volume > -0.001f) {
        desc.volume = Max(volume, 0.001f);
    } else {
        SetMusicStreamVolumeOverrideIfUnset(stream, request.volume);
        desc.volume = request.volume;
    }
    desc.direction = track.field_0x10;
    desc.field_0x1c = track.field_0x8;
    desc.field_0x20 = track.field_0xc;
    desc.field_0x30 = request.field_0x10;
    desc.field_0x34 = request.field_0xc;
    bool unlimited = Has(*kind, 0x80);
    desc.field_0x24 = LimitOr(unlimited, request.field_0x1c);
    desc.field_0x28 = LimitOr(unlimited, request.field_0x20);
    desc.field_0x38 = request.field_0x18;

    if (state->enabled) {
        UnkPlayingHandle_ovb0074 sound = CSoundSystem_PlayOrRestartSound(
            reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
            reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
        if (sound.Get()) {
            UnkSoundMgr* system = g_unk_7101d4d820;
            f32 level = request.field_0x14 *
                        reinterpret_cast<const UnkSoundTunable_lfd4544&>(g_tunable_sound_system_atk).music_volume;
            fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(reinterpret_cast<UnkSoundManager_lfd4544*>(system)->ramps), 5, level,
                          desc.field_0x30 + desc.field_0x34);
            if ((state->hold_count > 0 || Has(*kind, 0x100)) && !Has(*kind, 0x40))
                fn_7100105bac(sound.Get(), 0.2f);
            if (self->slot_active.GrowAt(slot))
                fn_7100105c9c(sound.Get(), 0.2f);
        }
    } else if (request.on_silent) {
        request.on_silent(StringOf(track.path).data);
    }

    auto& requests = reinterpret_cast<UnkMusicRequests_lfd4544&>(self->entries);
    requests[slot] = request;
    requests[slot].volume = desc.volume;
    requests[slot].channel = request.channel;
}
