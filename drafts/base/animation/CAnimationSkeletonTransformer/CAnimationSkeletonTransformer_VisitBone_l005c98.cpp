// CAnimationSkeletonTransformer: visits a bone found by key, then recurses into its children.
// Names and layouts are placeholders.
#include "types.h"

struct UnkBoneNode_l005c98;

struct UnkBoneChildData_l005c98 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkBoneChild_l005c98 {
    u8 pad_0x0[0x68];
    UnkBoneChildData_l005c98* data;
};

struct UnkBone_l005c98 {
    u8 pad_0x0[0x78];
    u32 childCount;  // 0x78
    u8 pad_0x7c[0x1c];
};

struct UnkBoneTable_l005c98 {
    u8 pad_0x0[8];
    UnkBone_l005c98* bones;  // 0x8
    u64* keys;               // 0x10
    u32 count;               // 0x18

    UnkBone_l005c98* End() { return bones + count; }
    UnkBone_l005c98* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &bones[i];
        return End();
    }
    UnkBone_l005c98* FindBone(u64 key) {
        UnkBone_l005c98* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkSkeleton_l005c98 {
    u8 pad_0x0[0x80];
    UnkBoneTable_l005c98* table;  // 0x80
};

struct UnkTransformerOwner_l005c98 {
    u8 pad_0x0[0x18];
    UnkSkeleton_l005c98* skeleton;  // 0x18
};

struct UnkTransformer_l005c98 {
    u8 pad_0x0[0x18];
    UnkSkeleton_l005c98* skeleton;  // 0x18
    u8 pad_0x20[8];
    u8 field_0x28[8];
};

void fn_71000152b8(void* p);
UnkBoneChild_l005c98* fn_7100195304(UnkBone_l005c98* bone, u32 index);
void fn_7100005c98(UnkTransformer_l005c98* self, u64 key);

void fn_7100005c98(UnkTransformer_l005c98* self, u64 key) {
    UnkBoneTable_l005c98* table = self->skeleton->table;
    UnkBone_l005c98* bone = table->FindBone(key);
    if (!bone)
        return;
    fn_71000152b8(&self->field_0x28);
    u32 n = bone->childCount;
    for (u32 i = 0; i < n; ++i)
        fn_7100005c98(self, fn_7100195304(bone, i)->data->key);
}
