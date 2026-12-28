// CModelUpdaterComponent unit: attaches the component's node to a named bone of another object's
// model, keeping a weak handle to that object; detaches again when the bone is not found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU253.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkModelUpdater_ovb0032;
struct UnkTriple_ovb0032;
struct UnkTransformNode;
struct UnkLinkOwner127_b66a1;
struct UnkLinkSource127_b66a1;
void fn_71000257e0(UnkTransformNode* self, bool reset);
void fn_7100143790(UnkLinkOwner127_b66a1* self, UnkLinkSource127_b66a1* source, u32 mode, void* extra);

struct UnkBoneModel_l173ef4 {
    u8 pad_0x0[0x138];
    char* resource;  // 0x138
};

struct UnkBoneHost_l173ef4 {
    u8 pad_0x0[0x50];
    UnkBoneModel_l173ef4* model;  // 0x50
};

struct UnkBoneOwner_l173ef4 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

struct UnkBoneAttach_l173ef4 {
    u8 pad_0x0[0x30];
    UnkBoneOwner_l173ef4* owner;  // 0x30
    u8 pad_0x38[0x18];
    u8* node_base;  // 0x50
    u8 pad_0x58[0x150 - 0x58];
    WeakHandle* handle;  // 0x150
};

static inline void SetIdentity(base::math::Matrix44& m) {
    for (int i = 0; i < 16; ++i)
        m.m[i] = 0;
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1;
}

void fn_7101173ef4(UnkModelUpdater_ovb0032* updater, UnkModelUpdater_ovb0032* other, const u64* name, bool relative,
                   const UnkTriple_ovb0032* position, const UnkTriple_ovb0032* angle) {
    auto* self = reinterpret_cast<UnkBoneAttach_l173ef4*>(updater);
    UnkWeakTarget* object = reinterpret_cast<UnkWeakTarget*>(other);
    if (self->handle && self->handle->target) {
        fn_71000257e0(reinterpret_cast<UnkTransformNode*>(self->node_base + 0x140), true);
        ResetRef(&self->handle);
    }
    WeakHandle* handle = GetWeakHandle(object);
    AssignRef(&self->handle, handle);

    base::math::Matrix44 bone;
    SetIdentity(bone);
    UnkBoneHost_l173ef4* host = reinterpret_cast<UnkBoneHost_l173ef4*>(handle->target);
    bool found = fn_71001c1694(host->model->resource, name, bone.m);
    fn_710007839c(&bone);
    if (!found) {
        ResetRef(&self->handle);
        return;
    }

    base::math::Matrix44 local;
    SetIdentity(local);
    if (relative)
        base::math::CopyMatrix(&local, fn_71000127c8(bone, fn_710002614c(&self->owner->transform)));
    else
        base::math::CopyMatrix(&local, fn_71000793c0(reinterpret_cast<const base::math::Vector3&>(*position),
                                                         reinterpret_cast<const base::math::Vector3&>(*angle)));

    UnkBoneHost_l173ef4* target = reinterpret_cast<UnkBoneHost_l173ef4*>(self->handle->target);
    UnkBoneModel_l173ef4* model = target->model;
    u32 index = fn_71001c14fc(model->resource, name);
    fn_7100143790(reinterpret_cast<UnkLinkOwner127_b66a1*>(self->node_base),
                  reinterpret_cast<UnkLinkSource127_b66a1*>(model), index, &local);
}
