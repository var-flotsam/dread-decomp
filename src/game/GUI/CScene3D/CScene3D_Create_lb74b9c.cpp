// GUI::CScene3D's unit: the render pool's creator for tagged scene objects named `id` and loaded from a file
// path; one that fails to load is destroyed and freed, the rest are added to the pool's chained hash map and
// returned (also through `out`).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU123.h"
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/UnkPooledStrId.h"
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"

struct UnkTaggedObject123;
struct UnkTaggedObject;

void fn_710014297c(UnkTaggedObject123* self, const base::global::CStrId* name);
bool fn_7100b74ce0(UnkResHolder2* self, const base::global::CFilePathStrId& path);

// The allocator the map takes its nodes from (only the slot at 0x40 is used here).
struct UnkSceneAllocator_lb74b9c {
    virtual void vf_0x0() = 0;
    virtual void vf_0x8() = 0;
    virtual void vf_0x10() = 0;
    virtual void vf_0x18() = 0;
    virtual void vf_0x20() = 0;
    virtual void vf_0x28() = 0;
    virtual void vf_0x30() = 0;
    virtual void vf_0x38() = 0;
    virtual void* vf_0x40(u64 size, u64 align, u32 flags) = 0;
};

struct UnkSceneMapNode_lb74b9c {
    UnkTaggedObject123* field_0x0;  // 0x0
    UnkTaggedObject123* field_0x8;  // 0x8
    UnkSceneMapNode_lb74b9c* field_0x10;  // 0x10
    UnkSceneMapNode_lb74b9c* field_0x18;  // 0x18
    UnkSceneMapNode_lb74b9c* field_0x20;  // 0x20
};

struct UnkSceneMap_lb74b9c {
    UnkSceneAllocator_lb74b9c* field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    UnkSceneMapNode_lb74b9c** field_0x10;  // 0x10
    u32 field_0x18;  // 0x18
    u32 field_0x1c;  // 0x1c
    u8 pad_0x20[0x18];
    UnkSceneMapNode_lb74b9c* field_0x38;  // 0x38
    UnkSceneMapNode_lb74b9c* field_0x40;  // 0x40
};

UnkSceneNode* fn_7100b74b9c(UnkRenderPool* pool, void* name, UnkSceneNode** out, const base::global::CStrId* id) {
    UnkSceneMap_lb74b9c* self = reinterpret_cast<UnkSceneMap_lb74b9c*>(pool);
    const base::global::CFilePathStrId& path = *static_cast<const base::global::CFilePathStrId*>(name);
    UnkTaggedObject123* result = nullptr;
    UnkTaggedObject123* obj = static_cast<UnkTaggedObject123*>(AllocateObject(0xe8, 0x38));
    fn_710014297c(obj, id);
    if (obj) {
        if (path.data != &g_file_path_pool->empty) {
            if (!fn_7100b74ce0(reinterpret_cast<UnkResHolder2*>(obj), path)) {
                fn_71001429bc(reinterpret_cast<UnkTaggedObject*>(obj));
                fn_7100083c00(obj);
                return nullptr;
            }
        }

        // The object is kept in the map under its own address.
        UnkSceneMapNode_lb74b9c** bucket =
            self->field_0x18 ? static_cast<u32>(reinterpret_cast<u64>(obj)) % self->field_0x1c + self->field_0x10 : nullptr;
        UnkSceneMapNode_lb74b9c* old = *bucket;
        UnkSceneMapNode_lb74b9c* node =
            static_cast<UnkSceneMapNode_lb74b9c*>(self->field_0x0->vf_0x40(0x28, 8, self->field_0x8));
        if (node) {
            node->field_0x0 = obj;
            node->field_0x8 = obj;
            node->field_0x10 = nullptr;
            node->field_0x18 = nullptr;
            node->field_0x20 = nullptr;
        }
        node->field_0x20 = old;
        *bucket = node;
        if (!self->field_0x40) {
            self->field_0x40 = node;
        } else if (self->field_0x38) {
            node->field_0x18 = self->field_0x38;
            self->field_0x38->field_0x10 = node;
        }
        self->field_0x38 = node;
        ++self->field_0xc;
        result = obj;
    }
    if (out)
        *out = reinterpret_cast<UnkSceneNode*>(obj);
    return reinterpret_cast<UnkSceneNode*>(result);
}
