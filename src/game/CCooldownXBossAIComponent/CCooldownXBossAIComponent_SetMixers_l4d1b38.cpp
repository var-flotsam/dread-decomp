// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): finds the four mixer nodes of the owner's anim
// tree by name and turns each one that is a layer node fully on or off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/animtree/CLayerNode.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkLayerNode;

// The mixers' names.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726d8718[];
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726d8720[];
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726d8728[];
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726d8730[];

struct UnkMixerNodeMap_l4d1b38 {
    u8 pad_0x0[0x78];
    ReflectedObject** values;  // 0x78
    CStrId* keys;              // 0x80
    u32 count;                 // 0x88

};

static inline ReflectedObject** Find_l4d1b38(UnkMixerNodeMap_l4d1b38* map, const CStrId* key) {
    for (u64 i = 0; i != map->count; ++i) {
        if (map->keys[i].data == key->data)
            return &map->values[i];
    }
    return map->values + map->count;
}

struct UnkMixerAnimation_l4d1b38 {
    u8 pad_0x0[0x40];
    UnkMixerNodeMap_l4d1b38* nodes;  // 0x40
};

struct UnkMixerOwner_l4d1b38 {
    u8 pad_0x0[0x220];
    UnkMixerAnimation_l4d1b38* animation;  // 0x220
};

struct UnkMixerAI_l4d1b38 {
    u8 pad_0x0[0x30];
    UnkMixerOwner_l4d1b38* owner;  // 0x30
};

// The anim-tree node of that name, or null.
static inline ReflectedObject* FindNode_l4d1b38(UnkMixerAnimation_l4d1b38* animation, const CStrId* name) {
    UnkMixerNodeMap_l4d1b38* nodes = animation->nodes;
    ReflectedObject** it = Find_l4d1b38(nodes, name);
    if (it == nodes->values + nodes->count)
        return nullptr;
    ReflectedObject* node = *it;
    if (node && !fn_710009d50c(node->refl_GetDynamicClass(), fn_71002df4ec()))
        node = nullptr;
    return node;
}

static inline void SetLayer_l4d1b38(ReflectedObject* node, bool on) {
    if (node && fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4()))
        fn_71002e465c(reinterpret_cast<UnkLayerNode*>(node), on ? 1.0f : 0.0f);
}

void fn_71004d1b38(UnkCooldownXMsgAI_ovb0088* component, bool on) {
    UnkMixerAnimation_l4d1b38* animation = reinterpret_cast<UnkMixerAI_l4d1b38*>(component)->owner->animation;
    if (!animation)
        return;
    ReflectedObject* first = FindNode_l4d1b38(animation, g_unk_71726d8718);
    ReflectedObject* second = FindNode_l4d1b38(animation, g_unk_71726d8720);
    ReflectedObject* third = FindNode_l4d1b38(animation, g_unk_71726d8728);
    ReflectedObject* fourth = FindNode_l4d1b38(animation, g_unk_71726d8730);
    SetLayer_l4d1b38(first, on);
    SetLayer_l4d1b38(second, on);
    SetLayer_l4d1b38(third, on);
    SetLayer_l4d1b38(fourth, on);
}
