// msapi::material::SAlpha's unit (tools/tu_map.py unit 229): resolves a pass's stages: loads the texture of
// each stage whose path has the texture extension, and gives the other stages their place in the material's
// list of ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/UnkCloneRecords.h"
#include "base/UnkResKey.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU239.h"
#include "game/msapi/material/SAlpha.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkGraphicsSystem;

bool CRntString_EndsWith(const base::global::CRntString* self, const char* suffix);
void* fn_71001d086c(UnkGraphicsSystem* self, const CStrId* key);

struct UnkStage_l1a836c {
    u8 pad_0x0[0x28];
    CFilePathStrId path;  // 0x28
    u8 pad_0x30[0x48];
    u64 value;          // 0x78: the texture's address, or the place in the material's ids (from 1)
    UnkResRef texture;  // 0x80
};
static_assert(sizeof(UnkStage_l1a836c) == 0x88, "UnkStage_l1a836c layout");

struct UnkStages_l1a836c {
    UnkStage_l1a836c* data;
    u32 count;
};

struct UnkAlpha_l1a836c {
    u8 pad_0x0[0x3a8];
    base::UnkStrIdVec ids;  // 0x3a8
};

// UnkResRef's assignment with the other pointer read first.
static inline void Assign(UnkResRef* self, const UnkResRef& other) {
    base::core::CAsset* p = other.ptr;
    if (self->ptr != p) {
        if (p)
            ++p->ref_count;
        base::core::CAsset* old = self->ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(old);
        self->ptr = p;
    }
}

// Appends an id, moving it in: the moved-from id is left holding the empty id.
inline void AppendMoved(base::UnkStrIdVec* ids, CStrId& id) {
    u32 n = ids->count;
    u32 c = ids->capacity;
    if (c <= n && ids->step != 0)
        c = (n / ids->step + 1) * ids->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    ids->Reserve(c);
    CStrId::MoveConstruct(&ids->data[ids->count], id);
    ++ids->count;
}

void fn_71001a836c(UnkMaterial* material, base::global::CRntVector<u64>* list) {
    UnkAlpha_l1a836c* self = reinterpret_cast<UnkAlpha_l1a836c*>(material);
    UnkStages_l1a836c* stages = reinterpret_cast<UnkStages_l1a836c*>(list);
    UnkResRegistry* registry = g_unk_7101d472f8;
    for (UnkStage_l1a836c* stage = stages->data; stage != stages->data + stages->count; ++stage) {
        if (stage->texture.ptr || stage->value || stage->path.data == &g_file_path_pool->empty)
            continue;
        ++stage->path.data->reads;
        if (CRntString_EndsWith(&stage->path.data->string, g_unk_716e4540f8.extensions.data[0].Text())) {
            UnkResKey key(g_unk_716e4540f8.name, stage->path);
            UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
            if (found.type.data != &g_string_pool->empty && found.path.data != &g_file_path_pool->empty) {
                Assign(&stage->texture, fn_71000ead80(registry, &found, 0x35, nullptr));
                if (stage->texture.ptr)
                    stage->value = reinterpret_cast<u64>(
                        fn_71001b363c(reinterpret_cast<UnkCountedObject259*>(stage->texture.ptr)));
            }
        } else {
            {
                ++stage->path.data->reads;
                CStrId id(stage->path.data->string, true);
                AppendMoved(&self->ids, id);
            }
            const u32 place = self->ids.count;
            stage->value = place;
            if (place == 0) {
                static CStrId s_error("ERROR", true);
                stage->value = reinterpret_cast<u64>(
                    fn_71001d086c(reinterpret_cast<UnkGraphicsSystem*>(g_unk_710b372a98), &s_error));
            }
        }
    }
}
