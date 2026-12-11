// CAnimationSkeletonTransformer: visits a bone found by the key of its name, then recurses into its
// children. Names and layouts are placeholders.
#include "game/UnkNamedNode.h"
#include "game/UnkTU212.h"
#include "game/UnkTU23.h"
#include "types.h"

// The skeleton's bones (named tree nodes) by the key (CRC-64) of their names.
struct UnkBoneTable_l005c98 {
    u8 pad_0x0[8];
    UnkNamedNode* bones;  // 0x8
    u64* keys;            // 0x10
    u32 count;            // 0x18

    UnkNamedNode* End() { return bones + count; }
    UnkNamedNode* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &bones[i];
        return End();
    }
    UnkNamedNode* FindBone(u64 key) {
        UnkNamedNode* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkSkeleton_l005c98 {
    u8 pad_0x0[0x80];
    UnkBoneTable_l005c98* table;  // 0x80
};

struct UnkTransformer_l005c98 {
    u8 pad_0x0[0x18];
    UnkSkeleton_l005c98* skeleton;  // 0x18
    u8 pad_0x20[8];
    u8 field_0x28[8];
};

void fn_7100005c98(UnkTransformer_l005c98* self, u64 key);

void fn_7100005c98(UnkTransformer_l005c98* self, u64 key) {
    UnkBoneTable_l005c98* table = self->skeleton->table;
    UnkNamedNode* bone = table->FindBone(key);
    if (!bone)
        return;
    fn_71000152b8(&self->field_0x28, key);
    u32 n = bone->children.count;
    for (u32 i = 0; i < n; ++i)
        fn_7100005c98(self, fn_7100195304(bone, i)->name.data->Key());
}
