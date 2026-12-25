// Unit 324 (the media stream object): opens a source under the object's lock, taking its id and path
// and, when asked, registering the path with the file registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkPathKey.h"
#include "game/UnkTU324.h"
#include "game/UnkTU325.h"
#include "types.h"

struct UnkMediaOpen_l21ecb4 {
    u8 pad_0x0[0xc];
    u32 kind;                 // 0xc
    UnkStrIdPathPair source;  // 0x10
    u8 pad_0x20[0xc];
    s32 state;                // 0x2c
    u8 pad_0x30[8];
    u8 entry[8];              // 0x38, filled by the registry
    bool registered;          // 0x40
    u8 pad_0x41[0x960 - 0x41];
    nn::os::MutexType lock;   // 0x960
    u8 pad_0x980[0xad0 - 0x980];
    u32 mode;                 // 0xad0
};
static_assert(__builtin_offsetof(UnkMediaOpen_l21ecb4, lock) == 0x960, "layout");
static_assert(__builtin_offsetof(UnkMediaOpen_l21ecb4, mode) == 0xad0, "layout");

struct UnkRegistryVtable_l21ecb4 {
    void* slots[5];
    void (*add)(UnkRegistry_0x70* self, const UnkStrPair_0x10* key, void* out, s32 count,
                base::IAllocator* allocator, s32 align, s32 flags);
};

// Holds a mutex for its scope.
struct UnkScopedLock_l21ecb4 {
    nn::os::MutexType* mutex;
    explicit UnkScopedLock_l21ecb4(nn::os::MutexType* m) : mutex(m) { fn_710006691c(mutex); }
    ~UnkScopedLock_l21ecb4() { fn_7100066920(mutex); }
};

// A path id's text, counting the read.
inline const char* PathText(const base::global::CFilePathStrId& path) {
    ++path.data->reads;
    return path.data->string.data ? path.data->string.data : g_empty_text;
}

s32 fn_710021ecb4(void* obj, const UnkPathKey& key_in, u32 mode, bool register_path) {
    UnkMediaOpen_l21ecb4* self = static_cast<UnkMediaOpen_l21ecb4*>(obj);
    const UnkStrIdPathPair* source = reinterpret_cast<const UnkStrIdPathPair*>(&key_in);
    UnkScopedLock_l21ecb4 guard(&self->lock);
    switch (self->state) {
    case 0:
        self->kind = fn_7100220880(PathText(source->path));
        self->mode = mode;
        self->source = *source;
        if (register_path) {
            self->registered = true;
            base::IAllocator* allocator = GetDefaultAllocator();
            UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
            if (!reg) {
                reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
                fn_7100087388(reg);
                g_unk_7101d4b5a0 = reg;
            }
            UnkStrPair_0x10 key;
            fn_710008d680(&key, PathText(source->path));
            static_cast<UnkRegistryVtable_l21ecb4*>(reg->vtable)->add(reg, &key, self->entry, 1, allocator, 8, 0x54);
            fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&key));
        }
        fn_710021eed0(reinterpret_cast<UnkMedia324_l21eed0*>(self));
        return 1;
    case 2:
        return 1;
    default:
        return 3;
    }
}
