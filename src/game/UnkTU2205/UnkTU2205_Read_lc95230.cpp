// Unit 2205: reads a named timeline from a file: its list of clips (each linked to the next, with its times in
// tenths and the animation or blend space its path names), then its tracks and events.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU27.h"
#include "types.h"

using base::core::CAsset;
using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CStrId;

struct UnkEntry_7100c95890;
struct UnkTimelineEvents;
struct UnkTrackArray;

void fn_7100c95890(base::global::CRntVector<UnkEntry_7100c95890>* self, u32 n);
[[noreturn]] void fn_7100c95a90();  // abort: a name too short for its suffix
u64 fn_7100b89f84(CRntFile* file, CFilePathStrId* out);
void fn_710006b6e4(UnkTrackArray* self, CRntFile* file);
void fn_7100068f5c(UnkTimelineEvents* self, CRntFile* file);

struct UnkAssetResRef {
    base::core::CAsset* ptr;
    ~UnkAssetResRef() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

// One clip: when it starts and ends, four words, the resource it plays and the clip after it.
struct UnkClip_lc95230 {
    f32 start;
    f32 end;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    CAsset* resource;       // 0x18
    UnkClip_lc95230* next;  // 0x20

    UnkClip_lc95230() : resource(nullptr), next(nullptr) {}
};
static_assert(sizeof(UnkClip_lc95230) == 0x28, "layout");

// The clips (base::global::CRntVector's layout).
struct UnkClipVector_lc95230 {
    UnkClip_lc95230* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100c95890(reinterpret_cast<base::global::CRntVector<UnkEntry_7100c95890>*>(this), n); }
    // Adds a clip and gives it.
    UnkClip_lc95230& Add() {
        u32 n = count + 1;
        Reserve(n);
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkClip_lc95230();
        count = n;
        UnkClip_lc95230* end = &data[n];
        return n ? end[-1] : *end;
    }
};

struct UnkTimeline_lc95230 {
    CStrId name;                  // 0x0
    UnkClipVector_lc95230 clips;  // 0x8
    u8 events[0xc8];              // 0x30, an UnkTimelineEvents
    u8 tracks[1];                 // 0xf8, an UnkTrackArray
};
static_assert(__builtin_offsetof(UnkTimeline_lc95230, events) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkTimeline_lc95230, tracks) == 0xf8, "layout");

// A counted copy of a path that is known not to be empty.
struct UnkKeptPath_lc95230 : base::global::FilePathStrIdBase {
    explicit UnkKeptPath_lc95230(const CFilePathStrId& path) : base::global::FilePathStrIdBase(path) {
        ++data->ref_count;
    }
    ~UnkKeptPath_lc95230() { reinterpret_cast<CFilePathStrId*>(this)->~CFilePathStrId(); }
};

// The ids a resource is looked up by: its category and its path.
struct UnkResourceIds_lc95230 {
    CStrId category;
    UnkKeptPath_lc95230 path;

    UnkResourceIds_lc95230(const CStrId& category_, const CFilePathStrId& path_) : category(category_), path(path_) {}
    const base::core::AssetID* Id() const { return reinterpret_cast<const base::core::AssetID*>(this); }
};

// Keeps the resource the lookup found when it is an asset.
static inline void SetResource(UnkClip_lc95230* clip, const UnkAssetResRef& found) {
    UnkAssetResRef kept{nullptr};
    if (CAsset* r = found.ptr) {
        if (fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(r)->refl_GetDynamicClass(),
                          reinterpret_cast<const base::reflection::CType*>(fn_7100016894()))) {
            ++r->ref_count;
            kept.ptr = r;
        }
    }
    CAsset* resource = kept.ptr;
    if (clip->resource != resource) {
        if (resource)
            ++resource->ref_count;
        if (CAsset* old = clip->resource) {
            if (--old->ref_count == 0)
                fn_710001737c(old);
        }
        clip->resource = resource;
    }
}

// Whether the path names a blend space.
static inline bool IsBlendSpace(const CFilePathStrId& path) {
    ++path.data->reads;
    const char* text = path.data->string.data;
    if (!text)
        text = g_empty_text;
    u64 length = strlen(text);
    if (length < 4)
        fn_7100c95a90();
    return __builtin_memcmp(text + (length - 4), "mbls", 4) == 0;
}

static inline f32 ReadTenths(u32 value) { return static_cast<f32>(value) * 0.1f; }

void fn_7100c95230(UnkTimeline_lc95230* self, const CStrId& name, CRntFile* file) {
    self->name = name;
    u32 count;
    CRntFile_Read(file, &count, 4, 1);
    self->clips.Reserve(count);
    UnkClip_lc95230* previous = nullptr;
    for (u32 i = 0; i < count; ++i) {
        UnkClip_lc95230* clip = &self->clips.Add();
        if (previous)
            previous->next = clip;
        u32 start;
        u32 end;
        CRntFile_Read(file, &start, 4, 1);
        CRntFile_Read(file, &end, 4, 1);
        clip->start = ReadTenths(start);
        clip->end = ReadTenths(end);
        CRntFile_Read(file, &clip->field_0x8, 4, 1);
        CRntFile_Read(file, &clip->field_0xc, 4, 1);
        CRntFile_Read(file, &clip->field_0x10, 4, 1);
        CRntFile_Read(file, &clip->field_0x14, 4, 1);

        CFilePathStrId path;
        fn_7100b89f84(file, &path);
        if (path.data != &g_file_path_pool->empty) {
            if (IsBlendSpace(path))
                SetResource(clip, MakeResourceFromRegistryFactory(
                                      g_unk_7101d4bbc0,
                                      UnkResourceIds_lc95230(*reinterpret_cast<const CStrId*>(g_unk_7101d4c138), path).Id(),
                                      true, nullptr));
            else
                SetResource(clip, MakeResourceFromRegistryFactory(
                                      g_unk_7101d4bbc0,
                                      UnkResourceIds_lc95230(*reinterpret_cast<const CStrId*>(g_unk_7101d4b418), path).Id(),
                                      true, nullptr));
        }
        previous = clip;
    }
    fn_710006b6e4(reinterpret_cast<UnkTrackArray*>(self->tracks), file);
    fn_7100068f5c(reinterpret_cast<UnkTimelineEvents*>(self->events), file);
}
