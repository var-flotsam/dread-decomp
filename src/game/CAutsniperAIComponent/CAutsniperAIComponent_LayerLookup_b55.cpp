// CAutsniperAIComponent's unit (fn_71003db2c4 and its copy fn_71003db3cc): looks up an anim-tree node by a fixed key in a flat map (parallel
// key and value arrays) and, when it is a CLayerNode, forwards the value to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsniperAIComponent.h"
#include "game/UnkAnimTreeNodeMap.h"
#include "game/animtree/CLayerNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkLayerNode;

struct UnkTreeB55 {
    u8 pad_0x0[0x40];
    UnkAnimTreeNodeMap* map;  // 0x40
};

struct UnkOwnerB55 {
    u8 pad_0x0[0x220];
    UnkTreeB55* tree;  // 0x220
};

struct UnkSelfB55 {
    u8 pad_0x0[0x30];
    UnkOwnerB55* owner;  // 0x30
};

static inline void ForwardToLayer(UnkSelfB55* self, f32 value) {
    UnkTreeB55* tree = self->owner->tree;
    if (tree == nullptr) {
        return;
    }
    UnkAnimTreeNodeMap* map = tree->map;
    ReflectedObject** it = map->Find(g_unk_71726bfcb0);
    if (it == map->values + map->count) {
        return;
    }
    ReflectedObject* node = *it;
    if (node == nullptr) {
        return;
    }
    if (!fn_710009d50c(node->refl_GetDynamicClass(), fn_71002df4ec())) {
        return;
    }
    if (!fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4())) {
        return;
    }
    fn_71002e465c(reinterpret_cast<UnkLayerNode*>(node), value);
}

void fn_71003db2c4(UnkSelfB55* self, f32 value) {
    ForwardToLayer(self, value);
}

// Identical copy of fn_71003db2c4.
void fn_71003db3cc(UnkSelfB55* self, f32 value) {
    ForwardToLayer(self, value);
}
