// CMorphBallMovement's unit: the ball's contact step, after the character movement's. A hit takes the speed off
// that goes into it, may start or stop sticking, and is followed by a probe for the ground; without one the ball
// starts to fall when nothing is below.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharacterMovement.h"
#include "game/CInputComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU101.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2739.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::math::Vector3;

struct UnkCharacterMovementHit_ovb0021;
struct UnkMoveHitList_ovb0021;
struct UnkMoveContactState_ovb0021;
struct UnkMorphBallMovement_l949b7c;
struct UnkContact_ovb0048;
struct UnkInputComponent_l872690;
struct UnkInputValueList_l872690;
struct UnkMorphBall_l94de1c;
struct UnkBallHit_l94de1c;
struct UnkRefHolder_l0d9774;
struct UnkHolderArg_l0d9774;
struct UnkBallMovement_l94e2f0;

struct UnkTU2508Vec3 {
    f32 x, y, z;
    UnkTU2508Vec3() {}
    UnkTU2508Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkTU2508Vec3(const UnkTU2508Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

void fn_7100977974(UnkCharacterMovementHit_ovb0021* self, UnkMoveHitList_ovb0021* hits, void*, void*, void*,
                   UnkMoveContactState_ovb0021* state);
base::math::Vector3 fn_7100949b7c(UnkMorphBallMovement_l949b7c* self);
base::math::Vector3 fn_71010d252c(bool flag, const UnkContact_ovb0048* contact);
void fn_7100872690(UnkInputComponent_l872690* self, f32 dt, void* arg, const UnkInputValueList_l872690* values,
                   bool a, bool b, bool reset, bool clear);
void fn_710094de1c(UnkMorphBall_l94de1c* self, UnkBallHit_l94de1c* hit);
bool fn_71010d9774(UnkRefHolder_l0d9774* self, UnkHolderArg_l0d9774* arg, bool flag);
UnkTU2508Vec3 fn_7100d4ddb0(f32 target, const UnkTU2508Vec3* a, const UnkTU2508Vec3* b);
void fn_71010db764(char* p0);

__attribute__((visibility("hidden"))) extern char g_unk_71727394b8[];

inline f32 Dot_l94e2f0(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline Vector3 Scaled_l94e2f0(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}
inline Vector3 Opposite_l94e2f0(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}
inline void Subtract_l94e2f0(Vector3& a, const Vector3& b) {
    a = Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

// The cross product, written component by component into the result.
inline Vector3 Cross_l94e2f0(const Vector3& a, const Vector3& b) {
    Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}

inline bool IsNear_l94e2f0(const Vector3& a, const Vector3& b, f32 tolerance) {
    const f32 x = b.x;
    if (!(a.x + tolerance >= x && a.x - tolerance <= x))
        return false;
    const f32 y = b.y;
    if (!(a.y + tolerance >= y && a.y - tolerance <= y))
        return false;
    const f32 z = b.z;
    return a.z - tolerance <= z && a.z + tolerance >= z;
}

// The same with the two tests of z the other way round.
inline bool IsSame_l94e2f0(const Vector3& a, const Vector3& b, f32 tolerance) {
    const f32 x = b.x;
    if (!(a.x + tolerance >= x && a.x - tolerance <= x))
        return false;
    const f32 y = b.y;
    if (!(a.y + tolerance >= y && a.y - tolerance <= y))
        return false;
    const f32 z = b.z;
    return a.z + tolerance >= z && a.z - tolerance <= z;
}

inline bool IsAirMode_l94e2f0(s32 mode) {
    switch (mode) {
    case 2:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}

struct UnkBallTarget_l94e2f0 {
    void** vtable;

    u32 GetLayers() { return reinterpret_cast<u32 (*)(UnkBallTarget_l94e2f0*)>(vtable[0x58 / 8])(this); }
};

struct UnkBallHitObject_l94e2f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
    UnkBallTarget_l94e2f0* target;  // 0x10
};

struct UnkBallHitRef_l94e2f0 {
    UnkBallHitObject_l94e2f0* ptr;

    UnkBallHitRef_l94e2f0() : ptr(nullptr) {}
    ~UnkBallHitRef_l94e2f0() {
        if (UnkBallHitObject_l94e2f0* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkBallHitRef_l94e2f0& operator=(const UnkBallHitRef_l94e2f0& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit, a second reference, an id, the point, the direction into the
// surface and its normal.
struct UnkBallContact_l94e2f0 {
    UnkBallHitRef_l94e2f0 object;
    UnkBallHitRef_l94e2f0 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 into;    // 0x20
    Vector3 normal;  // 0x2c
    u32 field_0x38;
    u32 flags;
    s32 kind;  // 0x40

    UnkBallContact_l94e2f0()
        : id(-1), point(0.0f, 0.0f, 0.0f), into(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0), flags(0),
          kind(0) {}
    inline UnkBallContact_l94e2f0& operator=(const UnkBallContact_l94e2f0& o) {
        if (&o != this) {
            object = o.object;
            field_0x8 = o.field_0x8;
            id = o.id;
            point = o.point;
            into = o.into;
            normal = o.normal;
            field_0x38 = o.field_0x38;
            flags = o.flags;
            kind = o.kind;
        }
        return *this;
    }

    inline bool HasTarget() const { return object.ptr && object.ptr->target; }
    inline UnkBallTarget_l94e2f0* Target() const { return object.ptr ? object.ptr->target : nullptr; }
};
static_assert(sizeof(UnkBallContact_l94e2f0) == 0x48, "UnkBallContact_l94e2f0 layout");

struct UnkBallHitList_l94e2f0 {
    UnkBallContact_l94e2f0* data;
    u64 count;
};

struct UnkBallContext_l94e2f0 {
    u8 pad_0x0[0x50];
    UnkCharacterMovement* movement;  // 0x50
};

// The contact state of one step.
struct UnkBallStep_l94e2f0 {
    u8 pad_0x0[0x20];
    Vector3 velocity;  // 0x20
    Vector3 slide;     // 0x2c
    Vector3 position;  // 0x38
    u8 pad_0x44[0x960 - 0x44];
    UnkBallContact_l94e2f0 hit;  // 0x960
};
static_assert(__builtin_offsetof(UnkBallStep_l94e2f0, hit) == 0x960, "layout");

struct UnkBallActor_l94e2f0 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent_l872690* input;  // 0x1d8
};

// What slot 0x3d8 tells of a hit: bit 0 that it is no plain ground, bit 2 that the ball may roll on it anyway.
struct UnkBallHitInfo_l94e2f0 {
    u32 flags;
    u32 field_0x4[2];

    UnkBallHitInfo_l94e2f0() {}
    UnkBallHitInfo_l94e2f0(const UnkBallHitInfo_l94e2f0& o);

    inline bool IsSteep() const { return flags & 1; }
    inline bool IsRollable() const { return flags & 4; }
};

struct UnkBallMovement_l94e2f0 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallActor_l94e2f0* actor;  // 0x30
    u8 pad_0x38[8];
    Vector3 input;  // 0x40
    u8 pad_0x4c[0xf9 - 0x4c];
    bool falling;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkBallContact_l94e2f0 floor;  // 0x128
    u8 pad_0x170[0x3a8 - 0x170];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[3];
    f32 field_0x3ac;
    u8 pad_0x3b0[0x3d0 - 0x3b0];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x2288 - 0x3d4];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x23d4 - 0x228c];
    bool field_0x23d4;
    bool field_0x23d5;
    u8 pad_0x23d6[0x23e0 - 0x23d6];
    u8 input_values[0x2478 - 0x23e0];  // 0x23e0
    f32 field_0x2478;
    u8 pad_0x247c[4];
    s32 field_0x2480;
    u8 pad_0x2484[5];
    bool field_0x2489;
    u8 pad_0x248a[2];
    Vector3 heading;  // 0x248c
    u8 pad_0x2498[0x24d0 - 0x2498];
    UnkBallContact_l94e2f0 last_floor;  // 0x24d0
    bool field_0x2518;
    u8 pad_0x2519[7];
    f32 stick_timer;  // 0x2520
    f32 stick_time;   // 0x2524
    u8 pad_0x2528[4];
    bool field_0x252c;
    u8 pad_0x252d[0x2538 - 0x252d];
    bool landed;  // 0x2538
    u8 pad_0x2539[2];
    bool field_0x253b;
    u8 pad_0x253c[4];
    bool hard_landing;  // 0x2540
    u8 pad_0x2541[0x2550 - 0x2541];
    Vector3 field_0x2550;
    u8 pad_0x255c[0x2590 - 0x255c];
    CFilePathStrId impact_fx;       // 0x2590
    CFilePathStrId hard_impact_fx;  // 0x2598
    u8 pad_0x25a0[0x25e0 - 0x25a0];
    Vector3 field_0x25e0;
    u8 pad_0x25ec[0x25f4 - 0x25ec];
    Vector3 field_0x25f4;

    void vf_0x218(UnkBallContact_l94e2f0* hit) {
        reinterpret_cast<void (*)(UnkBallMovement_l94e2f0*, UnkBallContact_l94e2f0*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x220() { reinterpret_cast<void (*)(UnkBallMovement_l94e2f0*)>(vtable[0x220 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkBallMovement_l94e2f0*)>(vtable[0x260 / 8])(this); }
    f32 vf_0x290() { return reinterpret_cast<f32 (*)(UnkBallMovement_l94e2f0*)>(vtable[0x290 / 8])(this); }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkBallMovement_l94e2f0*)>(vtable[0x2b8 / 8])(this); }
    void vf_0x380() { reinterpret_cast<void (*)(UnkBallMovement_l94e2f0*)>(vtable[0x380 / 8])(this); }
    UnkBallHitInfo_l94e2f0 vf_0x3d8(UnkBallContact_l94e2f0* hit) {
        return reinterpret_cast<UnkBallHitInfo_l94e2f0 (*)(UnkBallMovement_l94e2f0*, UnkBallContact_l94e2f0*)>(
            vtable[0x3d8 / 8])(this, hit);
    }

    inline void SetFalling(bool value) {
        if (falling != value) {
            falling = value;
            vf_0x260();
        }
    }
    inline void SetGrounded(bool value) {
        if (grounded != value) {
            grounded = value;
            vf_0x2b8();
        }
    }

    // Whether the hit is one the movement passes over.
    inline bool Ignores(UnkBallContact_l94e2f0* hit) {
        u64 result = 0;
        return fn_71010d9638(reinterpret_cast<UnkMove_b152*>(this), reinterpret_cast<UnkHitInfo_b152*>(hit), &result);
    }

    inline bool IsFalling() const { return falling; }
    inline bool IsIdle() const { return IsSame_l94e2f0(input, Vector3(0.0f, 0.0f, 0.0f), 0.001f); }

    // Whether the ball still sticks to the floor it was on.
    inline bool IsSticking() const {
        if (stick_timer <= 0.0f)
            return false;
        if (!field_0x252c)
            return true;
        return floor.HasTarget() && last_floor.HasTarget() && IsNear_l94e2f0(floor.normal, last_floor.normal, 0.1f);
    }

    // The ball's sideways direction for its mode.
    inline Vector3 SideDirection() {
        switch (mode) {
        case 1:
            return fn_71010d252c(falling, reinterpret_cast<const UnkContact_ovb0048*>(&floor));
        case 2:
        case 4:
        case 5:
            return Cross_l94e2f0(fn_7100949b7c(reinterpret_cast<UnkMorphBallMovement_l949b7c*>(this)),
                                 Vector3(0.0f, 0.0f, 1.0f));
        case 3:
            return Cross_l94e2f0(field_0x2550, Vector3(0.0f, 0.0f, 1.0f));
        default:
            return Vector3(1.0f, 0.0f, 0.0f);
        }
    }

    // Where the ground is looked for: into the floor while on a wall or ceiling, else down.
    inline Vector3 ProbeDirection(s32 current_mode) const {
        if (((IsAirMode_l94e2f0(current_mode) && !IsSticking()) || mode == 3) && floor.HasTarget())
            return floor.into;
        return Vector3(0.0f, -1.0f, 0.0f);
    }

    // Leaves the mode the ball is in.
    inline void Stop() {
        if (mode == 1) {
            if (landed)
                landed = false;
        } else {
            fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(this), 1, 1, 1);
        }
    }
    inline void SetMode(s32 value) {
        if (mode != value)
            fn_710093efdc(reinterpret_cast<UnkBallMode_l93efdc*>(this), value, 0, 1);
    }

};
static_assert(__builtin_offsetof(UnkBallMovement_l94e2f0, field_0x23d4) == 0x23d4, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l94e2f0, heading) == 0x248c, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l94e2f0, field_0x2518) == 0x2518, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l94e2f0, hard_landing) == 0x2540, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l94e2f0, field_0x25f4) == 0x25f4, "layout");

