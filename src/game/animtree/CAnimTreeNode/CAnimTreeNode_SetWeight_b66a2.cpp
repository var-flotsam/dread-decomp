// animtree::CAnimTreeNode unit (tools/tu_map.py, the name from reflection): stores a value at +0x60 of
// the child at `index`, then refreshes it (fn_71002df91c) when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/animtree/CAnimTreeNode.h"
#include "types.h"

struct UnkAnimTreeChild_b66a2 {
    u8 pad_0x0[0x60];
    f32 weight;
};

struct UnkAnimTreeNodeView_b66a2 {
    u8 pad_0x0[0x38];
    UnkAnimTreeChild_b66a2** children;
};

void CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive(UnkAnimTreeChild_b66a2* child, bool flag);

void fn_71002dfaf0(UnkLayerNode* node, u32 index, f32 weight, bool refresh) {
    UnkAnimTreeChild_b66a2* child = reinterpret_cast<UnkAnimTreeNodeView_b66a2*>(node)->children[index];
    child->weight = weight;
    if (refresh) {
        CAnimTreeNode_RecomputeGlobalWeightOptionallyRecursive(child, true);
    }
}
