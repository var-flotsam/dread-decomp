// Unit 25: resolves a key's id and file-path pair through the resource registry (g_unk_7101d4bbc0): when the
// path is one of the entry's names it is used as it is; otherwise the entry's directory (or the key's path) is
// joined with each of the entry's names and the newest file the file registry reports wins. Names and layouts
// are placeholders.
#include "base/UnkPooledStrId.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/animation/CAnimationResource.h"
#include "game/UnkTU27.h"
#include "game/UnkTU57.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CRntString;
using base::global::FilePathStrIdBase;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkRegistry_7100d92158;
extern char g_unk_7101d4e578[] __attribute__((visibility("hidden")));
bool CRntString_ContainsString(const CRntString* self, const CRntString* other);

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

struct UnkNames_l01a39c {
    u8 pad_0x0[0x30];
    base::UnkPooledString* names;  // 0x30
    u32 name_count;            // 0x38
};

struct UnkSearchEntry_l01a39c {
    UnkNames_l01a39c* names;
    u8 pad_0x8[0x18];
    base::UnkPooledString directory;  // 0x20, a file-path id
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

UnkPair_l01a39c fn_710001a39c(const UnkKey_l01a39c* key) {
    UnkSearchEntry_l01a39c* entry = reinterpret_cast<UnkSearchEntry_l01a39c*>(
        fn_7100020320(g_unk_7101d4bbc0, reinterpret_cast<const UnkRegistryKey*>(key)));
    UnkNames_l01a39c* names = entry->names;
    for (base::UnkPooledString *p = names->names, *e = p + names->name_count; p != e; ++p) {
        if (CRntString_ContainsString(&IdString(key->path), &IdString(*p)))
            return UnkPair_l01a39c(g_unk_7101d4e578, key->path);
    }

    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> dir;
    if (entry->directory.data != &g_file_path_pool->empty) {
        CRntString_Assign(dir.Str(), &IdString(entry->directory));
        // The key's file name: what follows the last '/' of its path.
        const CRntString& path = IdString(key->path);
        u32 start = CRntString_FindLastChar(&IdString(key->path), '/', -1) + 1;
        u32 length = path.length - start;
        const char* text = path.data + start;
        UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name;
        CRntString_AssignPrefix(name.Str(), text, length);
        CRntString_Append(dir.Str(), name.Str());
    } else {
        CRntString_Assign(dir.Str(), &IdString(key->path));
    }

    UnkPair_l01a39c result;
    s64 newest = 0;
    names = entry->names;
    for (base::UnkPooledString *p = names->names, *e = p + names->name_count; p != e; ++p) {
        UnkPair_l01a39c candidate(g_unk_7101d4e578, UnkBuiltPath_l01a39c(CRntString_Concat(dir.Str(), &IdString(*p))));
        UnkFileInfo_l01a39c info;
        UnkRegistry_0x70* reg = g_unk_7101d4b5a0;
        if (!reg) {
            reg = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
            fn_7100087388(reg);
            g_unk_7101d4b5a0 = reg;
        }
        u32 mask = UnkQueryDefaultMask();
        reinterpret_cast<UnkFileQuery_l01a39c*>(reg)->vf_0x20(&candidate, &info, &mask);
        if (newest == 0 || (info.found && info.time > newest)) {
            result.id = candidate.id;
            result.path = candidate.path;
            newest = (info.flags & 4) ? info.time : 0;
        }
    }
    return result;
}
