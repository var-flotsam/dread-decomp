// Unit 2739 (tools/tu_map.py), the effect cache: gets a switch model effect for a path, from the model
// manager's pool for it or else newly created in the render pool and put on a layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkPooledFxCache.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSwitchModel_ovb0192 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    UnkSceneNode node;
};
UnkSceneNode* fn_71011ab2c0(UnkRenderPool* pool, CFilePathStrId* path, UnkSwitchModel_ovb0192** out, CStrId* id);

void* fn_71011a9c98(void* self, const void* path_arg, u32 layer, u32 request) {
    CFilePathStrId* path = static_cast<CFilePathStrId*>(const_cast<void*>(path_arg));
    UnkPooledFxCache* cache = static_cast<UnkPooledFxCache*>(self);
    UnkPooledFx* fx = nullptr;
    // An effect that goes on a layer of its own is never a pooled one.
    if (layer == 0 && request != UnkFxRequest_New) {
        if (UnkFxPoolNode* node = cache->FindPool(path->data)) {
            if (request == UnkFxRequest_FreeOrNew) {
                fx = UnkPooledFx_AcquireFree(node->pool);
            } else {
                fx = UnkPooledFx_AcquireAny(node->pool);
                // Take it out of the in-use list.
                UnkFxInUseNode* entry = cache->in_use.head;
                while (entry) {
                    if (entry->value == fx) {
                        cache->in_use.Erase(entry);
                        entry = nullptr;
                    } else {
                        entry = entry->next;
                    }
                }
            }
        }
    }
    void* result = fx;
    if (fx) {
        fx->Reset();
    } else if (request != UnkFxRequest_PooledOnly) {
        UnkRenderManager* render = g_unk_7101d47300;
        UnkSwitchModel_ovb0192* model = nullptr;
        fn_71011ab2c0(render->field_0x218, path, &model, &g_empty_str_id);
        fn_7100219ae0(render, model ? &model->node : nullptr, layer);
        result = model;
    }
    return result;
}
