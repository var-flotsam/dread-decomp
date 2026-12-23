// CSluggerSpitAttack's unit: the spit's aim query. Fills the aim and spit points, asks the shot
// component to launch with them and returns what it found. Names and layouts are placeholders.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAssignedSlot.h"
#include "types.h"

#include <math.h>

namespace unk_hash_list {
struct UnkHashList;
struct UnkPos;
}  // namespace unk_hash_list

void fn_71006c26fc(void* self, unk_hash_list::UnkHashList& out, const unk_hash_list::UnkPos& from,
                   const unk_hash_list::UnkPos& to);

struct UnkSluggerSpitAttack_l6c2290;
base::math::Vector3 fn_71006c12e8(UnkSluggerSpitAttack_l6c2290* self, const base::math::Vector3& angles);

struct UnkSluggerSpitAttack_l6c1a90;
base::math::Vector3 fn_71006c1a90(UnkSluggerSpitAttack_l6c1a90* self);

struct UnkSluggerSpitAttack_l6c20cc;
void fn_71006c20cc(UnkSluggerSpitAttack_l6c20cc* self, const base::math::Vector3* dir, base::math::CVector3D* outDir,
                   f32* outAngle, f32* outA, f32* outB);

struct UnkShotLaunchState;
void fn_71009f9d8c(UnkShotLaunchState* self);

struct UnkShotComponent_l9f92e4;
struct UnkShotKeys_l9f92e4;
void CShotComponent_TryLaunchConfigsAndStoreLaunch(UnkShotComponent_l9f92e4* self, void* a, void* b, void* c, bool d, bool e,
                   const UnkShotKeys_l9f92e4* keys, f32 g);

struct UnkShotComponent_ovb0066;
struct UnkShotKeys_ovb0066;
bool CShotComponent_TryLaunchShotConfigs(UnkShotComponent_ovb0066* self, void* a, void* b, void* c, bool d, bool e,
                   const UnkShotKeys_ovb0066* keys, f32 g, void* f);

struct UnkSpitRefCounted_l6c1c04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 refs;
};

inline void ReleaseSlot_l6c1c04(UnkAssignedSlot& slot) {
    UnkSpitRefCounted_l6c1c04* obj = static_cast<UnkSpitRefCounted_l6c1c04*>(slot.ptr);
    if (obj && --obj->refs == 0)
        obj->Delete();
}

struct UnkSpitTarget_l6c1c04 {
    UnkAssignedSlot target;
    UnkAssignedSlot field_0x8;
    s32 index;
    base::math::Vector3 field_0x14;
    base::math::Vector3 field_0x20;
    base::math::Vector3 field_0x2c;
    base::math::Vector3 field_0x38;

    ~UnkSpitTarget_l6c1c04() {
        ReleaseSlot_l6c1c04(field_0x8);
        ReleaseSlot_l6c1c04(target);
    }

    UnkSpitTarget_l6c1c04& operator=(const UnkSpitTarget_l6c1c04& o) {
        if (&o != this) {
            target = o.target;
            field_0x8 = o.field_0x8;
            index = o.index;
            field_0x14 = o.field_0x14;
            field_0x20 = o.field_0x20;
            field_0x2c = o.field_0x2c;
            field_0x38 = o.field_0x38;
        }
        return *this;
    }
};

struct UnkSpitLaunch_l6c1c04 {
    base::math::Vector3 origin;     // 0x0
    base::math::Vector3 target;     // 0xc
    base::math::Vector3 direction;  // 0x18
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    bool field_0x30;
    bool field_0x31;
    u8 pad_0x32[2];
    f32 field_0x34;
    u32 field_0x38;
    u8 pad_0x3c[4];
    void* owner;  // 0x40
    bool primary;  // 0x48
    UnkSpitTarget_l6c1c04 aim;  // 0x50

    UnkSpitLaunch_l6c1c04() { fn_71009f9d8c(reinterpret_cast<UnkShotLaunchState*>(this)); }
};
static_assert(sizeof(UnkSpitLaunch_l6c1c04) == 0x98, "size");

struct UnkSpitShot_l6c1c04 {
    u8 pad_0x0[0x58];
    UnkSpitLaunch_l6c1c04 launch;  // 0x58
};

struct UnkSpitCharClass_l6c1c04 {
    void** vtable;

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkSpitCharClass_l6c1c04*)>(vtable[0])(this);
    }
    f32 GetSpeed() { return reinterpret_cast<f32 (*)(UnkSpitCharClass_l6c1c04*)>(vtable[0xe8 / 8])(this); }
};

struct UnkSpitAI_l6c1c04 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkSpitCharClass_l6c1c04* charClass;  // 0x10

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkSpitAI_l6c1c04*)>(vtable[0])(this);
    }
};

