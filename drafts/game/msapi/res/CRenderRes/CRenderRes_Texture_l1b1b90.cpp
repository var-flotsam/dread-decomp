// msapi::res::CRenderRes's unit (tools/tu_map.py unit 238): resolves a key's pair, then asks the file
// registry for the same path with ".bctex" replaced; the replaced pair is returned when the file is found,
// the resolved one otherwise. Names and layouts are placeholders.
#include "base/UnkPooledStrId.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkTunableLine.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU112.h"
#include "game/UnkTU27.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPool;
using base::global::StringPoolEntry;

// What ".bctex" is replaced with.
extern const char* g_unk_7101a1e578;
// The tag the replaced path is paired with.
extern char g_unk_716e554388[] __attribute__((visibility("hidden")));

// The string of an id, counting the read.
template <class Id>
inline const CRntString& IdString(const Id& id) {
    ++id.data->reads;
    return id.data->String();
}

struct UnkKey_l01a39c {
    base::UnkPooledString id;
    FilePathStrIdBase path;  // 0x8
};

// The string id of a pair: a copy takes a reference before the old string is released.
struct UnkPairId_l01a39c {
    StringPoolEntry* data;

    UnkPairId_l01a39c& operator=(const UnkPairId_l01a39c& other) {
        StringPoolEntry* old = data;
        if (old != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_string_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (old != &pool->empty) {
                if (--old->ref_count == 0)
                    StringPool_Release(pool, old);
            }
            data = d;
        }
        return *this;
    }
};

// The file-path id of a pair, assigned as CFilePathStrId is.
struct UnkPairPath_l01a39c {
    StringPoolEntry* data;

    UnkPairPath_l01a39c& operator=(const UnkPairPath_l01a39c& other) {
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
};

// A file-path id built from a string (fn_710001a270).
struct UnkBuiltPath_l01a39c : FilePathStrIdBase {
    explicit UnkBuiltPath_l01a39c(const CRntString& str) { fn_710001a270(this, str, true); }
    ~UnkBuiltPath_l01a39c() {
        if (StringPool* pool = g_file_path_pool) {
            StringPoolEntry* d = data;
            if (d && d != &pool->empty) {
                if (--d->ref_count == 0) {
                    StringPool_Release(pool, d);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkPair_l01a39c {
    UnkPairId_l01a39c id;
    UnkPairPath_l01a39c path;

    UnkPair_l01a39c() { fn_710008d2a0(reinterpret_cast<UnkPathPairTemp_b45a1*>(this)); }
    UnkPair_l01a39c(const void* tag, const FilePathStrIdBase& path) {
        fn_710008d88c(reinterpret_cast<UnkStrIdPathPair*>(this), tag, &path);
    }
    UnkPair_l01a39c(const UnkPair_l01a39c& other) {
        fn_710008d830(reinterpret_cast<UnkStrIdPathPair*>(this), reinterpret_cast<const UnkStrIdPathPair*>(&other));
    }
    ~UnkPair_l01a39c() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

// What the file registry reports about a path.
struct UnkFileInfo_l01a39c {
    bool found = false;
    u32 flags = 0;  // 0x4
    u64 field_0x8;
    u64 field_0x10;
    s64 time;  // 0x18
};

struct UnkFileQuery_l01a39c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(const UnkPair_l01a39c* pair, UnkFileInfo_l01a39c* info, const u32* mask);
};

// What the file registry reports about a texture's path, as this unit lays it out.
struct UnkTextureInfo_l1b1b90 {
    bool found = false;
    u32 flags = 0;  // 0x4
    u8 pad_0x8[0x28];
};

struct UnkTextureQuery_l1b1b90 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(const UnkPair_l01a39c* pair, UnkTextureInfo_l1b1b90* info, const u32* mask);
};

// A zero whose constructor isn't constexpr, so the static is guarded.
struct UnkQueryZero_l01a39c {
    u32 value;
    UnkQueryZero_l01a39c() : value(0) {}
};

inline const UnkQueryZero_l01a39c& UnkQueryZero() {
    static UnkQueryZero_l01a39c s_value asm("g_unk_7101d4e560");
    return s_value;
}

// The complement of that zero's low five bits.
inline u32 UnkQueryDefaultMask() {
    static u32 s_mask asm("g_unk_7101d4e550") = ~UnkQueryZero().value & 0x1f;
    return s_mask;
}

UnkPair_l01a39c fn_710001a39c(const UnkKey_l01a39c* key);

UnkPair_l01a39c fn_71001b1b90(const UnkKey_l01a39c* key) {
    UnkPair_l01a39c resolved = fn_710001a39c(key);
    UnkTunableLine text = ReplaceAllSubstrings(&IdString(resolved.path), ".bctex", g_unk_7101a1e578);
    UnkPair_l01a39c replaced(g_unk_716e554388, UnkBuiltPath_l01a39c(*text.Str()));

    UnkTextureInfo_l1b1b90 info;
    UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
    if (!reg) {
        reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(reg);
        g_unk_7101d4b5a0 = reg;
    }
    alignas(8) u32 mask = UnkQueryDefaultMask();
    reinterpret_cast<UnkTextureQuery_l1b1b90*>(reg)->vf_0x20(&replaced, &info, &mask);
    return info.found ? replaced : resolved;
}
