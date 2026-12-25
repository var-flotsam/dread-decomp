// CMorphBallMovement's unit: what the ball does with the contacts of a step. Hands them to the base and to
// the owner's abilities, keeps the last contact when the step has none, and lands the ball on the contact, on
// the surface it just jumped from or on the ground it finds by probing; without a contact it probes for the
// ground and leaves the ground when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkTU2689.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkBallMovement_l948124;
struct UnkMove_b152;
struct UnkHitInfo_b152;

struct UnkSpanArg_b152 {
    const void* data;
    u64 count;
};

void fn_71010dc54c(UnkMove_b152* self, UnkSpanArg_b152* span);
void fn_71002fdf5c(void* obj, void* arg);
void fn_7100948124(UnkBallMovement_l948124* self);

// A counted reference to a weak handle, released through the handle's virtual 0x10.
struct UnkHitRef_l94f238 {
    WeakHandle* ptr;

    UnkHitRef_l94f238() : ptr(nullptr) {}
    ~UnkHitRef_l94f238() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkHitRef_l94f238& operator=(const UnkHitRef_l94f238& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
    bool IsAlive() const { return ptr && ptr->target; }
};

// The collision hit fn_7100977e50 fills in (0x48 bytes).
struct UnkHit_l94f238 {
    UnkHitRef_l94f238 object;
    UnkHitRef_l94f238 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 direction;  // 0x20
    Vector3 normal;     // 0x2c
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkHit_l94f238()
        : id(-1), point(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          field_0x3c(0), field_0x40(0) {}

    UnkHit_l94f238& operator=(const UnkHit_l94f238& o) {
        if (&o != this) {
            object = o.object;
            field_0x8 = o.field_0x8;
            id = o.id;
            point = o.point;
            direction = o.direction;
            normal = o.normal;
            field_0x38 = o.field_0x38;
            field_0x3c = o.field_0x3c;
            field_0x40 = o.field_0x40;
        }
        return *this;
    }
};
static_assert(sizeof(UnkHit_l94f238) == 0x48, "layout");

// The step's result: the position reached, the shapes touched and the contact.
struct UnkStepResult_l94f238 {
    u8 pad_0x0[0x38];
    CVector3D position;  // 0x38
    u8 pad_0x44[0x58 - 0x44];
    u32 count;    // 0x58
    u8 data[4];   // 0x5c, more than one
    u8 pad_0x60[0x960 - 0x60];
    UnkHit_l94f238 contact;  // 0x960
};

struct UnkStepArgs_l94f238 {
    u8 pad_0x0[0x50];
    UnkCharacterMovement* movement;  // 0x50
};

struct UnkBallOwner_l94f238 {
    u8 pad_0x0[0x2e0];
    void* abilities;  // 0x2e0
};

struct UnkBallContacts_l94f238 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallOwner_l94f238* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    UnkHit_l94f238 contact;  // 0x128
    u8 pad_0x170[0x3a8 - 0x170];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x3d0 - 0x3a9];
    u32 mask;  // 0x3d0
    u8 pad_0x3d4[0x2288 - 0x3d4];
    u32 mode;  // 0x2288
    u8 pad_0x228c[0x23d4 - 0x228c];
    bool jumping;  // 0x23d4
    u8 pad_0x23d5[0x2489 - 0x23d5];
    bool landed;  // 0x2489
    u8 pad_0x248a[0x24d0 - 0x248a];
    UnkHit_l94f238 ground;  // 0x24d0
    bool has_ground;        // 0x2518
    u8 pad_0x2519[0x2520 - 0x2519];
    f32 leave_time;  // 0x2520
    u8 pad_0x2524[0x252c - 0x2524];
    bool left_contact;  // 0x252c
    u8 pad_0x252d[0x2540 - 0x252d];
    bool keep_contact;  // 0x2540

