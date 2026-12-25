// CHyperBeamGun's unit: gets a model effect for a path, from the model manager's pool for it or else newly
// created in the render pool and put on a layer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkPooledFxCache.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkSonarModel_ovb0085 {
    void** vtable;
    UnkSceneNode node;  // 0x8
    u8 pad_0x20[0x110];
    void* field_0x130;

    void vf_0x40(bool on) { reinterpret_cast<void (*)(UnkSonarModel_ovb0085*, bool)>(vtable[0x40 / 8])(this, on); }
    void vf_0x90(bool on) { reinterpret_cast<void (*)(UnkSonarModel_ovb0085*, bool)>(vtable[0x90 / 8])(this, on); }
};
static_assert(__builtin_offsetof(UnkSonarModel_ovb0085, field_0x130) == 0x130, "layout");
void* fn_7100339900(UnkRenderPool* pool, const CFilePathStrId* path, UnkSonarModel_ovb0085** out,
                    const CStrId* name);

void* fn_7100846678(void* self, const void* path_arg, u32 layer, u32 request) {
    const CFilePathStrId* path = static_cast<const CFilePathStrId*>(path_arg);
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
        UnkSonarModel_ovb0085* model = nullptr;
        fn_7100339900(render->field_0x218, path, &model, &g_empty_str_id);
        fn_7100219ae0(render, model ? &model->node : nullptr, layer);
        result = model;
    }
    return result;
}
