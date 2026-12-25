// base::animation::CAnimationSkeletonTransformer's unit: its constructor (fn_7100005a88, the base
// part of CAnimationBlendSkeletonTransformer's, src/base/animation/
// CAnimationBlendSkeletonTransformer/UnkBlendTransformerCtor.cpp) and the reflected class's
// helpers (src/reflection/base_animation_CAnimationSkeletonTransformer.cpp): construct in place
// (slot 0x28, byte-identical to the constructor), copy-construct (slots 0x30 and 0x38, the same
// code) and copy-assign (slots 0x48 and 0x50, the same code). The object holds a shared pointer,
// plain fields copied as one block, and a member at 0x28 built, copied and assigned out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <memory>
#include <new>

#include "base/animation/UnkSkeletonTransformer_b49a1.h"
#include "types.h"

// Signature as UnkBlendTransformerCtor.cpp declares it.
void fn_7100005a88(void* self) { new (self) UnkSkeletonTransformer_b49a1(); }

void fn_7100005f8c(void* self) { new (self) UnkSkeletonTransformer_b49a1(); }

void fn_7100005fb4(void* dst, const void* src) {
    new (dst) UnkSkeletonTransformer_b49a1(*static_cast<const UnkSkeletonTransformer_b49a1*>(src));
}

void fn_710000600c(void* dst, const void* src) {
    new (dst) UnkSkeletonTransformer_b49a1(*static_cast<const UnkSkeletonTransformer_b49a1*>(src));
}

void* fn_7100006070(void* dst, const void* src) {
    return &(*static_cast<UnkSkeletonTransformer_b49a1*>(dst) = *static_cast<const UnkSkeletonTransformer_b49a1*>(src));
}

void* fn_7100006118(void* dst, const void* src) {
    return &(*static_cast<UnkSkeletonTransformer_b49a1*>(dst) = *static_cast<const UnkSkeletonTransformer_b49a1*>(src));
}
