// CMultiModelUpdaterComponent's unit (tools/tu_map.py unit 1426): the destructor. Every model in the map
// (entries of 0x20 at +0x1e8, string-id keys at +0x1f0, count at +0x1f8) that has an object is taken out of
// the render manager's layer 0, the map is cleared, then the members go last to first (the current name
// at +0x210, the map) and the model updater base (fn_7101170f9c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CMultiModelUpdaterComponent.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101a83e58[];  // CMultiModelUpdaterComponent's vtable

struct UnkModelUpdater_l170f9c;
void fn_7101170f9c(UnkModelUpdater_l170f9c* self);

// The object a model shows: its render item at +0x8.
struct UnkModelObject_l9380dc {
    void* field_0x0;
    u8 item[0x8];  // 0x8
};

struct UnkModelEntry_l9380dc {
    base::core::CAssetLink resource;
    UnkModelObject_l9380dc* object;  // 0x18
};
static_assert(sizeof(UnkModelEntry_l9380dc) == 0x20, "layout");

using UnkModelMap_l9380dc = base::global::CRntSmallDictionary<CStrId, UnkModelEntry_l9380dc>;

struct UnkMultiModelUpdater_l9380dc {
    void** vtable;
    u8 pad_0x8[0x1e0];
    UnkModelMap_l9380dc models;  // 0x1e8
    CStrId name;                 // 0x210
};
static_assert(__builtin_offsetof(UnkMultiModelUpdater_l9380dc, name) == 0x210, "layout");

// Destroys the names, then the models, keeping the arrays.
static inline void ClearModels(UnkModelMap_l9380dc& models) {
    if (models.keys) {
        for (u64 i = 0; i < models.count; ++i)
            models.keys[i].Reset();
    }
    if (models.values) {
        for (u64 i = 0; i < models.count; ++i)
            fn_7100938dec(&models.values[i].resource);
    }
    models.count = 0;
}

void fn_71009380dc(UnkMultiModelUpdater_l9380dc* self) {
    self->vtable = &g_unk_7101a83e58[2];
    UnkModelMap_l9380dc& models = self->models;
    UnkModelEntry_l9380dc* entry = models.values;
    UnkModelEntry_l9380dc* end = models.End();
    while (entry != end) {
        if (UnkModelObject_l9380dc* object = (entry++)->object)
            fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(object->item), 0);
    }
    ClearModels(models);

    self->name.Reset();
    ClearModels(models);
    if (models.keys)
        models.allocator->Free(models.keys);
    if (models.values)
        models.allocator->Free(models.values);
    fn_7101170f9c(reinterpret_cast<UnkModelUpdater_l170f9c*>(self));
}
