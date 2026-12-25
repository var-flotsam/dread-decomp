// Unit 2702 (CAIComponent's neighbourhood): an AI's bounding box around its owner: the owner's position
// (moved to the bone the bounding-box track names), grown to the owner's half extents plus 100 units,
// then handed to the owner's bounds listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassReferenceBoneToCreateBoundingBoxTrack.h"
#include "types.h"

struct UnkBox_l1061d0 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

inline base::math::CVector3D UnkMin_l1061d0(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return base::math::CVector3D{a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z};
}

inline base::math::CVector3D UnkMax_l1061d0(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return base::math::CVector3D{a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z};
}

struct UnkBoundsListener_l1061d0;
struct UnkBoundsListenerVtbl_l1061d0 {
    void* pad_0x0[26];
    void (*vf_0xd0)(UnkBoundsListener_l1061d0* self, UnkBox_l1061d0* box);
};
struct UnkBoundsListener_l1061d0 {
    UnkBoundsListenerVtbl_l1061d0* vtable;
};

struct UnkBoundsLink_l1061d0 {
    u8 pad_0x0[0x1a0];
    UnkBoundsListener_l1061d0* listener;
};

struct UnkBoundsOwner_l1061d0 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x1b8];
    UnkAnimationComponent* animation;  // 0x220
    void* field_0x228;
    u8 pad_0x230[0x48];
    UnkBoundsLink_l1061d0* field_0x278;
    u8 pad_0x280[0x108];
    base::math::CVector3D extent;  // 0x388
    f32 height;                    // 0x394
};
static_assert(__builtin_offsetof(UnkBoundsOwner_l1061d0, height) == 0x394, "layout");

inline base::math::CVector3D UnkPosition_l1061d0(const UnkBoundsOwner_l1061d0& owner) {
    return base::math::CVector3D{owner.x, owner.y, owner.z};
}

struct UnkBoundsSelf_l1061d0 {
    u8 pad_0x0[0x30];
    UnkBoundsOwner_l1061d0* owner;
};

struct UnkBoneRecord_l1061d0 {
    u8 pad_0x0[0x18];
    u64 id;
};

void fn_71011061d0(UnkBoundsComponent* component, UnkAabb* aabb) {
    using base::math::CVector3D;
    auto* self = reinterpret_cast<UnkBoundsSelf_l1061d0*>(component);
    auto* out = reinterpret_cast<UnkBox_l1061d0*>(aabb);
    out->min = CVector3D{0.0f, 0.0f, 0.0f};
    out->max = CVector3D{0.0f, 0.0f, 0.0f};
    UnkBoundsOwner_l1061d0* owner = self->owner;
    if (!owner)
        return;
    alignas(8) CVector3D pos = UnkPosition_l1061d0(*owner);
    if (UnkAnimationComponent* animation = owner->animation) {
        UnkTrackQuery query = {CCharClassReferenceBoneToCreateBoundingBoxTrack::refl_GetClass(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (query.result)
            fn_710117364c(self->owner->field_0x228, &reinterpret_cast<UnkBoneRecord_l1061d0*>(query.result)->id,
                          reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    }
    pos.y = self->owner->height + pos.y;
    out->min = pos + out->min;
    out->max = pos + out->max;

    const CVector3D half = self->owner->extent * 0.5f;
    const CVector3D margin{100.0f, 100.0f, 100.0f};
    const UnkBox_l1061d0 grown{pos - half - margin, pos + half + margin};
    const UnkBox_l1061d0 united{UnkMin_l1061d0(out->min, grown.min), UnkMax_l1061d0(out->max, grown.max)};
    *out = united;

    if (UnkBoundsLink_l1061d0* link = self->owner->field_0x278) {
        if (UnkBoundsListener_l1061d0* listener = link->listener)
            listener->vtable->vf_0xd0(listener, out);
    }
}