inline UnkModelManager* ModelManager_l94e2f0() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

inline void SpawnEffect_l94e2f0(UnkModelManager* manager, const CFilePathStrId* effect, Vector3 position,
                                Vector3 rotation, Vector3 scale) {
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, effect, false, true)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

void fn_710094e2f0(UnkBallMovement_l94e2f0* self, UnkMoveHitList_ovb0021* hits, UnkBallContext_l94e2f0* context,
                   void* arg3, void* arg4, UnkBallStep_l94e2f0* step) {
    fn_7100977974(reinterpret_cast<UnkCharacterMovementHit_ovb0021*>(self), hits, context, arg3, arg4,
                  reinterpret_cast<UnkMoveContactState_ovb0021*>(step));
    if (self->hard_landing && !step->hit.HasTarget())
        step->hit = self->floor;

    if (step->hit.HasTarget()) {
        UnkBallContact_l94e2f0& hit = step->hit;
        if (self->mode == 1 && !self->Ignores(&hit)) {
            f32 speed = Dot_l94e2f0(self->field_0x25f4, hit.into);
            speed = speed < 0.0f ? 0.0f : speed;
            if (speed > 800.0f) {
                Vector3 push = Scaled_l94e2f0(hit.into, speed * 0.05f);
                Subtract_l94e2f0(step->slide, push);
                Subtract_l94e2f0(step->velocity, push);
            }
        }

        Vector3 side = self->SideDirection();
        self->heading = Scaled_l94e2f0(side, self->input.x);
        u32 layers = hit.object.ptr->target->GetLayers();
        if ((self->mask & layers) || (hit.object.ptr->target->GetLayers() & 0x40)) {
            switch (self->mode) {
            case 1:
                self->vf_0x218(&hit);
                break;
            case 2:
            case 4:
            case 5:
                if (self->hard_landing || (hit.object.ptr->target->GetLayers() & 0x40)) {
                    if (self->field_0x2480 == 0xe && self->field_0x2478 > -1.1920929e-7f) {
                        step->slide.x = 0.0f;
                        step->slide.y = -400.0f;
                        step->velocity = step->slide;
                    }
                    self->Stop();
                    self->landed = false;
                    self->hard_landing = false;
                    f32 time = self->stick_time;
                    self->stick_timer = time;
                    self->field_0x252c = false;
                    fn_7100872690(self->actor->input, time, g_unk_71727394b8,
                                  reinterpret_cast<const UnkInputValueList_l872690*>(self->input_values), true, true, false,
                                  false);
                }
                break;
            case 3:
                if (hit.HasTarget() && Dot_l94e2f0(hit.normal, self->heading) <= 0.0f) {
                    fn_710094de1c(reinterpret_cast<UnkMorphBall_l94de1c*>(self),
                                  reinterpret_cast<UnkBallHit_l94de1c*>(step));
                    if (self->mode == 1 && hit.normal.y < 0.7f) {
                        self->field_0x2518 = false;
                        self->vf_0x220();
                        goto contact_done;
                    }
                }
                break;
            }
        }

        bool was_falling = self->IsFalling();
        if (self->mode == 1 && !self->landed && !self->Ignores(&hit))
            self->SetFalling(false);

        UnkBallContact_l94e2f0 ground;
        bool found = self->field_0x2518 && !self->IsSticking();
        if (!found) {
            UnkCharacterMovement* movement = context->movement;
            const s32 mode = self->mode;
            u32 probe_mask = self->mask;
            const Vector3* position = &step->position;
            Vector3 direction = self->ProbeDirection(mode);
            found = fn_7100977e50(movement, self->vf_0x290(), 20.0f, FLT_MAX, 0.0f, probe_mask,
                                  reinterpret_cast<const base::math::CVector3D*>(position), nullptr,
                                  reinterpret_cast<UnkCollisionHit*>(&ground),
                                  reinterpret_cast<const base::math::CVector3D*>(&direction));
        }
        bool on_ground = false;
        if (found && !self->Ignores(&ground)) {
            UnkBallHitInfo_l94e2f0 info = self->vf_0x3d8(&ground);
            on_ground = !info.IsSteep() || info.IsRollable();
        }
        if (on_ground) {
            if (self->field_0x23d4) {
                self->field_0x23d4 = false;
                self->field_0x2489 = true;
                fn_7100872858(self->actor->input, g_unk_71727394b8);
            }
            if (self->field_0x253b && self->field_0x23d5) {
                // No speed is left, and an effect shows where the ball hit.
                step->velocity = Vector3(0.0f, 0.0f, 0.0f);
                step->slide = Vector3(0.0f, 0.0f, 0.0f);
                Vector3 normal = Opposite_l94e2f0(hit.into);
                bool strong = (hit.flags & 0x40) != 0;
                s32 kind = hit.kind;
                bool hard = kind == 0xe && strong;
                self->hard_landing = self->mode == 1 ? false : kind == 0xf && strong;
                f32 angle = atan2f(1.0f, 0.0f) - atan2f(normal.y, -normal.x);
                SpawnEffect_l94e2f0(ModelManager_l94e2f0(), hard ? &self->hard_impact_fx : &self->impact_fx, hit.point,
                                    Vector3(0.0f, 0.0f, angle), Vector3(0.5f, 0.5f, 0.5f));
                self->field_0x23d5 = false;
            }
            self->SetFalling(false);
        }
        self->SetGrounded(on_ground);

        self->heading = step->velocity;
        if (was_falling && self->grounded) {
            self->vf_0x380();
            if (!self->falling && self->floor.HasTarget() &&
                (self->grounded || (self->field_0x3ac == 0.0f && !self->IsIdle()))) {
                Vector3 along = self->SideDirection();
                const UnkTU2508Vec3* axis = reinterpret_cast<const UnkTU2508Vec3*>(&along);
                step->slide = reinterpret_cast<const Vector3&>(static_cast<const UnkTU2508Vec3&>(fn_7100d4ddb0(
                    Dot_l94e2f0(step->slide, side), reinterpret_cast<const UnkTU2508Vec3*>(&step->slide), axis)));
                step->velocity = reinterpret_cast<const Vector3&>(static_cast<const UnkTU2508Vec3&>(fn_7100d4ddb0(
                    Dot_l94e2f0(step->velocity, side), reinterpret_cast<const UnkTU2508Vec3*>(&step->velocity), axis)));
            }
        }
        if (on_ground)
            fn_71010d9774(reinterpret_cast<UnkRefHolder_l0d9774*>(self),
                          reinterpret_cast<UnkHolderArg_l0d9774*>(self->floor.Target()), false);
    } else if (!self->falling && !IsAirMode_l94e2f0(self->mode)) {
        UnkBallContact_l94e2f0 ground;
        bool on_ground = false;
        bool found;
        {
            UnkCharacterMovement* movement = context->movement;
            u32 probe_mask = self->mask;
            const Vector3* position = &step->position;
            Vector3 direction(0.0f, -1.0f, 0.0f);
            found = fn_7100977e50(movement, self->vf_0x290(), 40.0f, FLT_MAX, 0.0f, probe_mask,
                                  reinterpret_cast<const base::math::CVector3D*>(position), nullptr,
                                  reinterpret_cast<UnkCollisionHit*>(&ground),
                                  reinterpret_cast<const base::math::CVector3D*>(&direction));
        }
        if (found) {
            UnkBallHitInfo_l94e2f0 info = self->vf_0x3d8(&ground);
            on_ground = !info.IsSteep() || info.IsRollable();
        }
        self->SetGrounded(on_ground);
        if (!self->grounded) {
            self->SetFalling(true);
            self->vf_0x220();
        }
    }

contact_done:
    if (self->floor.HasTarget()) {
        if (self->mode == 2 && (self->floor.object.ptr->target->GetLayers() & 0x8000))
            self->SetMode(5);
        self->field_0x25e0 = reinterpret_cast<const Vector3&>(g_unk_710164779c);
        const UnkBallHitList_l94e2f0* list = reinterpret_cast<const UnkBallHitList_l94e2f0*>(hits);
        const UnkBallContact_l94e2f0* end = list->data + list->count;
        for (const UnkBallContact_l94e2f0* it = list->data; it != end; ++it) {
            const Vector3& into = self->floor.into;
            if (into.x - 0.001f > it->into.x || into.x + 0.001f < it->into.x || into.y - 0.001f > it->into.y ||
                into.y + 0.001f < it->into.y || into.z - 0.001f > it->into.z || into.z + 0.001f < it->into.z)
                self->field_0x25e0 = it->into;
        }
    }
    if (self->mode != 5)
        fn_71010db764(reinterpret_cast<char*>(self));
}