    void vf_0x218(UnkHit_l94f238* hit) {
        reinterpret_cast<void (*)(UnkBallContacts_l94f238*, UnkHit_l94f238*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x220() { reinterpret_cast<void (*)(UnkBallContacts_l94f238*)>(vtable[0x220 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkBallContacts_l94f238*)>(vtable[0x260 / 8])(this); }
    f32 vf_0x290() { return reinterpret_cast<f32 (*)(UnkBallContacts_l94f238*)>(vtable[0x290 / 8])(this); }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkBallContacts_l94f238*)>(vtable[0x2b8 / 8])(this); }
    void vf_0x408(UnkSpanArg_b152* span, void* arg, UnkStepResult_l94f238* result) {
        reinterpret_cast<void (*)(UnkBallContacts_l94f238*, UnkSpanArg_b152*, void*, UnkStepResult_l94f238*)>(
            vtable[0x408 / 8])(this, span, arg, result);
    }

    void SetGrounded(bool value) {
        if (grounded != value) {
            grounded = value;
            vf_0x2b8();
        }
    }
    void SetAirborne(bool value) {
        if (airborne != value) {
            airborne = value;
            vf_0x260();
        }
    }
    bool HoldsSurface() const { return mode == 2 || mode == 4 || mode == 5; }
};
static_assert(__builtin_offsetof(UnkBallContacts_l94f238, ground) == 0x24d0, "layout");
static_assert(__builtin_offsetof(UnkBallContacts_l94f238, keep_contact) == 0x2540, "layout");

static inline bool IsClose(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

static inline bool IsClose(const Vector3& a, const Vector3& b) {
    return IsClose(a.x, b.x) && IsClose(a.y, b.y) && IsClose(a.z, b.z);
}

// Whether the ball is still leaving the surface it jumped from, with the ground it kept.
static inline bool IsLeaving(const UnkBallContacts_l94f238* self, const UnkHit_l94f238* ground) {
    if (self->leave_time <= 0.0f)
        return false;
    if (self->left_contact)
        return self->contact.object.IsAlive() && ground->object.IsAlive() &&
               IsClose(self->contact.normal, ground->normal);
    return true;
}

// Whether the ball may stand on the ground it kept.
static inline bool IsOnGround(const UnkBallContacts_l94f238* self) {
    return self->has_ground && !IsLeaving(self, &self->ground);
}

static inline bool ProbeGround(UnkBallContacts_l94f238* self, UnkCharacterMovement* movement, const CVector3D* position,
                               u32 mask, UnkHit_l94f238* ground) {
    Vector3 dir = ((self->HoldsSurface() && !IsLeaving(self, ground)) || self->mode == 3) &&
                          self->contact.object.IsAlive()
                      ? self->contact.direction
                      : Vector3(0.0f, -1.0f, 0.0f);
    return fn_7100977e50(movement, self->vf_0x290(), 20.0f, 3.4028235e38f, 0.0f, mask, position, nullptr,
                         reinterpret_cast<UnkCollisionHit*>(ground), reinterpret_cast<const CVector3D*>(&dir));
}

void fn_710094f238(UnkBallContacts_l94f238* self, UnkStepArgs_l94f238* args, void* arg,
                   UnkStepResult_l94f238* result) {
    {
        UnkSpanArg_b152 span = {result->data, result->count};
        fn_71010dc54c(reinterpret_cast<UnkMove_b152*>(self), &span);
        span = {result->data, result->count};
        self->vf_0x408(&span, arg, result);
    }
    if (void* abilities = self->owner->abilities)
        fn_71002fdf5c(abilities, result);

    if (self->keep_contact && !result->contact.object.IsAlive())
        result->contact = self->contact;

    if (result->contact.object.IsAlive()) {
        if (IsOnGround(self) || ProbeGround(self, args->movement, &result->position, self->mask, &self->ground)) {
            if (self->jumping) {
                self->jumping = false;
                self->landed = true;
            }
            self->SetAirborne(false);
            self->SetGrounded(true);
            if (self->has_ground) {
                u64 info = 0;
                if (!fn_71010d9638(reinterpret_cast<UnkMove_b152*>(self),
                                   reinterpret_cast<UnkHitInfo_b152*>(&self->ground), &info)) {
                    fn_7100948124(reinterpret_cast<UnkBallMovement_l948124*>(self));
                    self->vf_0x218(&self->ground);
                }
            }
        } else {
            self->SetGrounded(false);
        }
    } else if (!self->airborne && !self->HoldsSurface()) {
        UnkHit_l94f238 hit;
        UnkCharacterMovement* movement = args->movement;
        const CVector3D* position = &result->position;
        u32 mask = self->mask;
        Vector3 dir(0.0f, -1.0f, 0.0f);
        self->SetGrounded(fn_7100977e50(movement, self->vf_0x290(), 40.0f, 3.4028235e38f, 0.0f, mask,
                                        position, nullptr, reinterpret_cast<UnkCollisionHit*>(&hit),
                                        reinterpret_cast<const CVector3D*>(&dir)));
        if (!self->grounded) {
            self->SetAirborne(true);
            self->vf_0x220();
        }
    }
}
