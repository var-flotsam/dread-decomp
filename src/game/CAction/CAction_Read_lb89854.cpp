// Unit 1728 (tools/tu_map.py, hint CAction): reads an action's definition from a file: its class, its settings,
// the resource it plays, its keys, its named tracks, its timeline and its curves.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAssetResRef.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU27.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkKey12Array;
struct UnkRecord120;
struct UnkRecord_lc7ab58;
struct UnkTimelineEvents;
struct UnkTrackArray;
struct UnkUnit1728Record_b43a3;

u64 fn_7100b89f84(CRntFile* file, CFilePathStrId* out);
u64 ReadLengthPrefixedStrIdFromFile(CRntFile* file, void* out);
void fn_7100b8948c(UnkKey12Array* self, CRntFile* file);
using UnkRecord120Table = CRntSmallDictionary<void*, UnkRecord120>;
void fn_7100b8a134(UnkRecord120Table* self, u32 n);
void fn_7100b8a5d8(CRntVector<u8>* vector, u32 capacity);
void fn_7100b8b964(UnkUnit1728Record_b43a3* self);                          // A track's constructor.
struct UnkTimeline_lc95230;
void fn_7100c95230(UnkTimeline_lc95230* self, const CStrId& name, CRntFile* file);  // Reads a track.
void fn_710006b6e4(UnkTrackArray* self, CRntFile* file);
void fn_7100068f5c(UnkTimelineEvents* self, CRntFile* file);
char* fn_7100c7aaec(char* p0);  // A curve's constructor.
void fn_7100c7ab58(UnkRecord_lc7ab58* self, CRntFile* file);

// The ids a resource is looked up by: its category and its path (counted copies).
struct UnkResourceIds_lb89854 {
    CStrId category;
    CFilePathStrId path;
};

// A named track, built and read out of line.
struct UnkNamedTrack_lb89854 {
    u8 data[0x120];
};

// The tracks, by their names' hashes.
struct UnkNamedTracks_lb89854 {
    UnkNamedTrack_lb89854* values;
    u64* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100b8a134(reinterpret_cast<UnkRecord120Table*>(this), n); }

    UnkNamedTrack_lb89854& Back() {
        UnkNamedTrack_lb89854* end = &values[count];
        return count == 0 ? *values : end[-1];
    }

    // Appends a new track under `key` and returns it.
    UnkNamedTrack_lb89854& Add(u64 key) {
        if (count == capacity)
            Reserve(count + step);
        keys[count] = key;
        fn_7100b8b964(reinterpret_cast<UnkUnit1728Record_b43a3*>(&values[count]));
        ++count;
        return Back();
    }
};

// A curve, built and read out of line.
struct UnkCurve_lb89854 {
    u8 data[0x60];
};

struct UnkCurves_lb89854 {
    UnkCurve_lb89854* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100b8a5d8(reinterpret_cast<CRntVector<u8>*>(this), n); }

    UnkCurve_lb89854& Back() {
        UnkCurve_lb89854* end = &data[count];
        return count == 0 ? *end : end[-1];
    }

    // Appends a new curve and returns it. A full array without a step hangs, as the engine's vectors do.
    UnkCurve_lb89854& Add() {
        if (count == capacity) {
            u32 grown = capacity;
            if (step != 0)
                grown = (count / step + 1) * step;
            if ((s32)count >= (s32)grown)
                for (;;) {
                }
            Reserve(grown);
        }
        fn_7100c7aaec(reinterpret_cast<char*>(&data[count]));
        ++count;
        return Back();
    }
};

struct UnkActionDef_lb89854 {
    void* owner;            // 0x0
    const CClass* cls;      // 0x8: the action's class
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 flags;              // 0x34: which optional parts the file holds
    CStrId name;            // 0x38
    u64 field_0x40;
    u64 field_0x48;
    UnkAssetResRef asset;   // 0x50
    u8 keys[0x28];          // 0x58
    UnkNamedTracks_lb89854 named_tracks;  // 0x80
    u8 events[0xc8];        // 0xa8
    u8 tracks[0x28];        // 0x170
    UnkCurves_lb89854 curves;  // 0x198
};
static_assert(__builtin_offsetof(UnkActionDef_lb89854, named_tracks) == 0x80, "layout");
static_assert(__builtin_offsetof(UnkActionDef_lb89854, curves) == 0x198, "layout");

