// Unit 143: the bone filter looks a bone up by the key of its name and recurses over its children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/UnkSkeletonTransformerMember_b49a1.h"
#include "game/UnkNamedNode.h"
#include "game/UnkNamedNodeMap.h"
#include "game/UnkTU143.h"
#include "game/UnkTU212.h"
#include "game/UnkTU23.h"
#include "types.h"

struct UnkBase_l14a934 {
    u8 pad_0x0[8];
};

struct UnkSecond_l14a934 {
    u8 pad_0x0[8];
};

// Derived object whose second base is what the filter refers to.
struct UnkMid_l14a934 : UnkBase_l14a934, UnkSecond_l14a934 {
    u8 pad_0x10[0x60];
    UnkNamedNodeMapOwner* skeleton;  // 0x70
};

// The bone filter animtree::CBoneFilterNode hands its bone names to (fn_71002e220c: the included ones
// through fn_710014a92c, the excluded ones through fn_710014a934). src/game_s1/fn_710014a86c.cpp's
// UnkArrayHolder_710014a86c is the same class as its destructor sees it, with the word at +0x8 as an
// integer and the member at +0x38 as bytes.
struct UnkBoneFilter_ovb0126 {
    u8 pad_0x0[8];
    UnkSecond_l14a934* mid;  // 0x8
    u8 pad_0x10[0x28];
    UnkSkeletonTransformerMember_b49a1 member_0x38;
};

void fn_710014a934(UnkBoneFilter_ovb0126* self, u64 key) {
    UnkMid_l14a934* mid = static_cast<UnkMid_l14a934*>(self->mid);
    UnkNamedNode* bone = mid->skeleton->nodes->Get(key);
    if (!bone)
        return;
    fn_71000152b8(&self->member_0x38, key);
    u32 n = bone->children.count;
    for (u32 i = 0; i != n; ++i)
        fn_710014a934(self, fn_7100195304(bone, i)->name.data->Key());
}
