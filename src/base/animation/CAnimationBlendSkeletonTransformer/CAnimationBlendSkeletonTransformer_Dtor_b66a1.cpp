// base::animation::CAnimationBlendSkeletonTransformer's unit: the destructor and the deleting
// destructor (the layout of UnkBlendTransformerCtor.cpp): the vtable, the shared pointer at 0xd0,
// the two members at 0x98 and 0x60 (destroyed out of line by fn_7100014e88), then the base part
// (fn_7100005ab0, CAnimationSkeletonTransformer_Dtor_b66a1.cpp); also the shared pointer's setter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>

#include "base/animation/UnkBlock_7100014e88.h"
#include "base/global/CRntVector.h"
#include "base/animation/CAnimationBlendSkeletonTransformer.h"
#include "types.h"

void fn_7100005ab0(void* self);

struct UnkBlendTransformerBase_b66a1 {
    char* vtable;
    u8 base[0x58];

    ~UnkBlendTransformerBase_b66a1() { fn_7100005ab0(this); }
};

struct UnkBlendTransformer_b66a1 : UnkBlendTransformerBase_b66a1 {
    UnkBlock_7100014e88 member_0x60;
    UnkBlock_7100014e88 member_0x98;
    std::shared_ptr<void> shared;  // 0xd0
    u64 field_0xe0;
    u64 field_0xe8;
    u64 field_0xf0;
    u64 field_0xf8;
    u8 field_0x100;

    ~UnkBlendTransformer_b66a1() { vtable = g_unk_7101a19018 + 0x10; }
};

void fn_7100003800(UnkBlendTransformer_b66a1* self) { self->~UnkBlendTransformer_b66a1(); }

// The deleting destructor: the same, then the game's operator delete.
void CAnimationBlendSkeletonTransformer_DestroyAndDelete(UnkBlendTransformer_b66a1* self) {
    self->~UnkBlendTransformer_b66a1();
    fn_7100083c00(self);
}

// Sets the shared pointer at 0xd0.
void fn_7100003a40(UnkBlendTransformer_b66a1* self, const std::shared_ptr<void>& shared) { self->shared = shared; }