struct UnkSpitOwner_l6c1c04 {
    u8 pad_0x0[0x240];
    UnkSpitAI_l6c1c04* ai;  // 0x240
    u8 pad_0x248[0x88];
    UnkSpitShot_l6c1c04* shot;  // 0x2d0
};

struct UnkSpitSelf_l6c1c04 {
    void** vtable;
    UnkSpitOwner_l6c1c04* owner;  // 0x8
};

template <class T>
inline T* CastTo_l6c1c04(T* object, const base::reflection::CClass* (*getter)()) {
    return object && fn_710009d50c(object->GetClass(), getter()) ? object : nullptr;
}

inline UnkSpitCharClass_l6c1c04* GetCharClass_l6c1c04(UnkSpitOwner_l6c1c04* owner) {
    UnkSpitAI_l6c1c04* ai = CastTo_l6c1c04(owner->ai, fn_71006c577c);
    return ai ? CastTo_l6c1c04(ai->charClass, fn_71006c4de4) : nullptr;
}

inline UnkSpitShot_l6c1c04* GetShot_l6c1c04(UnkSpitSelf_l6c1c04* self, UnkSpitCharClass_l6c1c04* charClass) {
    if (self->owner && charClass)
        return self->owner->shot;
    return nullptr;
}

// The name hashes, released when they go out of scope.
struct UnkSpitKeys_l6c1c04 : base::global::CRntVector<u64> {
    UnkSpitKeys_l6c1c04() : base::global::CRntVector<u64>(0xf) {}
    ~UnkSpitKeys_l6c1c04() { Free(); }
};

void fn_71006c1c04(UnkSluggerAim_l6c0e38* attack, bool mode, base::math::Vector3* angles, bool* ok,
                   UnkSluggerAimTrack_l6c0e38* track, base::math::Vector3* p0, base::math::Vector3* p1, f32* f0,
                   f32* f1, base::math::Vector3* p2, f32* f2, bool flag) {
    UnkSpitSelf_l6c1c04* self = reinterpret_cast<UnkSpitSelf_l6c1c04*>(attack);
    if (!self->owner)
        return;
    UnkSpitCharClass_l6c1c04* charClass = GetCharClass_l6c1c04(self->owner);
    UnkSpitShot_l6c1c04* shot = GetShot_l6c1c04(self, charClass);
    if (!shot)
        return;

    *p0 = fn_71006c12e8(reinterpret_cast<UnkSluggerSpitAttack_l6c2290*>(self), *angles);
    *p1 = fn_71006c1a90(reinterpret_cast<UnkSluggerSpitAttack_l6c1a90*>(self));
    f32 speed = charClass->GetSpeed();
    fn_71006c20cc(reinterpret_cast<UnkSluggerSpitAttack_l6c20cc*>(self), angles,
                  reinterpret_cast<base::math::CVector3D*>(p2), f2, f0, f1);

    UnkSpitKeys_l6c1c04 keys;
    // The callee does not read its first parameter, so it is not loaded.
    reinterpret_cast<void (*)(UnkNoArg, unk_hash_list::UnkHashList&, const unk_hash_list::UnkPos&,
                              const unk_hash_list::UnkPos&)>(fn_71006c26fc)(
        UnkNoArg(), reinterpret_cast<unk_hash_list::UnkHashList&>(keys),
        reinterpret_cast<const unk_hash_list::UnkPos&>(*p0), reinterpret_cast<const unk_hash_list::UnkPos&>(*p1));

    UnkSpitLaunch_l6c1c04 launch;
    if (flag) {
        CShotComponent_TryLaunchConfigsAndStoreLaunch(reinterpret_cast<UnkShotComponent_l9f92e4*>(shot), p0, p1,
                                                      angles, true, mode,
                                                      reinterpret_cast<const UnkShotKeys_l9f92e4*>(&keys), speed);
        launch = shot->launch;
    } else {
        CShotComponent_TryLaunchShotConfigs(reinterpret_cast<UnkShotComponent_ovb0066*>(shot), p0, p1, angles, true,
                                            mode, reinterpret_cast<const UnkShotKeys_ovb0066*>(&keys), speed,
                                            &launch);
    }

    *ok = launch.primary;
    *reinterpret_cast<UnkSpitTarget_l6c1c04*>(track) = launch.aim;
    *p0 = launch.target;
    *p1 = launch.direction;
    *f0 = launch.field_0x28;
    *f1 = launch.field_0x2c;

    f32 side = static_cast<f32>((angles->y > 0.0f) - (angles->y < 0.0f));
    p2->x = cosf(launch.field_0x24) * side;
    p2->y = sinf(launch.field_0x24);
    p2->z = 0.0f;
    *f2 = launch.field_0x24;
}
