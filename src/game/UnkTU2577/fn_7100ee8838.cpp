// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): the lists a change of area loads and unloads, built from
// the lists at +0xa0 of the two areas. With `all`, they are the whole lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;

struct UnkIdList;

// The part of an area read here: its list.
struct UnkAreaList_lee8838 {
    u8 pad_0x0[0xa0];
    UnkResPathVec files;  // 0xa0
};

inline const StringPoolEntry* CountedString(const CFilePathStrId& id) {
    ++id.data->reads;
    return id.data;
}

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

inline void CopyFiles(UnkResPathVec* out, const UnkAreaList_lee8838* area) {
    Clear(out);
    if (area)
        fn_71000d0958(out, &area->files);
}

inline CFilePathStrId* Find(const UnkResPathVec& v, const CFilePathStrId& id) {
    for (u64 i = 0; i < v.count; ++i)
        if (v.data[i] == id)
            return &v.data[i];
    return &v.data[v.count];
}

inline void Append(UnkResPathVec* v, const CFilePathStrId& id) {
    u32 n = v->count;
    u32 c = v->capacity;
    if (c <= n && v->step != 0)
        c = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    fn_7100018450(v, c);
    new (&v->data[v->count]) CFilePathStrId(id);
    ++v->count;
}

inline bool IsTablePath(const CFilePathStrId& id) {
    const StringPoolEntry* table = CountedString(GameManagerIdTable().field_0x5f8);
    CountedString(id);
    return CountedString(id)->Key() == table->Key();
}

void fn_7100ee8838(CSubAreaManager* self, void* cur_area, void* prev_area, UnkIdList* load, UnkIdList* unload,
                   bool all) {
    const UnkAreaList_lee8838* cur = static_cast<const UnkAreaList_lee8838*>(cur_area);
    const UnkAreaList_lee8838* prev = static_cast<const UnkAreaList_lee8838*>(prev_area);
    UnkResPathVec* loadPaths = reinterpret_cast<UnkResPathVec*>(load);
    UnkResPathVec* unloadPaths = reinterpret_cast<UnkResPathVec*>(unload);
    Clear(loadPaths);
    Clear(unloadPaths);

    UnkResPathVec curFiles(0xf);
    CopyFiles(&curFiles, cur);
    UnkResPathVec prevFiles(0xf);
    CopyFiles(&prevFiles, prev);

    if (all) {
        fn_71000d0958(loadPaths, &curFiles);
        fn_71000d0958(unloadPaths, &prevFiles);
    } else {
        for (CFilePathStrId* it = prevFiles.data; it != prevFiles.data + prevFiles.count; ++it) {
            if (IsTablePath(*it))
                continue;
            if (Find(curFiles, *it) == &curFiles.data[curFiles.count])
                Append(unloadPaths, *it);
        }
        for (CFilePathStrId* it = curFiles.data; it != curFiles.data + curFiles.count; ++it) {
            if (IsTablePath(*it))
                continue;
            if (Find(prevFiles, *it) == &prevFiles.data[prevFiles.count])
                Append(loadPaths, *it);
        }
    }

    Release(&prevFiles);
    Release(&curFiles);
}
