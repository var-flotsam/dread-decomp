// CMultiModelUpdaterComponent's unit (tools/tu_map.py unit 1426): builds a model map value from
// a name, a file path and a counted resource; its last word starts at zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkModelValue_b0119.h"
#include "types.h"

#include <new>

using base::global::CFilePathStrId;
using base::global::CStrId;

// A counted reference to the loaded resource (as UnkResRef, base/UnkResKey.h).
struct UnkModelResRef_l938ba0 {
    base::core::CAsset* ptr;

    UnkModelResRef_l938ba0() : ptr(nullptr) {}
    void Set(base::core::CAsset* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
};

struct UnkModel_l938ba0 {
    CStrId name;
    CFilePathStrId path;
    UnkModelResRef_l938ba0 resource;
    u64 field_0x18;
};
static_assert(sizeof(UnkModel_l938ba0) == sizeof(UnkModelValue_b0119), "model value size");

// An empty string id: the default constructor, inlined.
static inline void InitEmptyStrId(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

static inline void InitEmptyPath(CFilePathStrId* id) {
    id->data = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    id->data = &g_file_path_pool->empty;
}

void fn_7100938ba0(UnkModelValue_b0119* self, const CStrId* name, const CFilePathStrId* path,
                   base::core::CAsset* resource) {
    UnkModel_l938ba0* model = reinterpret_cast<UnkModel_l938ba0*>(self);
    InitEmptyStrId(&model->name);
    InitEmptyPath(&model->path);
    new (&model->resource) UnkModelResRef_l938ba0();
    model->name = *name;
    model->path = CFilePathStrId(*path);
    model->resource.Set(resource);
    model->field_0x18 = 0;
}
