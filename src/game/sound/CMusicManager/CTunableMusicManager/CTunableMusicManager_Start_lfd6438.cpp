// sound::CMusicManager::CTunableMusicManager's unit: starts a request on slot `index`: plays its file paths
// through the sound system (or, with sound off, hands the first path to the request's callback), then stores
// the request in the slot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../../game_aca57c/UnkBufferString.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkMask.h"
#include "game/UnkPlayingHandle_ovb0074.h"
#include "game/UnkTU23.h"
#include "game/UnkTU57.h"
#include "game/UnkTU99.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::FilePathStrIdBase;
using base::global::StringPool;
using base::global::StringPoolEntry;

UnkPathVec_b0019* fn_7100fdd4fc(UnkPathVec_b0019* self, const UnkPathVec_b0019* other);

// A file path and three words (built by fn_7100456ac0).
struct UnkMusicPath_l08cdc0 {
    CFilePathStrId path;
    u32 field_0x8;
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicPath_l08cdc0) == 0x18, "UnkMusicPath_l08cdc0 layout");

// The string of a pooled id, counting the read.
static inline const CRntString& StringOf(const FilePathStrIdBase& id) {
    ++id.data->reads;
    return id.data->String();
}

// A file path id that can be moved and built from a string.
struct UnkFilePath_lfd6438 : FilePathStrIdBase {
    UnkFilePath_lfd6438() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    explicit UnkFilePath_lfd6438(const CRntString& str) { fn_710001a270(this, str, true); }
    UnkFilePath_lfd6438(UnkFilePath_lfd6438&& other) {
        data = other.data;
        other.data = &g_file_path_pool->empty;
    }
    ~UnkFilePath_lfd6438() { Release(); }

    UnkFilePath_lfd6438& operator=(UnkFilePath_lfd6438&& other) {
        Release();
        data = other.data;
        other.data = &g_file_path_pool->empty;
        return *this;
    }
    UnkFilePath_lfd6438& operator=(const CFilePathStrId& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }

    // Drops the id, leaving the empty one.
    void Release() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// What the sound system plays (the shape of UnkSoundDesc_ovb0074).
struct UnkMusicDesc_lfd6438 {
    s32 group;
    UnkFilePath_lfd6438 path;  // 0x8
    CStrId name;               // 0x10
    s32 direction;             // 0x18
    s32 field_0x1c;
    s32 field_0x20;
    u32 variant;     // 0x24
    u32 field_0x28;  // unset in the original
    f32 volume;      // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkMusicDesc_lfd6438()
        : group(0), path(EmptyString()), name(CStrId::Empty()), direction(1), field_0x1c(0), field_0x20(-1),
          variant(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f), field_0x38(-1.0f) {}

    static const CRntString& EmptyString() {
        StringPoolEntry* entry = CStrId::Empty().data;
        ++entry->reads;
        return entry->string;
    }
};

// One file of the list the sound system streams.
struct UnkMusicFile_lfd6438 {
    UnkFilePath_lfd6438 path;
    s32 direction;  // 0x8
    s32 field_0xc;
    s32 field_0x10;
};
static_assert(sizeof(UnkMusicFile_lfd6438) == 0x18, "UnkMusicFile_lfd6438 layout");

struct UnkMusicFileList_lfd6438 : CRntVector<UnkMusicFile_lfd6438> {
    explicit UnkMusicFileList_lfd6438(u32 n) : CRntVector(0xf) { Reserve(n); }
    ~UnkMusicFileList_lfd6438() { Free(); }

    // Appends an empty file and returns it.
    UnkMusicFile_lfd6438& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkMusicFile_lfd6438();
        count = n;
        UnkMusicFile_lfd6438* end = &data[n];
        return n ? end[-1] : *end;
    }
};

// A request's file paths, copied out of line.
struct UnkRequestPaths_lfd6438 {
    UnkPathVec_b0019 list;

    UnkRequestPaths_lfd6438& operator=(const UnkRequestPaths_lfd6438& other) {
        fn_7100fdd4fc(&list, &other.list);
        return *this;
    }
};

struct UnkRequest_7100fd16ec {
    u32 field_0x0;
    u32 field_0x4;
    f32 volume;      // 0x8
    f32 field_0xc;
    f32 field_0x10;
    f32 level;       // 0x14
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u8 field_0x24;
    bool field_0x25;
    bool field_0x26;
    UnkRequestPaths_lfd6438 paths;           // 0x28
    void (*on_start)(const char* path);      // 0x50
    CStrId name;                             // 0x58
};
static_assert(sizeof(UnkRequest_7100fd16ec) == 0x60, "UnkRequest_7100fd16ec layout");

struct UnkRequestArray_lfd6438 {
    UnkRequest_7100fd16ec* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    UnkRequest_7100fd16ec& operator[](u32 i) {
        if (autoGrow && count <= i) {
            u32 n = capacity;
            if (capacity <= i && step != 0)
                n = (i / step + 1) * step;
            fn_7100fddcb4(reinterpret_cast<CRntVector<UnkMusicEntry_0x60>*>(this), n);
            fn_7100fde4d8(reinterpret_cast<UnkArray_fdd2b4*>(this), i + 1);
        }
        return data[i];
    }
};

