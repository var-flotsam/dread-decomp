// base::animation::CBlendSpaceResource (name from reflection,
// src/reflection/base_animation_CBlendSpaceResource.cpp): the copy assignment its descriptor points
// at, and that of an iterator value over the same members (0x18 bytes: a word, a file-path id and a
// counted resource reference). The member types have external
// linkage: in an anonymous namespace the path id's loads come out in the other order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/animation/UnkBlendTarget_710000e1b8.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "types.h"

namespace {

struct CBlendSpaceResourceValue {
    u64 field_0x0;
    UnkFilePathId_710000e1b8 field_0x8;
    UnkSpawnDefRef_b52 field_0x10;

    CBlendSpaceResourceValue& operator=(const CBlendSpaceResourceValue& other) {
        if (this != &other) {
            field_0x0 = other.field_0x0;
            field_0x8 = other.field_0x8;
            field_0x10 = other.field_0x10;
        }
        return *this;
    }
};
}  // namespace

void* fn_710000f598(void* dst, const void* src) {
    return &(*static_cast<CBlendSpaceResourceValue*>(dst) = *static_cast<const CBlendSpaceResourceValue*>(src));
}

// The copy assignment of the iterator value (base/UnkCollectionIter.h, u32 index) over the same members as an
// element of a reflected collection (UnkBlendTarget_710000e1b8, assigned member by member, no self check).
void* fn_710000d7c4(void* dst, const void* src) {
    using V = base::UnkIterValue<UnkBlendTarget_710000e1b8, u32>;
    return &(*static_cast<V*>(dst) = *static_cast<const V*>(src));
}
