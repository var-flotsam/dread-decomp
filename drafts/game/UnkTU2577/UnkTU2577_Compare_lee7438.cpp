// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): whether a change of sub-area changes the files to keep.
// Gathers the files of both sub-areas; when the two sets differ (or with `all`), copies them out to `list`
// (the current one's) and `set` (the previous one's). Names and layouts are placeholders.
#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkIdList;

// The part of a sub-area read here: the key its files are gathered by.
struct UnkSubAreaKey_lee7438 {
    u8 pad_0x0[0x38];
    base::global::CStrId key;  // 0x38
};

void fn_7100eeb87c(CSubAreaManager* self, const base::global::CStrId* key, UnkResPathVec* out);

inline void Clear(UnkResPathVec* v) {
    for (u64 i = 0; i < v->count; ++i)
        v->data[i].~CFilePathStrId();
    v->count = 0;
}

inline void Release(UnkResPathVec* v) {
    if (v->data) {
        Clear(v);
        v->allocator->Free(v->data);
        v->capacity = 0;
    }
}

inline void GatherFiles(CSubAreaManager* self, const UnkSubArea* area, UnkResPathVec* out) {
    if (area)
        fn_7100eeb87c(self, &reinterpret_cast<const UnkSubAreaKey_lee7438*>(area)->key, out);
}

inline bool Contains(const UnkResPathVec& v, const CFilePathStrId& id) {
    for (u64 i = 0; i < v.count; ++i)
        if (v.data[i] == id)
            return true;
    return false;
}

// Whether every file of `part` is in `whole`.
inline bool ContainsAll(const UnkResPathVec& whole, const UnkResPathVec& part) {
    for (const CFilePathStrId* it = part.data; it != part.data + part.count; ++it)
        if (!Contains(whole, *it))
            return false;
    return true;
}

bool fn_7100ee7438(CSubAreaManager* self, UnkSubArea* prev, UnkSubArea* cur, UnkIdList* list, UnkIdSet* set,
                   bool all) {
    UnkResPathVec* curOut = reinterpret_cast<UnkResPathVec*>(list);
    UnkResPathVec* prevOut = reinterpret_cast<UnkResPathVec*>(set);
    Clear(curOut);
    Clear(prevOut);

    UnkResPathVec curFiles(0xf);
    GatherFiles(self, cur, &curFiles);
    UnkResPathVec prevFiles(0xf);
    GatherFiles(self, prev, &prevFiles);

    bool changed = all;
    if (!ContainsAll(prevFiles, curFiles))
        changed = true;
    if (!ContainsAll(curFiles, prevFiles))
        changed = true;
    if (changed) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(curOut), reinterpret_cast<const UnkStruct_0x28*>(&curFiles));
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(prevOut),
                      reinterpret_cast<const UnkStruct_0x28*>(&prevFiles));
    }

    Release(&prevFiles);
    Release(&curFiles);
    return changed;
}
