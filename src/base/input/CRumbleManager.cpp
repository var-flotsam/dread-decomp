// The constructor of the object of unit 51, whose reflected class base::input::CRumbleManager::
// CTunableRumbleManager names the file (the object's own type is unverified; base/input/UnkRumbleManager.h).
#include "base/BlockFreeList.h"
#include "base/input/UnkRumbleChannels.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"

using namespace base::input;

extern char g_unk_7101a1a330[];  // its base vtable (GOT 0x7101cbbf68)
extern char g_unk_7101a1a3d0[];  // its vtable (GOT 0x7101cbc0d8)

void fn_710007533c(void* self);  // the 0x1d00-byte member's constructor
// Sets up the hash map's storage (base::refl_HashMapInit's copy: buckets, nodes).
void fn_7100075958(void* map, u32 buckets, u32 nodes);

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// UnkRumbleChannelsNone()'s static and its guard.
extern UnkRumbleChannels g_unk_7101d58738;
extern u64 g_unk_7101d58740;

void fn_71000733e4(UnkRumbleManager* self) {
    typedef u64 word;
    char* base = reinterpret_cast<char*>(self);
    self->vtable = g_unk_7101a1a330 + 0x10;
    *reinterpret_cast<word*>(base + 0x1ec) = 0;
    *reinterpret_cast<word*>(base + 0x1f4) = 0;
    self->field_0x1fc = 0;
    new (&self->mixers[0]) nn::hid::VibrationMixer();
    new (&self->mixers[1]) nn::hid::VibrationMixer();
    new (&self->targets[0]) nn::hid::VibrationTarget();
    new (&self->targets[1]) nn::hid::VibrationTarget();
    new (&self->connections[0]) nn::hid::VibrationNodeConnection();
    new (&self->connections[1]) nn::hid::VibrationNodeConnection();
    fn_710007533c(self->sub_0x3a0);
    self->field_0x20b0 = 0;
    self->field_0x20a8 = 0;
    self->field_0x20a0 = 0;
    *reinterpret_cast<word*>(base + 0x20b8) = 0xe0000000a;
    self->alloc_0x20c0 = GetDefaultAllocator();
    self->vtable = g_unk_7101a1a3d0 + 0x10;
    UnkPooledChainedMap* m = &self->map;
    m->alloc = GetDefaultAllocator();
    m->flags = 0xe;
    m->size = 0;
    m->buckets.data = nullptr;
    m->buckets.count = 0;
    m->buckets.capacity = 0;
    m->buckets.step = 10;
    m->buckets.grow_on_access = true;
    m->buckets.flags = 0xe;
    base::IAllocator* a = GetDefaultAllocator();
    m->last = nullptr;
    m->first = nullptr;
    m->pool_vtable = g_block_pool_vtable + 0x10;
    m->buckets.allocator = a;
    m->field_0x50 = 0;
    BlockFreeList_Construct(&m->pool);
    m->field_0x80 = 0;
    m->field_0x84 = false;
    fn_7100075958(m, 0xb, 0x200);
    self->field_0x2160 = 0;
    self->field_0x2158 = 0;
    self->field_0x2168 = 10;
    self->field_0x216c = true;
    self->field_0x2170 = 0xf;
    self->alloc_0x2178 = GetDefaultAllocator();
    self->field_0x2180 = 0;
    BlockFreeList_Construct(&self->pool_0x2190);
    self->field_0x21c0 = 0;
    self->field_0x21b8 = 0;
    self->field_0x21c8 = 10;
    self->field_0x21cc = true;
    self->field_0x21d0 = 0xf;
    self->alloc_0x21d8 = GetDefaultAllocator();
    // The zero vector's three words (base/math/UnkZeroVector3.h), copied as words.
    const u32* defaults = reinterpret_cast<const u32*>(&g_unk_710164779c);
    self->field_0x21e8 = defaults[0];
    u32 z = defaults[2];
    self->field_0x21ec = defaults[1];
    self->field_0x21f0 = z;
    self->field_0x21f8 = 0;
    self->field_0x2200 = 0;
    // UnkRumbleChannelsNone() written out: its guard has no name of its own to compare with the original's.
    UnkRumbleChannels* none = &g_unk_7101d58738;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d58740), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d58740)) {
            none->bits = 0;
            __cxa_guard_release(&g_unk_7101d58740);
        }
    }
    self->field_0x2204 = none->bits;
    self->field_0x2208 = 0x100;
}

