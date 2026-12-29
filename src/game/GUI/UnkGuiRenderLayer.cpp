// Unit 2754 of tools/tu_map.py (0x71011f5abc-0x71011f6044, no reflected class): a GUI object's
// render layer, an id (+0x0), a layer number (+0x8) and the item placed on it (+0x18, attached while
// +0x20 is set). Holds its release (fn_71011f5eb4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkItemBase_71011a91c4.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"

struct UnkGuiRenderLayerItem {
    u8 pad_0x0[0x8];
    UnkItemBase_71011a91c4 field_0x8;
};

struct UnkGuiRenderLayer {
    base::global::StringPoolEntry* id;
    u32 layer;
    u8 pad_0xc[0xc];
    UnkGuiRenderLayerItem* item;  // 0x18: its +0x8 is handed to the render manager
    bool attached;          // 0x20
};

// Takes the item off the layer (when it was attached), drops the layer and releases the id.
void fn_71011f5eb4(UnkGuiRenderLayer* self) {
    if (self->item) {
        if (self->attached)
            fn_71002199d8(g_unk_7101d47300, &self->item->field_0x8, self->layer);
        self->item = nullptr;
    }
    fn_7100219804(g_unk_7101d47300, self->layer);
    if (base::global::StringPool* pool = g_string_pool) {
        if (self->id && self->id != &pool->empty) {
            --self->id->ref_count;
            if (self->id->ref_count == 0) {
                StringPool_Release(pool, self->id);
                pool = g_string_pool;
            }
        }
        self->id = &pool->empty;
    }
}
