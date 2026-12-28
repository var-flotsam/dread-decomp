// Unit 24 (base::core::CAsset). fn_7100017ba0 copies a 0x80-byte record (two maps of file path ids to id
// and path pairs, copied by fn_710001810c; a list of file path ids; a file path id). fn_71000171a0 gives an
// asset its cache key (a string id and a file path id) and loads it with a request through its slot 0x20.
// fn_7100016f88 is the asset's destructor (vtable g_unk_7101a19478): the source path, the map of ids to
// records (fn_7100017ce8 destroys each), the path and the id, then the base destructor (fn_710002384c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCache.h"
#include "base/UnkDestructors.h"
#include "base/UnkResPathVec.h"
#include "base/global/CRntVector.h"
#include "base/core/CAsset.h"
#include "base/core/CBaseObject.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using UnkAssetPathId = base::UnkStrIdMemberOf<g_file_path_pool>;

using base::core::AssetPathTable;
using base::core::AssetTypePaths;
using base::global::CFilePathStrId;
using base::global::CRntVector;

// The list's copy constructor as this unit inlines it (src/base/UnkResRegistry.cpp's UnkResPathVec has the
// same): the source's settings, then its capacity reserved out of line (fn_7100018450) and the ids appended
// one by one.
static inline void CopyConstruct(CRntVector<CFilePathStrId>* self, const CRntVector<CFilePathStrId>& other) {
    new (self) CRntVector<CFilePathStrId>(CRntVector<CFilePathStrId>::SettingsOf(), other);
    fn_7100018450(self, other.capacity);
    for (const CFilePathStrId* p = other.data, *end = other.data + other.count; p != end; ++p) {
        u32 n = self->count;
        u32 new_capacity = self->capacity;
        if (new_capacity <= n && self->step != 0)
            new_capacity = (n / self->step + 1) * self->step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100018450(self, new_capacity);
        // Copied bitwise, then the reference taken: count is reloaded after the store.
        CFilePathStrId* slot = &self->data[self->count];
        base::global::StringPoolEntry* value = p->data;
        __builtin_memcpy(slot, &value, sizeof(value));
        if (&g_file_path_pool->empty != value)
            ++value->ref_count;
        ++self->count;
    }
}

// The record's copy constructor.
void fn_7100017ba0(AssetTypePaths* self, const AssetTypePaths* other) {
    fn_710001810c(&self->path_overrides, &other->path_overrides);
    fn_710001810c(&self->field_0x28, &other->field_0x28);
    CopyConstruct(&self->search_paths, other->search_paths);
    new (&self->directory) CFilePathStrId(other->directory);
}


// The cache key: a string id and a file path id.
struct UnkAssetKey_b0129 {
    base::UnkStrIdMember id;
    UnkAssetPathId path;
};

struct UnkAsset_b0129;
struct UnkAssetVtable_b0129 {
    void* slots_0x0[4];
    bool (*load)(UnkAsset_b0129* self, base::UnkLoadRequest* request);  // 0x20
};

struct UnkAsset_b0129 {
    UnkAssetVtable_b0129* vtable;
    base::UnkStrIdMember id;  // 0x8
    UnkAssetPathId path;      // 0x10
    u8 pad_0x18[0x28];
    UnkAssetPathId source;  // 0x40
    u64 request_word;       // 0x48
};

// Gives the asset its key and loads it with the request (its slot 0x20); with no request it only
// takes the key.
bool fn_71000171a0(void* obj, const char* key, base::UnkLoadRequest* request) {
    UnkAsset_b0129* self = static_cast<UnkAsset_b0129*>(obj);
    const UnkAssetKey_b0129* k = reinterpret_cast<const UnkAssetKey_b0129*>(key);
    self->id = k->id;
    self->path = k->path;
    if (request) {
        self->request_word = request->field_0x8;
        self->source = k->path;
        return self->vtable->load(self, request);
    }
    self->request_word = 0;
    self->source = k->path;
    return true;
}


extern char g_unk_7101a19478[];

// A table's dictionary of records destroyed: the keys, then each record (fn_7100017ce8), then both arrays
// freed.
static inline void Destroy(base::global::CRntSmallDictionary<base::global::CStrId, AssetTypePaths>* types) {
    if (types->keys)
        for (u64 i = 0; i < types->count; ++i)
            types->keys[i].~CStrId();
    if (types->values)
        for (u64 i = 0; i < types->count; ++i)
            fn_7100017ce8(&types->values[i]);
    types->count = 0;
    if (types->keys)
        types->allocator->Free(types->keys);
    if (types->values)
        types->allocator->Free(types->values);
}

// The asset: an id, a file path id and its table of paths.
struct UnkAssetBody_b0129 {
    char* vtable;
    base::UnkStrIdMember id;  // 0x8
    UnkAssetPathId path;      // 0x10
    AssetPathTable paths;     // 0x18
};
static_assert(sizeof(UnkAssetBody_b0129) == 0x48, "layout");

// The asset's destructor: the members in reverse order, then the base destructor.
void fn_7100016f88(void* obj) {
    UnkAssetBody_b0129* self = static_cast<UnkAssetBody_b0129*>(obj);
    self->vtable = g_unk_7101a19478 + 0x10;
    self->paths.base_path.~CFilePathStrId();
    Destroy(&self->paths.types);
    self->path.~UnkAssetPathId();
    self->id.~UnkStrIdMemberOf();
    fn_710002384c(self);
}
