// Unit 2739: the variants of a file path, cached by path: for each of the 16 variant names the path
// with "_<name>" inserted before its extension, kept when the file registry knows the file. The list
// is built once and kept in a chained map (g_unk_7172a0c400).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/UnkChainedMap.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::FilePathStrIdBase;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkFxList_l78f9a8;
struct UnkPathEntry_l1aaaf0;
using UnkPathEntryVector_l1aaaf0 = base::global::CRntVector<UnkPathEntry_l1aaaf0>;
void fn_71011aaaf0(UnkPathEntryVector_l1aaaf0* self, const UnkPathEntryVector_l1aaaf0* other);

extern UnkChainedMap g_unk_7172a0c400;
// The 16 variant names.
extern const char* const g_unk_7101cb5738[16] __attribute__((visibility("hidden")));

using UnkString_l1a7fcc = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// A file path whose move leaves the source empty.
struct UnkPath_l1a7fcc : FilePathStrIdBase {
    explicit UnkPath_l1a7fcc(const CRntString& str) { fn_710001a270(this, str, true); }
    UnkPath_l1a7fcc(const UnkPath_l1a7fcc& other) : FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkPath_l1a7fcc(UnkPath_l1a7fcc&& other) : FilePathStrIdBase(other) {
        other.data = &g_file_path_pool->empty;
    }
    bool operator==(const UnkPath_l1a7fcc& other) const { return data == other.data; }
    u32 Hash() const { return data->Hash(); }
    ~UnkPath_l1a7fcc() {
        if (StringPool* pool = g_file_path_pool) {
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

// A variant: its index among the names and its path. The index is a bit-field, read and written
// with no type of its own, so a store to it may alias the list's count and the pool.
struct UnkVariant_l1a7fcc {
    u32 index : 32;
    UnkPath_l1a7fcc path;

    UnkVariant_l1a7fcc(u32 index, const UnkPath_l1a7fcc& path) : index(index), path(path) {}
    UnkVariant_l1a7fcc(UnkVariant_l1a7fcc&& other)
        : index(other.index), path(static_cast<UnkPath_l1a7fcc&&>(other.path)) {}
};

using UnkVariantList_l1a7fcc = CRntVector<UnkVariant_l1a7fcc>;

// The variants as a map node holds them: built in place by the list's copy (fn_71011aaaf0), so plain fields.
struct UnkVariants_l1a7fcc {
    UnkVariant_l1a7fcc* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkVariants_l1a7fcc(const UnkVariants_l1a7fcc& other) {
        fn_71011aaaf0(reinterpret_cast<UnkPathEntryVector_l1aaaf0*>(this),
                      reinterpret_cast<const UnkPathEntryVector_l1aaaf0*>(&other));
    }
};
static_assert(sizeof(UnkVariants_l1a7fcc) == sizeof(UnkVariantList_l1a7fcc), "variants layout");

using UnkVariantMap_l1a7fcc = base::global::CRntDictionary<UnkPath_l1a7fcc, UnkVariants_l1a7fcc>;
static_assert(sizeof(UnkVariantMap_l1a7fcc) == sizeof(UnkChainedMap), "map layout");
static_assert(sizeof(UnkVariantMap_l1a7fcc::TNode) == 0x48, "node layout");

// The id and path pair the file registry is asked with: built by fn_710008d2ec, destroyed by
// fn_710008d8e8.
struct UnkFileKey_l1a7fcc {
    StringPoolEntry* id;
    StringPoolEntry* path;
};

// The string of an id, counting the read.
inline const CRntString& IdString(const FilePathStrIdBase& id) {
    ++id.data->reads;
    return id.data->String();
}

inline const char* VariantName(u32 index) {
    if (index < 16)
        return g_unk_7101cb5738[index];
    return g_empty_text;
}

// Copies `src` to `dst` in lower case.
inline void ToLower(char* dst, const char* src) {
    dst[0] = '\0';
    u32 length = strlen(src);
    if (length != 0) {
        for (u32 i = 0; i < length; ++i) {
            u8 c = src[i];
            dst[i] = (u8)(c - 'A') < 26 ? c + ('a' - 'A') : c;
        }
        dst[length] = '\0';
    }
}

// `text` in lower case.
inline UnkString_l1a7fcc LowerCase(const char* text) {
    char lower[0x100];
    ToLower(lower, text);
    return UnkString_l1a7fcc(lower);
}

// The path's variants; the callers know the list as UnkFxList_l78f9a8.
// CLEANUP(steering): empty barrier: keeps the bounds check of VariantName, which the loop's range folds
UnkFxList_l78f9a8* fn_71011a7fcc(const CFilePathStrId* path) {
    auto* key = static_cast<const UnkPath_l1a7fcc*>(static_cast<const FilePathStrIdBase*>(path));
    auto& map = reinterpret_cast<UnkVariantMap_l1a7fcc&>(g_unk_7172a0c400);
    UnkVariantMap_l1a7fcc::TNode* node = map.FindNode(*key);
    if (!node) {
        UnkVariantList_l1a7fcc variants(0xf);
        {
            const CRntString& path_text = IdString(*key);
            UnkString_l1a7fcc full;
            CRntString_Assign(full.Str(), &path_text);
            s32 dot = CRntString_FindLastChar(full.Str(), '.', -1);
            if (dot != -1) {
                // The path up to its extension, and the extension.
                const char* text = full.Str()->data;
                UnkString_l1a7fcc stem;
                CRntString_AssignPrefix(stem.Str(), text, dot);
                u32 rest = full.Str()->length - dot;
                const char* extension_text = full.Str()->data + (u32)dot;
                UnkString_l1a7fcc extension;
                CRntString_AssignPrefix(extension.Str(), extension_text, rest);

                for (u32 i = 0; i != 16; ++i) {
                    // The bounds check of VariantName stays: the loop's range would fold it.
                    __asm__("" : "+r"(i));
                    UnkString_l1a7fcc name(stem);
                    CRntString_AppendCString(name.Str(), "_");
                    CRntString_Append(name.Str(), LowerCase(VariantName(i)).Str());
                    CRntString_Append(name.Str(), extension.Str());
                    UnkPath_l1a7fcc variant(*name.Str());
                    // Kept when the file registry knows the file.
                    UnkRegistry_0x70* registry = g_unk_7101d4b5a0;
                    if (!registry) {
                        registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
                        fn_7100087388(registry);
                        g_unk_7101d4b5a0 = registry;
                    }
                    bool found;
                    {
                        UnkFileKey_l1a7fcc file;
                        fn_710008d2ec(reinterpret_cast<UnkStrPair_0x10*>(&file),
                                      static_cast<const CFilePathStrId*>(static_cast<const FilePathStrIdBase*>(&variant)));
                        found = fn_7100087850(registry, reinterpret_cast<const UnkStrPair_0x10*>(&file));
                        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&file));
                    }
                    if (found)
                        variants.EmplaceBack(UnkVariant_l1a7fcc(i, variant));
                }
            }

            node = map.Insert(*key, reinterpret_cast<const UnkVariants_l1a7fcc&>(variants));
        }
        variants.Free();
    }
    return reinterpret_cast<UnkFxList_l78f9a8*>(&node->value);
}