struct UnkMusicMgr_lfd6438 {
    u8 pad_0x0[0xaa];
    bool enabled;    // 0xaa
    u8 pad_0xab[0x1];
    s32 hold_count;  // 0xac
    u8 pad_0xb0[0x8];
    UnkRequestArray_lfd6438 requests;  // 0xb8
    u8 pad_0xd0[0xf0a - 0xd0];
    bool mute_music;  // 0xf0a: music files are swapped for the silent ones
};
static_assert(__builtin_offsetof(UnkMusicMgr_lfd6438, mute_music) == 0xf0a, "layout");

// The sound system's tunable, up to the music channel's volume.
struct UnkSoundTunable_lfd6438 {
    u8 pad_0x0[0x3c];
    f32 music_volume;  // 0x3c
};

struct UnkSoundSystem_lfd6438 {
    void** vtable;
    u8 ramps[0x8];  // 0x8
};

UnkPlayingHandle_ovb0074 fn_71001088d4(UnkSoundSystemPlayView_ovb0074* self, UnkSoundDesc_ovb0074* desc, void* arg);

using UnkString256_lfd6438 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// A path's file name: what follows its last slash.
struct UnkFileName_lfd6438 : UnkString256_lfd6438 {
    UnkFileName_lfd6438(const char* text, u32 length) { CRntString_AssignPrefix(Str(), text, length); }
};

static inline UnkFileName_lfd6438 FileNameOf(const FilePathStrIdBase& path) {
    s32 slash = CRntString_FindLastChar(&StringOf(path), '/', -1);
    const CRntString& text = StringOf(path);
    u32 start = slash + 1;
    u32 length = text.length - start;
    return UnkFileName_lfd6438(text.data + start, length);
}

// Whether the path is a file of the music folder.
static inline bool IsMusicPath(const FilePathStrIdBase& path) {
    const CRntString& text = StringOf(path);
    const StringPoolEntry* empty = &g_file_path_pool->empty;
    return path.data != empty && CRntString_Contains(&text, "/music/");
}

// The list's records with their three words as whole numbers.
static inline const UnkMusicPath_l08cdc0* PathsOf(const UnkPathVec_b0019& list) {
    return reinterpret_cast<const UnkMusicPath_l08cdc0*>(list.data);
}

void fn_7100fd6438(UnkMgr_0xf18* manager, u32 index, const UnkRequest_7100fd16ec& request, const UnkMask& kind) {
    auto* self = reinterpret_cast<UnkMusicMgr_lfd6438*>(manager);
    if (request.paths.list.count == 0)
        return;

    const UnkMusicPath_l08cdc0& first = *PathsOf(request.paths.list);
    UnkMusicDesc_lfd6438 desc;
    desc.group = 1;
    desc.path = first.path;
    if (self->mute_music && IsMusicPath(first.path)) {
        UnkString256_lfd6438 silent("streams/no_music/no_music_");
        CRntString_Append(silent.Str(), FileNameOf(first.path).Str());
        desc.path = UnkFilePath_lfd6438(*silent.Str());
    }
    desc.volume = request.volume;
    desc.direction = first.field_0x10;
    desc.field_0x1c = first.field_0x8;
    desc.field_0x20 = first.field_0xc;
    desc.field_0x30 = request.field_0x10;
    desc.field_0x34 = request.field_0xc;
    desc.variant = kind.bits & 0x80 ? 0xffffffff : request.field_0x1c;
    desc.field_0x28 = kind.bits & 0x80 ? 0xffffffff : request.field_0x20;

    if (self->enabled) {
        UnkMusicFileList_lfd6438 files(request.paths.list.count);
        const UnkMusicPath_l08cdc0* source = PathsOf(request.paths.list);
        const UnkMusicPath_l08cdc0* end = source + request.paths.list.count;
        for (; source != end; ++source) {
            UnkMusicFile_lfd6438& file = files.Add();
            file.path = source->path;
            if (self->mute_music && IsMusicPath(source->path)) {
                UnkString256_lfd6438 silent("streams/no_music/no_music_");
                CRntString_Append(silent.Str(), FileNameOf(source->path).Str());
                file.path = UnkFilePath_lfd6438(*silent.Str());
            }
            file.direction = source->field_0x10;
            file.field_0xc = source->field_0x8;
            file.field_0x10 = source->field_0xc;
        }
        UnkPlayingHandle_ovb0074 handle =
            fn_71001088d4(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                          reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc), &files);
        if (handle.Get()) {
            auto* sound = reinterpret_cast<UnkSoundSystem_lfd6438*>(g_unk_7101d4d820);
            f32 volume =
                request.level * reinterpret_cast<UnkSoundTunable_lfd6438&>(g_tunable_sound_system_atk).music_volume;
            fn_71000fbe1c(reinterpret_cast<UnkRampTable*>(sound->ramps), 5, volume, desc.field_0x30 + desc.field_0x34);
            if (self->hold_count > 0 && !(kind.bits & 0x40))
                fn_7100108a98(g_unk_7101d4d820, reinterpret_cast<u64>(&first), true, 0.2f);
        }
    } else if (request.on_start) {
        request.on_start(StringOf(first.path).data);
    }
    self->requests[index] = request;
}
