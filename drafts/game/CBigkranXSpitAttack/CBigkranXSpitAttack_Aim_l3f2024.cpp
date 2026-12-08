// CBigkranXSpitAttack: the aim query. Places the spit's start beside the owner's mouth, asks the owner's
// shot component to launch towards the target and hands back what the launch decided.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"

#include <math.h>

#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU365.h"
#include "types.h"

// The caller's types (CBigkranXSpitAttack_Aim_ovb0267.cpp), as it defines them.
struct UnkRefCounted_ovb0267 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    union {
        s32 ref_count;
    };
};

struct UnkHandleA_ovb0267 {
    UnkRefCounted_ovb0267* ptr;
    UnkHandleA_ovb0267() : ptr(nullptr) {}
    UnkHandleA_ovb0267& operator=(const UnkHandleA_ovb0267& o);  // fn_71002a5d1c
    ~UnkHandleA_ovb0267() {
        UnkRefCounted_ovb0267* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkHandleB_ovb0267 {
    UnkRefCounted_ovb0267* ptr;
    UnkHandleB_ovb0267() : ptr(nullptr) {}
    UnkHandleB_ovb0267& operator=(const UnkHandleB_ovb0267& o);  // fn_71002a5d1c
    ~UnkHandleB_ovb0267() {
        UnkRefCounted_ovb0267* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkAssignedSlot;
inline UnkHandleA_ovb0267& UnkHandleA_ovb0267::operator=(const UnkHandleA_ovb0267& o) {
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
    return *this;
}
inline UnkHandleB_ovb0267& UnkHandleB_ovb0267::operator=(const UnkHandleB_ovb0267& o) {
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
    return *this;
}

struct UnkAimTrack_ovb0267 {
    UnkHandleA_ovb0267 a;
    UnkHandleB_ovb0267 b;
    s32 field_0x10;
    u32 field_0x14[12];
    UnkAimTrack_ovb0267() : field_0x10(-1) {
        for (int i = 0; i < 12; i++)
            field_0x14[i] = 0;
    }
    UnkAimTrack_ovb0267& operator=(const UnkAimTrack_ovb0267& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            field_0x10 = o.field_0x10;
            for (int i = 0; i < 12; i++)
                field_0x14[i] = o.field_0x14[i];
        }
        return *this;
    }
};

typedef u32 a_u32_ovb0267;
struct UnkSpitVec3_ovb0267 {
    f32 x, y, z;
    UnkSpitVec3_ovb0267() : x(0), y(0), z(0) {}
    UnkSpitVec3_ovb0267& operator=(const UnkSpitVec3_ovb0267& o) {
        ((a_u32_ovb0267*)this)[0] = ((const a_u32_ovb0267*)&o)[0];
        ((a_u32_ovb0267*)this)[1] = ((const a_u32_ovb0267*)&o)[1];
        ((a_u32_ovb0267*)this)[2] = ((const a_u32_ovb0267*)&o)[2];
        return *this;
    }
};

struct UnkSpitAim_ovb0267 {
    u8 pad_0x0[8];
    UnkActor* field_0x8;
    u8 pad_0x10[0x4c];
    UnkSpitVec3_ovb0267 field_0x5c;
    UnkSpitVec3_ovb0267 field_0x68;
    UnkSpitVec3_ovb0267 field_0x74;
    bool field_0x80;
    u8 pad_0x81[7];
    UnkAimTrack_ovb0267 field_0x88;
    f32 field_0xd0;
    f32 field_0xd4;
    f32 field_0xd8;
};

// What the attack keeps past +0x10, which the caller's type leaves as padding.
struct UnkSpitTuning_l3f2024 {
    u8 pad_0x0[0x114];
    f32 field_0x114;
};

struct UnkSpitAimState_l3f2024 {
    u8 pad_0x0[0x28];
    UnkSpitTuning_l3f2024* field_0x28;
    s32 field_0x30;
};

// A counted object as the shot component's launch holds it: copying the handle takes a reference.
struct UnkRefCounted_l3f2024 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;
};

struct UnkLaunchHandle_l3f2024 {
    UnkRefCounted_l3f2024* ptr;
    UnkLaunchHandle_l3f2024(const UnkLaunchHandle_l3f2024& o) : ptr(nullptr) {
        if (UnkRefCounted_l3f2024* p = o.ptr) {
            ++p->ref_count;
            Release();
            ptr = p;
        }
    }
    ~UnkLaunchHandle_l3f2024() { Release(); }
    void Release() {
        UnkRefCounted_l3f2024* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkLaunchAim_l3f2024 {
    UnkLaunchHandle_l3f2024 target;
    UnkLaunchHandle_l3f2024 field_0x8;
    s32 index;
    base::math::Vector3 field_0x14;
    base::math::Vector3 field_0x20;
    base::math::Vector3 field_0x2c;
    base::math::Vector3 field_0x38;
};

// The shot component's launch state (+0x58).
struct UnkLaunch_l3f2024 {
    base::math::Vector3 origin;
    base::math::Vector3 target;
    base::math::Vector3 direction;
    f32 angle;
    f32 field_0x28;
    f32 field_0x2c;
    bool field_0x30;
    bool field_0x31;
    f32 field_0x34;
    u32 field_0x38;
    void* owner;
    bool primary;
    UnkLaunchAim_l3f2024 aim;
};
static_assert(sizeof(UnkLaunch_l3f2024) == 0x98, "size");

struct UnkShotComponent_l3f2024 {
    u8 pad_0x0[0x58];
    UnkLaunch_l3f2024 launch;
};

struct UnkSpitOwner_l3f2024 {
    u8 pad_0x0[0x2d0];
    UnkShotComponent_l3f2024* shot;
};

struct UnkShotComponent_l9f92e4;
struct UnkShotKeys_l9f92e4;
void CShotComponent_TryLaunchConfigsAndStoreLaunch(UnkShotComponent_l9f92e4* self, void* a, void* b, void* c, bool d, bool e,
                   const UnkShotKeys_l9f92e4* keys, f32 g);

namespace unk_hash_list {
struct UnkHashList;
struct UnkPos;
}  // namespace unk_hash_list
void fn_71003f2a8c(void* self, unk_hash_list::UnkHashList& out, const unk_hash_list::UnkPos& from,
                   const unk_hash_list::UnkPos& to);

base::math::Vector3 fn_71003f1d94(UnkSpitAim_ovb0267* self, bool a);

extern u64 g_unk_7101649390;

void fn_71003f2024(UnkSpitAim_ovb0267* self, bool a, bool b, const UnkSpitVec3_ovb0267* dir, bool* ok,
                   UnkAimTrack_ovb0267* track, UnkSpitVec3_ovb0267* p0, UnkSpitVec3_ovb0267* p1, f32* f0,
                   f32* f1, UnkSpitVec3_ovb0267* p2, f32* f2) {
    UnkActor* owner = self->field_0x8;
    if (!owner)
        return;
    UnkShotComponent_l3f2024* shot = reinterpret_cast<UnkSpitOwner_l3f2024*>(owner)->shot;
    UnkSpitAimState_l3f2024* state = reinterpret_cast<UnkSpitAimState_l3f2024*>(self);
    if ((shot == nullptr) | (state->field_0x28 == nullptr))
        return;

    {
        base::math::Vector3 pos(owner->field_0x44, owner->field_0x54, owner->field_0x64);
        if (state->field_0x30) {
            if (owner->field_0x228)
                fn_710117364c(owner->field_0x228, &g_unk_7101649390, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
        } else {
            pos = base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
            const base::math::Matrix44& mat =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
            if (mat.m[2] > 0.0f) {
                pos.x += 92.59f;
                pos.y += 133.06f;
                pos.z += 0.0f;
            } else {
                pos.x -= 92.59f;
                pos.y += 133.06f;
            }
        }
        p0->x = pos.x;
        p0->y = pos.y;
        p0->z = 0.0f;
    }
    {
        base::math::Vector3 target = fn_71003f1d94(self, a);
        p1->x = target.x;
        p1->y = target.y;
        p1->z = target.z;
    }

    f32 speed = state->field_0x28->field_0x114;
    base::global::CRntVector<u64> keys(0xf);
    fn_71003f2a8c(keys.allocator, reinterpret_cast<unk_hash_list::UnkHashList&>(keys),
                  *reinterpret_cast<const unk_hash_list::UnkPos*>(p0),
                  *reinterpret_cast<const unk_hash_list::UnkPos*>(p1));
    CShotComponent_TryLaunchConfigsAndStoreLaunch(reinterpret_cast<UnkShotComponent_l9f92e4*>(shot), p0, p1,
                                                  const_cast<UnkSpitVec3_ovb0267*>(dir), a, b,
                                                  reinterpret_cast<const UnkShotKeys_l9f92e4*>(&keys), speed);

    {
        UnkLaunch_l3f2024 launch = shot->launch;
        *ok = launch.primary;
        *track = reinterpret_cast<const UnkAimTrack_ovb0267&>(launch.aim);
        p0->x = launch.target.x;
        p0->y = launch.target.y;
        p0->z = launch.target.z;
        p1->x = launch.direction.x;
        p1->y = launch.direction.y;
        p1->z = launch.direction.z;
        *f0 = launch.field_0x28;
        *f1 = launch.field_0x2c;
        f32 side = (dir->y > 0.0f) - (dir->y < 0.0f);
        p2->x = cosf(launch.angle) * side;
        p2->y = sinf(launch.angle);
        p2->z = 0.0f;
        *f2 = launch.angle;
    }
    keys.Free();
}
