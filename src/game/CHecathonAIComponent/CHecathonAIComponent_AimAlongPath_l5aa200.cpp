// CHecathonAIComponent's unit: after fn_710110ca7c, sets a flag and points the direction at +0x14788
// along the path's end nearest the owner, normalized.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVectorOps.h"
#include "game/UnkPathPoints.h"
#include "types.h"

using base::math::CVector3D;

void fn_710110ca7c(void* self);

struct UnkHecathonPath_l5aa200 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual s32 GetCount();
    virtual UnkLogicPathNode_7101059344* GetPoint(s32 index);
};

struct UnkHecathonPathSet_l5aa200 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual UnkHecathonPath_l5aa200* GetPath(s32 index);
};

struct UnkHecathonPathRes_l5aa200 {
    u8 pad_0x0[0x30];
    UnkHecathonPathSet_l5aa200 paths;
};

struct UnkHecathonPathHandle_l5aa200 : base::RefCounted {
    UnkHecathonPathRes_l5aa200* res;  // 0x10
};

// A counted reference to the path's handle, held while the resource is read from it.
struct UnkHeldPath_l5aa200 {
    base::UnkRefPtrMember handle;

    explicit UnkHeldPath_l5aa200(UnkHecathonPathHandle_l5aa200* h) : handle{h} {
        if (h)
            ++h->ref_count;
    }

    UnkHecathonPathRes_l5aa200* Get() const {
        auto* h = static_cast<UnkHecathonPathHandle_l5aa200*>(handle.ptr);
        return h ? h->res : nullptr;
    }
};

// The resource's paths. Without a handle this is the address of the set inside a null resource, not null.
static inline UnkHecathonPathSet_l5aa200* GetPaths_l5aa200(UnkHecathonPathHandle_l5aa200* handle) {
    return &UnkHeldPath_l5aa200(handle).Get()->paths;
}

struct UnkHecathonOwner_l5aa200 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];

    CVector3D GetPosition() const { return CVector3D{transform[0][3], transform[1][3], transform[2][3]}; }
};

struct UnkHecathonAIComponent_l5aa200 {
    u8 pad_0x0[0x30];
    UnkHecathonOwner_l5aa200* owner;
    u8 pad_0x38[0x14788 - 0x38];
    CVector3D pathDir;
    u8 pad_0x14794[0x147c9 - 0x14794];
    bool field_0x147c9;
    u8 pad_0x147ca[0x147d8 - 0x147ca];
    UnkHecathonPathHandle_l5aa200* pathHandle;
};

void fn_71005aa200(UnkHecathonAIComponent_l5aa200* self) {
    CVector3D& dir = self->pathDir;
    fn_710110ca7c(self);
    self->field_0x147c9 = true;

    UnkHecathonPathSet_l5aa200& paths = *GetPaths_l5aa200(self->pathHandle);

    const CVector3D pos = self->owner->GetPosition();

    UnkLogicPathNode_7101059344* first = paths.GetPath(0)->GetPoint(0);
    UnkLogicPathNode_7101059344* last = paths.GetPath(0)->GetPoint(paths.GetPath(0)->GetCount() - 1);

    const f32 firstDist = DistanceSq(pos, *first->vf_0x18());
    const f32 lastDist = DistanceSq(pos, *last->vf_0x18());

    // From the end's neighbour towards the end itself.
    if (firstDist < lastDist) {
        const CVector3D from = *paths.GetPath(0)->GetPoint(1)->vf_0x18();
        const CVector3D to = *first->vf_0x18();
        dir = to - from;
    } else {
        const CVector3D from = *paths.GetPath(0)->GetPoint(paths.GetPath(0)->GetCount() - 2)->vf_0x18();
        const CVector3D to = *last->vf_0x18();
        dir = to - from;
    }

    const f32 inv = base::math::InvLengthEps(dir);
    dir.x *= inv;
    dir.y *= inv;
    dir.z *= inv;
}
