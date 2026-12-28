// Unit 322: the constructor of a singleton's base: a texture, an array of shared objects and a second
// container; it loads "gui/textures/white.bctex" and keeps it if it is a render resource.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU322.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkShared_l21c4cc;
struct UnkSlotPool_ovb0224;

// A container of its own allocator, with growth step 10 and allocation flags 0xe.
struct UnkList_l21c4cc {
    void* field_0x0 = nullptr;
    u64 field_0x8 = 0;
    u64 field_0x10 = 0;
    u32 step = 10;
    u32 flags = 0xe;
    base::IAllocator* allocator = GetDefaultAllocator();
};

struct UnkTextureHolder_l21c4cc {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkResRef texture;                       // 0x10
    CRntVector<UnkShared_l21c4cc*> objects;  // 0x18
    UnkList_l21c4cc field_0x40;              // 0x40
};
static_assert(__builtin_offsetof(UnkTextureHolder_l21c4cc, field_0x40) == 0x40, "layout");

static inline const CFilePathStrId& AsPath(base::global::StringPoolEntry* const& data) {
    return reinterpret_cast<const CFilePathStrId&>(data);
}

namespace {
// A file path id built from a literal, the empty id standing in for none.
struct UnkLiteralPath_l21c4cc {
    base::global::StringPoolEntry* data;

    UnkLiteralPath_l21c4cc(const char* str) {
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        u64 length = __builtin_strlen(str);
        u64 hash = StringCrc64(str, length);
        base::global::StringPoolEntry* found = StringPool_Find(g_file_path_pool, hash);
        if (found)
            ++found->ref_count;
        else
            found = StringPool_Insert(g_file_path_pool, hash, str, length, true);
        base::global::StringPool* pool = g_file_path_pool;
        data = found ? found : &pool->empty;
    }
    ~UnkLiteralPath_l21c4cc() {
        if (base::global::StringPool* pool = g_file_path_pool) {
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
}  // namespace

// The resource if it is a render resource (msapi::res::CRenderRes), else none.
static inline UnkResRef AsRenderRes(const UnkResRef& resource) {
    UnkResRef result;
    base::core::CAsset* asset = resource.ptr;
    if (asset) {
        const base::reflection::ReflectedObject* object =
            reinterpret_cast<const base::reflection::ReflectedObject*>(asset);
        if (fn_710009d50c(object->refl_GetDynamicClass(), fn_71001b122c())) {
            ++asset->ref_count;
            result.ptr = asset;
        }
    }
    return result;
}

void fn_710021c4cc(UnkSlotPool_ovb0224* pool) {
    UnkTextureHolder_l21c4cc* self = reinterpret_cast<UnkTextureHolder_l21c4cc*>(pool);
    self->vtable = g_unk_7101a20420 + 2;
    new (&self->texture) UnkResRef();
    new (&self->objects) CRntVector<UnkShared_l21c4cc*>(0xf);
    new (&self->field_0x40) UnkList_l21c4cc;

    UnkResKey key(g_unk_716e4540f8.name, AsPath(UnkLiteralPath_l21c4cc("gui/textures/white.bctex").data));
    UnkResRef loaded = fn_71000ead80(g_unk_7101d472f8, &key, 8, nullptr);
    self->texture = AsRenderRes(loaded);
}