// The registered type as a class, or none if it is another kind of type.
static inline const CClass* AsClass(const ReflectedObject* type) {
    if (!type)
        return nullptr;
    return fn_710009d50c(type->refl_GetDynamicClass(), reinterpret_cast<const CType*>(fn_7100096100()))
               ? reinterpret_cast<const CClass*>(type)
               : nullptr;
}

static inline UnkAssetResRef FindResource(UnkRegistry_7100d92158* registry, const UnkResourceIds_lb89854& ids) {
    return MakeResourceFromRegistryFactory(registry, reinterpret_cast<const base::core::AssetID*>(&ids), true, nullptr);
}

// The resource if it is an asset (base::core::CAsset), else none.
static inline UnkAssetResRef AsAsset(const UnkAssetResRef& resource) {
    UnkAssetResRef result;
    base::core::CAsset* asset = resource.ptr;
    if (asset) {
        const ReflectedObject* object = reinterpret_cast<const ReflectedObject*>(asset);
        if (fn_710009d50c(object->refl_GetDynamicClass(), reinterpret_cast<const CType*>(fn_7100016894()))) {
            ++asset->ref_count;
            result.ptr = asset;
        }
    }
    return result;
}

void fn_7100b89854(UnkActionDef_lb89854* self, const CStrId* name, const u64* id, CRntFile* file, void* owner) {
    self->owner = owner;
    self->name = *name;
    self->field_0x40 = *id;

    u64 class_id;
    CRntFile_Read(file, &class_id, sizeof(class_id), 1);
    if (class_id != ~0ull) {
        UnkVersionRegistry* registry = g_unk_7101d4c8d0;
        u64 key = class_id;
        self->cls = AsClass(reinterpret_cast<const ReflectedObject*>(fn_71000a5118(registry, &key)));
    } else {
        self->cls = fn_7100c97fd8();
    }

    u32 flags;
    CRntFile_Read(file, &flags, sizeof(flags), 1);
    self->flags = flags;
    CRntFile_Read(file, &self->field_0x10, 1, 1);
    CRntFile_Read(file, &self->field_0x14, 1, 1);
    CRntFile_Read(file, &self->field_0x18, 1, 1);
    CRntFile_Read(file, &self->field_0x1c, 1, 1);
    CRntFile_Read(file, &self->field_0x20, sizeof(u32), 1);
    CRntFile_Read(file, &self->field_0x2c, sizeof(u32), 1);
    CRntFile_Read(file, &self->field_0x30, sizeof(u32), 1);
    CRntFile_Read(file, &self->field_0x24, sizeof(u32), 1);
    CRntFile_Read(file, &self->field_0x28, sizeof(u32), 1);
    if (self->flags & 0x20)
        CRntFile_Read(file, &self->field_0x48, sizeof(u64), 1);
    if (self->flags & 0x40) {
        CFilePathStrId path;
        fn_7100b89f84(file, &path);
        self->asset = AsAsset(
            FindResource(g_unk_7101d4bbc0,
                         UnkResourceIds_lb89854{*reinterpret_cast<const CStrId*>(g_unk_7101d4b418), path}));
    }
    fn_7100b8948c(reinterpret_cast<UnkKey12Array*>(self->keys), file);

    u32 track_count;
    CRntFile_Read(file, &track_count, sizeof(track_count), 1);
    self->named_tracks.Reserve(track_count);
    for (u32 i = 0; i < track_count; ++i) {
        CStrId track_name;
        ReadLengthPrefixedStrIdFromFile(file, &track_name);
        UnkNamedTrack_lb89854& track = self->named_tracks.Add(track_name.data->Key());
        fn_7100c95230(reinterpret_cast<UnkTimeline_lc95230*>(&track), track_name, file);
    }

    fn_710006b6e4(reinterpret_cast<UnkTrackArray*>(self->tracks), file);
    fn_7100068f5c(reinterpret_cast<UnkTimelineEvents*>(self->events), file);

    u32 curve_count;
    CRntFile_Read(file, &curve_count, sizeof(curve_count), 1);
    self->curves.Reserve(curve_count);
    for (u32 i = 0; i < curve_count; ++i)
        fn_7100c7ab58(reinterpret_cast<UnkRecord_lc7ab58*>(&self->curves.Add()), file);
}
