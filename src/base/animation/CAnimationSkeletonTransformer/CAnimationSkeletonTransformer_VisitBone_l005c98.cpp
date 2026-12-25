// CAnimationSkeletonTransformer: visits a bone found by the key of its name, then recurses into its
// children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/UnkSkeletonTransformer_b49a1.h"
#include "game/UnkNamedNode.h"
#include "game/UnkNamedNodeMap.h"
#include "game/UnkTU212.h"
#include "game/UnkTU23.h"
#include "types.h"

void fn_7100005c98(UnkSkeletonTransformer_b49a1* self, u64 key);

void fn_7100005c98(UnkSkeletonTransformer_b49a1* self, u64 key) {
    UnkNamedNode* bone = self->skeleton->nodes->Get(key);
    if (!bone)
        return;
    fn_71000152b8(&self->member_0x28, key);
    u32 n = bone->children.count;
    for (u32 i = 0; i < n; ++i)
        fn_7100005c98(self, fn_7100195304(bone, i)->name.data->Key());
}
