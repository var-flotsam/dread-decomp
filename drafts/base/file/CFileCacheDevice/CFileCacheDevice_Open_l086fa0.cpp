// base::file::CFileCacheDevice unit: opens a file through the cache, asking the wrapped device and entering
// the file in the cache on a miss, and hands back a new handle for the cache entry. Names and layouts are
// placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkCachePathData_l086fa0 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkCacheFile_l086fa0 {
    UnkCachePathData_l086fa0* path;
};

struct UnkCachedDevice_l086fa0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual u32 Open(UnkCacheFile_l086fa0* file, void** data, bool flag, void* arg, u32 a5, u32 a6);
};

struct UnkCacheSizes_l086fa0 {
    bool enabled;
    u8 rest[0x97];
};

struct UnkFileCacheDevice_l086fa0 {
    u8 pad_0x0[0x10];
    UnkCachedDevice_l086fa0* device;
    UnkCacheSizes_l086fa0 sizes;  // +0x18
    u8 entries[0x90];             // +0xb0
    bool disabled;                // +0x140
};

u64 fn_7100085610(char* p0, char* p1);
u64 fn_7100086048(char* p0, char* p1);
struct UnkCacheEntry_l0862c4;
struct UnkCacheKey_l0862c4;
struct UnkCacheNode_l0862c4;
namespace base::global {
template <typename T>
struct ChainedHashSet;
}
using UnkCacheSet_l0862c4 = base::global::ChainedHashSet<UnkCacheNode_l0862c4>;
UnkCacheEntry_l0862c4* fn_71000862c4(UnkCacheSet_l0862c4* set, const UnkCacheKey_l0862c4* key, void* owner, u32 flags);
void fn_71000872f4(char* p0, char* p1, char* p2, char* p3);

// NON_MATCHING: 96.4%; the original returns the null entry from the insert directly (no mov w0, wzr).
u32 fn_7100086fa0(UnkFileCacheDevice_l086fa0* self, UnkCacheFile_l086fa0* file, void** handle, bool flag, void* arg,
                  u32 a5, u32 a6) {
    if (self->disabled)
        return 1;
    u64 key = file->path->hash;
    char* entry = reinterpret_cast<char*>(
        fn_7100086048(reinterpret_cast<char*>(self->entries), reinterpret_cast<char*>(&key)));
    if (!entry) {
        void* data = nullptr;
        if (self->sizes.enabled) {
            key = file->path->hash;
            if (!fn_7100085610(reinterpret_cast<char*>(&self->sizes), reinterpret_cast<char*>(&key)))
                return 1;
        }
        u32 status = self->device->Open(file, &data, flag, arg, a5, a6);
        if (status != 0 || !data)
            return status;
        key = file->path->hash;
        entry = reinterpret_cast<char*>(fn_71000862c4(reinterpret_cast<UnkCacheSet_l0862c4*>(self->entries),
                                                      reinterpret_cast<const UnkCacheKey_l0862c4*>(&key), data, 1));
        if (!entry)
            return 0;
    }
    if (handle) {
        char* obj = static_cast<char*>(AllocateObject(0x28, 3));
        fn_71000872f4(obj, reinterpret_cast<char*>(self), reinterpret_cast<char*>(file), entry);
        *handle = obj;
    }
    return 0;
}
