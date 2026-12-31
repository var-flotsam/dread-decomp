// base::file::CFileCacheDevice unit: answers a query from the size cache at +0x18 when it holds the file,
// otherwise (or for more detailed queries) passes it to the wrapped device.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCachePathData_l086ec8 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkCacheFile_l086ec8 {
    UnkCachePathData_l086ec8* path;
};

struct UnkCacheResult_l086ec8 {
    u8 valid;
    u8 pad_0x1[3];
    u32 flags;
    s64 size;
};

struct UnkCachedDevice_l086ec8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual u32 Query(UnkCacheFile_l086ec8* file, UnkCacheResult_l086ec8* result, const u32* wanted);
};

struct UnkCacheSizes_l086ec8 {
    bool enabled;
    u8 rest[0x97];
};

struct UnkFileCacheDevice_l086ec8 {
    u8 pad_0x0[0x10];
    UnkCachedDevice_l086ec8* device;
    UnkCacheSizes_l086ec8 sizes;  // +0x18
};

u64 fn_7100085610(char* p0, char* p1);

// The size the cache holds under `key`, null when there is none.
static inline const s32* FindSize(UnkCacheSizes_l086ec8& sizes, u64 key) {
    return reinterpret_cast<const s32*>(
        fn_7100085610(reinterpret_cast<char*>(&sizes), reinterpret_cast<char*>(&key)));
}

u32 fn_7100086ec8(UnkFileCacheDevice_l086ec8* self, UnkCacheFile_l086ec8* file, UnkCacheResult_l086ec8* result,
                  const u32* wanted) {
    if (self->sizes.enabled) {
        const s32* size = FindSize(self->sizes, file->path->hash);
        if (!size)
            return 1;
        result->valid = 1;
        if (*wanted & 1) {
            result->size = *size;
            result->flags |= 1;
        }
        if (*wanted >= 2)
            self->device->Query(file, result, wanted);
        return 0;
    }
    return self->device->Query(file, result, wanted);
}
