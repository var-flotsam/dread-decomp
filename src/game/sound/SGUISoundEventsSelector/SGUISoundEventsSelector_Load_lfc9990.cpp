// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): loads the GUI sound events
// resource ("system/snd/guisoundevents") through the sound manager, or builds it when the manager has
// none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2527.h"
#include "types.h"

using base::global::CFilePathStrId;

// A counted reference to a resource; assignment takes its source by value.
struct UnkSoundRef_lfc9990 {
    base::core::CAsset* ptr;

    UnkSoundRef_lfc9990() : ptr(nullptr) {}
    UnkSoundRef_lfc9990(const UnkSoundRef_lfc9990& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    UnkSoundRef_lfc9990& operator=(UnkSoundRef_lfc9990 other) {
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkSoundRef_lfc9990() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

// The resource loader the sound manager keeps at +8.
struct UnkSoundLoader_lfc9990 {
    virtual void vf_0x0();
    virtual UnkSoundRef_lfc9990 Load(const UnkResKey* key, u32 kind, void* a);
};

struct UnkSoundManagerView_lfc9990 {
    u8 pad_0x0[0x8];
    u8 loader[0x8];  // 0x8

    UnkSoundLoader_lfc9990* Loader() { return reinterpret_cast<UnkSoundLoader_lfc9990*>(loader); }
};

// The owner of the GUI's sound selector (UnkStateSink), as far as it is used here.
struct UnkStateSink;
struct UnkSoundEventsOwner_lfc9990 {
    u8 pad_0x0[0x38];
    base::core::CAsset* resource;  // 0x38

    void SetResource(base::core::CAsset* p) {
        if (resource != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = resource;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            resource = p;
        }
    }
};

base::core::CAsset* fn_71010232cc(UnkResKey key);

static inline const CFilePathStrId& AsPath(base::global::StringPoolEntry* const& data) {
    return reinterpret_cast<const CFilePathStrId&>(data);
}

namespace {
// A file path id built from a literal, the empty id standing in for none.
struct UnkLiteralPath_lfc9990 {
    base::global::StringPoolEntry* data;

    UnkLiteralPath_lfc9990(const char* str) {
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
    ~UnkLiteralPath_lfc9990() {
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

// Asks the sound manager's loader for the resource `key` names.
static inline UnkSoundRef_lfc9990 LoadSoundResource(const UnkResKey& key) {
    UnkSoundRef_lfc9990 resource;
    UnkSoundRef_lfc9990 loaded =
        reinterpret_cast<UnkSoundManagerView_lfc9990*>(g_unk_7101d47318)->Loader()->Load(&key, 0xb, nullptr);
    resource = loaded;
    return resource;
}

void fn_7100fc9990(UnkStateSink* sink) {
    UnkSoundEventsOwner_lfc9990* self = reinterpret_cast<UnkSoundEventsOwner_lfc9990*>(sink);
    UnkResKey key(reinterpret_cast<const UnkResType*>(g_unk_71727ba230)->name,
                  AsPath(UnkLiteralPath_lfc9990("system/snd/guisoundevents").data));
    {
        UnkSoundRef_lfc9990 resource = LoadSoundResource(key);
        self->SetResource(resource.ptr);
    }
    if (!self->resource)
        self->SetResource(fn_71010232cc(UnkResKey(key.type, AsPath(key.path.data))));
}
