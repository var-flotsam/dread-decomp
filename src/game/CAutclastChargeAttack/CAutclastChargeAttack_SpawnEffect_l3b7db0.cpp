// CAutclastChargeAttack's unit: gets a switch object effect for a path, from the model manager's pool for
// it or else newly created in the render pool and put on a layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CAbilitySonar.h"
#include "game/UnkPooledFxCache.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSwitchObject.h"
#include "types.h"

struct UnkFxObject_ovb0041;
struct UnkModelManager;

UnkFxObject_ovb0041* fn_71003b7db0(UnkModelManager* self, const void* path_arg, u32 layer, u32 request) {
    const base::global::CFilePathStrId* path = static_cast<const base::global::CFilePathStrId*>(path_arg);
    UnkPooledFxCache* cache = reinterpret_cast<UnkPooledFxCache*>(self);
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
        UnkSwitchObject* object = nullptr;
        fn_7100339d48(render->field_0x218, path, &object, &g_empty_str_id);
        fn_7100219ae0(render, object ? &object->field_0x8 : nullptr, layer);
        result = object;
    }
    return static_cast<UnkFxObject_ovb0041*>(result);
}
