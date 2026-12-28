// CBigkranXSpitAttack's unit (tools/tu_map.py unit 599): the aim query. Places the spit's start at the owner's
// mouth, asks the owner's shot component to launch towards the target and hands back what the launch decided.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::Vector3;

struct UnkAimTrack_ovb0267;
struct UnkSpitAim_ovb0267;
struct UnkSpitVec3_ovb0267;
struct UnkShotComponent_l9f92e4;
struct UnkShotKeys_l9f92e4;
namespace unk_hash_list {
struct UnkHashList;
struct UnkPos;
}  // namespace unk_hash_list

extern u64 g_unk_7101649390;  // The mouth's name.

// ---- the shot component's launch ----

struct UnkSpitTargetRef_l3f2024 {
    base::RefCounted* ptr;

    UnkSpitTargetRef_l3f2024(const UnkSpitTargetRef_l3f2024& o) : ptr(nullptr) {
        if (base::RefCounted* p = o.ptr) {
            ++p->ref_count;
            Release();
            ptr = p;
        }
    }
    UnkSpitTargetRef_l3f2024& operator=(const UnkSpitTargetRef_l3f2024& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
    ~UnkSpitTargetRef_l3f2024() { Release(); }

    void Release() {
        base::RefCounted* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

// What the launch's path hits.
struct UnkSpitHit_l3f2024 {
    UnkSpitTargetRef_l3f2024 object;
    UnkSpitTargetRef_l3f2024 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    Vector3 field_0x38;

    UnkSpitHit_l3f2024(const UnkSpitHit_l3f2024&) = default;
    UnkSpitHit_l3f2024& operator=(const UnkSpitHit_l3f2024& o) {
        if (&o != this) {
            object = o.object;
            field_0x8 = o.field_0x8;
            id = o.id;
            point = o.point;
            field_0x20 = o.field_0x20;
            normal = o.normal;
            field_0x38 = o.field_0x38;
        }
        return *this;
    }
};

struct UnkSpitLaunch_l3f2024 {
    Vector3 origin;
    Vector3 start;   // 0xc
    Vector3 target;  // 0x18
    f32 angle;       // 0x24
    f32 field_0x28;
    f32 field_0x2c;
    bool field_0x30;
    bool field_0x31;
    f32 field_0x34;
    u32 field_0x38;
    void* field_0x40;
    bool valid;              // 0x48
    UnkSpitHit_l3f2024 hit;  // 0x50
};
static_assert(sizeof(UnkSpitLaunch_l3f2024) == 0x98, "layout");

struct UnkSpitShots_l3f2024 {
    u8 pad_0x0[0x58];
    UnkSpitLaunch_l3f2024 launch;  // 0x58
};

void CShotComponent_TryLaunchConfigsAndStoreLaunch(UnkShotComponent_l9f92e4* self, void* a, void* b, void* c, bool d, bool e,
                   const UnkShotKeys_l9f92e4* keys, f32 g);

// ---- the attack ----

struct UnkSpitTuning_l3f2024 {
    u8 pad_0x0[0x114];
    f32 speed;  // 0x114
};

// The owner's shot component, which UnkActor leaves as padding.
struct UnkSpitOwner_l3f2024 {
    u8 pad_0x0[0x2d0];
    UnkSpitShots_l3f2024* shots;  // 0x2d0
};

struct UnkSpitAttack_l3f2024 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkSpitTuning_l3f2024* tuning;  // 0x28
    s32 mode;                       // 0x30: nonzero: the start is the model's mouth
};

// The point the spit goes for.
struct UnkSpitAttack_l3f1d94;
Vector3 fn_71003f1d94(UnkSpitAttack_l3f1d94* self, bool keepOffset);
// Fills the list with the names of the shots to try, by the height between the two points.
void fn_71003f2a8c(void* self, unk_hash_list::UnkHashList& out, const unk_hash_list::UnkPos& from,
                   const unk_hash_list::UnkPos& to);
using ListShotsFn = void (*)(UnkNoArg, unk_hash_list::UnkHashList& out, const Vector3& from, const Vector3& to);

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

void fn_71003f2024(UnkSpitAim_ovb0267* attack, bool a, bool b, const UnkSpitVec3_ovb0267* dir, bool* ok,
                   UnkAimTrack_ovb0267* track, UnkSpitVec3_ovb0267* p0, UnkSpitVec3_ovb0267* p1, f32* f0,
                   f32* f1, UnkSpitVec3_ovb0267* p2, f32* f2) {
    UnkSpitAttack_l3f2024* self = reinterpret_cast<UnkSpitAttack_l3f2024*>(attack);
    Vector3& start = reinterpret_cast<Vector3&>(*p0);
    Vector3& target = reinterpret_cast<Vector3&>(*p1);
    Vector3& aim = reinterpret_cast<Vector3&>(*p2);
    UnkActor* owner = self->owner;
    if (!owner)
        return;
    UnkSpitShots_l3f2024* shots = reinterpret_cast<UnkSpitOwner_l3f2024*>(owner)->shots;
    if ((shots == nullptr) | (self->tuning == nullptr))
        return;

    {
        const Vector3 position = Position(owner);
        Vector3 mouth = position;
        if (self->mode) {
            if (owner->field_0x228)
                fn_710117364c(owner->field_0x228, &g_unk_7101649390, reinterpret_cast<UnkGrappleAnswer_b50*>(&mouth));
        } else {
            mouth = position;
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
            if (m.m[2] > 0.0f) {
                mouth.x += 92.59f;
                mouth.y += 133.06f;
                mouth.z += 0.0f;
            } else {
                mouth.x -= 92.59f;
                mouth.y += 133.06f;
            }
        }
        start.x = mouth.x;
        start.y = mouth.y;
        start.z = 0.0f;
    }
    target = fn_71003f1d94(reinterpret_cast<UnkSpitAttack_l3f1d94*>(attack), a);

    f32 speed = self->tuning->speed;
    base::global::CRntVector<u64> keys(0xf);
    reinterpret_cast<ListShotsFn>(&fn_71003f2a8c)(UnkNoArg(), reinterpret_cast<unk_hash_list::UnkHashList&>(keys),
                                                  start, target);
    CShotComponent_TryLaunchConfigsAndStoreLaunch(reinterpret_cast<UnkShotComponent_l9f92e4*>(shots), &start, &target,
                                                  const_cast<UnkSpitVec3_ovb0267*>(dir), a, b,
                                                  reinterpret_cast<const UnkShotKeys_l9f92e4*>(&keys), speed);

    {
        UnkSpitLaunch_l3f2024 launch = shots->launch;
        *ok = launch.valid;
        reinterpret_cast<UnkSpitHit_l3f2024&>(*track) = launch.hit;
        start = launch.start;
        target = launch.target;
        *f0 = launch.field_0x28;
        *f1 = launch.field_0x2c;
        f32 side = Sign(reinterpret_cast<const Vector3*>(dir)->y);
        aim.x = cosf(launch.angle) * side;
        aim.y = sinf(launch.angle);
        aim.z = 0.0f;
        *f2 = launch.angle;
    }
    keys.Free();
}
