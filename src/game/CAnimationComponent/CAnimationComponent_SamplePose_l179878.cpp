// CAnimationComponent (tools/tu_map.py unit 2720). fn_7101179878: samples the pose of an action at a frame
// into a matrix, either the pose object's own matrix for `key`, or the bone `key` names composed with its
// parents up to the model's root.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkActionPlayback.h"
#include "game/UnkMtx44_b46a2.h"
#include "types.h"

struct UnkAnimActionSetsOwner;

struct UnkAnimPose_l179878 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(u64 key, base::math::Matrix44* out, f32 frame);
};

struct UnkBoneName_l179878 {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkBone_l179878 {
    UnkBone_l179878* parent;  // 0x0
    u8 pad_0x8[0x8];
    const base::math::Matrix44* matrix;  // 0x10
    u8 pad_0x18[0x50];
    UnkBoneName_l179878* name;  // 0x68
    u8 pad_0x70[0x28];
};
static_assert(sizeof(UnkBone_l179878) == 0x98, "UnkBone_l179878 size");

struct UnkBoneMap_l179878 {
    u8 pad_0x0[0x8];
    UnkBone_l179878* values;  // 0x8
    u64* keys;                // 0x10
    u32 count;                // 0x18

    UnkBone_l179878* Find(u64 key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    // The bone of that name, or null.
    UnkBone_l179878* Get(u64 key) {
        UnkBone_l179878* bone = Find(key);
        return bone == &values[count] ? nullptr : bone;
    }
};

struct UnkSkeleton_l179878 {
    u8 pad_0x0[0x80];
    UnkBoneMap_l179878* bones;
};

struct UnkSkeletonHolder_l179878 {
    u8 pad_0x0[0x78];
    UnkSkeleton_l179878* skeleton;
};

struct UnkModel_l179878 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0xc0];
    UnkSkeletonHolder_l179878* holder;  // 0x138
};

struct UnkModelHolder_l179878 {
    u8 pad_0x0[0x50];
    UnkModel_l179878* model;
};

struct UnkActor_l179878 {
    u8 pad_0x0[0x228];
    UnkModelHolder_l179878* model_holder;
};

struct UnkAnimOwner_l179878 {
    u8 pad_0x0[0x30];
    UnkActor_l179878* actor;
};

struct UnkActionClip_l179878 {
    u8 pad_0x0[0x120];
};

struct UnkActionEntry_l179878 {
    u8 pad_0x0[0x80];
    UnkActionClip_l179878* clips;  // 0x80
};

static inline void SetIdentity_l179878(base::math::Matrix44* m) {
    *m = {};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// Returns whether the pose was found; 2 for `b` leaves out the model's own transform.
bool fn_7101179878(UnkAnimActionSetsOwner* anim, void* entry, u32 a, u64 key, f32 frame, UnkMtx44_b46a2* out,
                   u32 b) {
    if (!entry)
        return false;
    UnkAnimOwner_l179878* owner = reinterpret_cast<UnkAnimOwner_l179878*>(anim);
    UnkModel_l179878* model = owner->actor->model_holder->model;
    UnkActionEntry_l179878* action = static_cast<UnkActionEntry_l179878*>(entry);
    UnkPlaybackSegment* segment = fn_7100c959bc(reinterpret_cast<UnkPlaybackSegmentList*>(&action->clips[a]), frame);

    // The frame's place in the segment, mapped to the blend range the segment covers.
    UnkAnimPose_l179878* pose = reinterpret_cast<UnkAnimPose_l179878*>(segment->asset);
    f32 low = segment->value;
    f32 high = low + segment->length;
    f32 value = low + segment->length * ((frame - segment->start) / (segment->end - segment->start));
    value = !(value <= low) ? (value >= high ? high : value) : low;
    value = value < 1.0f ? value : 1.0f;

    base::math::Matrix44* result = reinterpret_cast<base::math::Matrix44*>(out);
    if (b == 1)
        return pose->vf_0x30(key, result, value);

    UnkBoneMap_l179878* bones = model->holder->skeleton->bones;
    UnkBone_l179878* bone = bones->Get(key);
    if (!bone)
        return false;
    SetIdentity_l179878(result);
    base::math::Matrix44 local;
    SetIdentity_l179878(&local);
    do {
        if (pose->vf_0x30(bone->name->key, &local, value))
            base::math::CopyMatrix(result, fn_71000127c8(local, *result));
        else
            base::math::CopyMatrix(result, fn_71000127c8(*bone->matrix, *result));
        bone = bone->parent;
    } while (bone);

    if (b == 0)
        base::math::CopyMatrix(result, fn_71000127c8(fn_710002614c(&model->transform), *result));
    return true;
}