// The rumble files the manager has loaded, cached by path in its map at +0x20d0.
#include <new>

#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/res/CRes.h"  // the rumble files' resource type

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

// A loaded base::res::CRes as the cache reads it.
struct UnkRumbleSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u64 vf_0x28();
};

struct UnkRumbleRes : base::reflection::ReflectedObject {
    u8 unk_0x8[0x50];
    UnkRumbleSource* source;  // 0x58
    u8 unk_0x60[8];
    u64 field_0x68;
};

// A file-path id that starts empty (making the pool first if needed), assigned as CStrId is.
struct UnkRumblePath : base::global::FilePathStrIdBase {
    UnkRumblePath() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    ~UnkRumblePath() {
        if (StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
    UnkRumblePath& operator=(const UnkRumblePath& other) {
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
    CFilePathStrId* Id() { return reinterpret_cast<CFilePathStrId*>(this); }
};

// A cached rumble file (0x20 bytes): the resource, two values read from it and its path.
struct UnkRumbleFile {
    UnkResRef res;
    u64 field_0x8;
    u32 field_0x10;
    UnkRumblePath path;
};

// The cache: the rumble files by path.
using UnkRumbleFileMap = base::global::CRntDictionary<CFilePathStrId, UnkRumbleFile*>;
using UnkRumbleFileNode = UnkRumbleFileMap::TNode;

// Builds the rumble file's path for `name` (defined in this unit, which lets the compiler see that
// it keeps no pointer to `out`).
bool fn_7100072c00(const void* name, CFilePathStrId* out __attribute__((noescape)));

// The cached rumble file for `name`, loaded and cached on first use (a reference to its resource is
// taken for a cached one); null when it can't be loaded.
UnkRumbleFile* fn_710007454c(UnkRumbleManager* self, const void* name) {
    UnkRumblePath path;
    fn_7100072c00(name, path.Id());
    UnkRumbleFileMap* map = reinterpret_cast<UnkRumbleFileMap*>(reinterpret_cast<char*>(self) + 0x20d0);
    if (map->buckets.count) {
        if (UnkRumbleFileNode* const* bucket = map->BucketFor(*path.Id())) {
            for (UnkRumbleFileNode* n = *bucket; n; n = n->bucket_next) {
                if (n->key.data == path.data) {
                    UnkRumbleFileNode* found = *bucket;
                    while (found->key.data != path.data)
                        found = found->bucket_next;
                    UnkRumbleFile* file = found->value;
                    ++file->res.ptr->ref_count;
                    return file;
                }
            }
        }
    }
    UnkRumbleFile* file = nullptr;
    UnkResKey key(g_unk_7101d676d8.name, *path.Id());
    UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
    if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
        UnkResRef res = fn_71000ead80(g_unk_7101d472f8, &found, 1, nullptr);
        if (res.ptr) {
            UnkRumbleRes* r = reinterpret_cast<UnkRumbleRes*>(res.ptr);
            r = fn_710009d50c(r->refl_GetDynamicClass(), fn_71000e8a5c()) ? r : nullptr;
            file = new (GetDefaultAllocator()->Allocate(sizeof(UnkRumbleFile), 8, 1)) UnkRumbleFile();
            file->res = res;
            file->field_0x10 = (u32)r->field_0x68;
            file->field_0x8 = r->source ? r->source->vf_0x28() : 0;
            file->path = path;
            map->Insert(*path.Id(), file);
        }
    }
    return file;
}

// The manager's pool of 0xa8-byte blocks at +0x2180 (base/UnkBlockArrayPool.h).
#include "base/UnkBlockArrayPool.h"

void fn_7100073900(UnkBlockArrayPool* self, u64 n, u32 flags, base::IAllocator* allocator) {
    UnkBlockArrayPoolCreate<0xa8>(self, n, flags, allocator);
}
