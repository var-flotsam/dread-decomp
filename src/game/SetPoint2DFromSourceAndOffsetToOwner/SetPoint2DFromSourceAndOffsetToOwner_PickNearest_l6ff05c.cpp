// Unit 1118: picks the nearest item of the list on the side the owner faces (ahead of or behind it
// along x, by the facing angle's y), falling back to the other side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

// An item of the list: its position.
struct UnkPickItem_l6ff05c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::CVector3D* vf_0x18();
};

// A list-like object: ready, size and element accessors.
struct UnkPickList_l6ff05c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
    virtual s32 vf_0x28();
    virtual UnkPickList_l6ff05c* vf_0x30(s32 index);

    UnkPickItem_l6ff05c* Item(s32 index) { return reinterpret_cast<UnkPickItem_l6ff05c*>(vf_0x30(index)); }
};

// A component of the owner that knows the direction it faces.
struct UnkFacingSource_l6ff05c {
    void** vtable;

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFacingSource_l6ff05c*)>(vtable[0x370 / 8])(this);
    }
};

struct UnkPickOwner_l6ff05c {
    u8 pad_0x0[0x38];
    Transform xform;                       // 0x38
    u8 pad_0x94[0x184];
    UnkFacingSource_l6ff05c* facing;      // 0x218

};
static_assert(__builtin_offsetof(UnkPickOwner_l6ff05c, facing) == 0x218, "facing");

struct UnkPickState_l6ff05c {
    u8 pad_0x0[0x30];
    UnkPickOwner_l6ff05c* owner;          // 0x30
    u8 pad_0x38[0x100];
    UnkPickList_l6ff05c* list;            // 0x138
    u8 has_list;                          // 0x140
    u8 pad_0x141[0x3b];
    base::math::Vector3 dir;                         // 0x17c
    u8 has_dir;                           // 0x188
    u8 pad_0x189[0x12b07];
    base::math::CVector3D offset;                      // 0x12c90
};
static_assert(__builtin_offsetof(UnkPickState_l6ff05c, offset) == 0x12c90, "offset");

// fn_710007a7f0 takes its direction by reference (the original passes the caller's own vector).
static inline base::math::Vector3 DirectionToAngle(const base::math::Vector3& dir) {
    return ((base::math::Vector3(*)(const base::math::Vector3&))fn_710007a7f0)(dir);
}

constexpr s32 kNoItem = -0x7fffffff;

static inline base::math::CVector3D Position(const Transform& xform) {
    return base::math::CVector3D{xform.m[0][3], xform.m[1][3], xform.m[2][3]};
}

// The angles the owner faces: the state's own direction's, else its facing component's, else its transform's.
static inline void GetFacing(UnkPickState_l6ff05c* self, base::math::Vector3* out) {
    base::math::Vector3 dir(0.0f, 0.0f, 0.0f);
    if (self->has_dir) {
        dir = self->dir;
        *out = DirectionToAngle(dir);
        return;
    }
    UnkPickOwner_l6ff05c* owner = self->owner;
    if (owner->facing)
        *out = DirectionToAngle(owner->facing->vf_0x370());
    else
        *out = owner->xform.GetAngle();
}

// The kind of list callers hand in: the state keeps its own as the plain interface.
struct UnkGivenList_l6ff05c : UnkPickList_l6ff05c {};

static inline bool HasItems(UnkPickList_l6ff05c* list) {
    return list && list->vf_0x20() && list->vf_0x28();
}

s32 fn_71006ff05c(UnkPickState_l6ff05c* self, UnkGivenList_l6ff05c* given, const base::math::Vector3* angle) {
    UnkPickList_l6ff05c* list = given;
    if (!given && self->has_list)
        list = self->list;

    s32 behind = kNoItem;
    s32 ahead = kNoItem;
    f32 behind_dist = 3.4028235e38f;
    f32 ahead_dist = 3.4028235e38f;
    if (HasItems(list)) {
        list->vf_0x28();
        UnkPickList_l6ff05c* items = list->vf_0x30(0);
        s32 count = items->vf_0x28();
        for (s32 i = 0; i < count; i++) {
            const base::math::CVector3D& pos = *items->Item(i)->vf_0x18();
            const base::math::CVector3D ref = Position(self->owner->xform) + self->offset;
            f32 dist_sq = base::math::LengthSq(pos - ref);
            if (pos.x > ref.x) {
                if (dist_sq < ahead_dist) {
                    ahead_dist = dist_sq;
                    ahead = i;
                }
            } else if (dist_sq < behind_dist) {
                behind_dist = dist_sq;
                behind = i;
            }
        }
    }

    base::math::Vector3 facing;
    if (angle)
        facing = *angle;
    else
        GetFacing(self, &facing);
    f32 yaw = facing.y;
    s32 picked;
    if (yaw > 1.0f)
        picked = ahead != kNoItem ? ahead : behind;
    else if (yaw < -1.0f)
        picked = behind != kNoItem ? behind : ahead;
    else
        picked = ahead_dist < behind_dist ? ahead : behind;
    return picked != kNoItem ? picked : 0;
}
