// CMultiModelUpdaterComponent's unit (tools/tu_map.py unit 1426): builds a model map value from
// a name, a file path and a counted resource; its last word starts at zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkModelValue_7100938ba0.h"
#include "types.h"

#include <new>

using base::global::CFilePathStrId;
using base::global::CStrId;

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
    UnkModelValue_7100938ba0* model = reinterpret_cast<UnkModelValue_7100938ba0*>(self);
    InitEmptyStrId(&model->field_0x0);
    InitEmptyPath(&model->field_0x8);
    new (&model->field_0x10) UnkRef_7100938ba0();
    model->field_0x0 = *name;
    model->field_0x8 = CFilePathStrId(*path);
    model->field_0x10.Set(resource);
    model->field_0x18 = 0;
}
