// CPoisonFlyDiveAttack's unit (tools/tu_map.py unit 950): the attack's update. By its state it turns the fly toward
// the target, steers the dive, ends the dive once the fly is close to where it dives to or may stop, looks for a hit
// until then, and turns the fly the way its body points at the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::UnkRefPtrMember;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// A direction as the kind-5 block carries it: three words (the floats' bits), as the unit's other
// sources see it.
struct UnkDiveDir_l6325d0 {
    u32 x;
    u32 y;
    u32 z;
};

// The two facings: toward +x and toward -x.
extern const Vector3 g_unk_710164a35c __attribute__((visibility("hidden")));
extern const Vector3 g_unk_710164a368 __attribute__((visibility("hidden")));

// The kind-5 block (game_s2/UnkParams.h) carrying a direction.
struct UnkDiveParams_l6325d0 {
    void** vtable;
    UnkDiveDir_l6325d0 direction;  // 0x8
    bool has_direction;            // 0x14
    u8 pad_0x15[3];
    u32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    UnkDiveParams_l6325d0() {
        field_0x30 = false;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        field_0x18 = 0;
        field_0x1c = true;
    }
};
static_assert(__builtin_offsetof(UnkDiveParams_l6325d0, kind) == 0x34, "UnkDiveParams_l6325d0 layout");

// What the hit test finds: two references, an index, three vectors and the hit's data.
struct UnkDiveHit_l6325d0 {
    UnkRefPtrMember object;
    UnkRefPtrMember other;
    s32 index;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkDiveHit_l6325d0()
        : object{nullptr}, other{nullptr}, index(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f), field_0x38(0), flags(0), field_0x40(0) {}
};

struct UnkPoisonFlyDive_l6325d0 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x2c];
    CVector3D destination;         // 0x3c
    UnkDiveDir_l6325d0 direction;  // 0x48
    s32 state;                     // 0x54
};

struct UnkPoisonFlyDive_b61;
struct UnkPoisonFlyDive_ovb0133;
void CPoisonFlyDiveAttack_SetState(UnkPoisonFlyDive_b61* self, u32 state);
void fn_71006314b4(UnkPoisonFlyDive_ovb0133* self);
struct UnkPoisonFlyDive_l631650;
void fn_7100631650(UnkPoisonFlyDive_l631650* self);
struct UnkDiveAttack_l6328c0;
bool fn_71006328c0(UnkDiveAttack_l6328c0* self);
struct UnkPoisonFlyDiveAttack_l632aac;
struct UnkHit_l632aac;
bool fn_7100632aac(UnkPoisonFlyDiveAttack_l632aac* self, UnkHit_l632aac* out_hit);
struct UnkPoisonFlyDive_l632c8c;
struct UnkDiveHit_l632c8c;
void fn_7100632c8c(UnkPoisonFlyDive_l632c8c* self, UnkDiveHit_l632c8c* hit);

static inline void SetState(UnkPoisonFlyDive_l6325d0* self, u32 state) {
    CPoisonFlyDiveAttack_SetState(reinterpret_cast<UnkPoisonFlyDive_b61*>(self), state);
}

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline const UnkDiveDir_l6325d0& Words(const Vector3& direction) {
    return reinterpret_cast<const UnkDiveDir_l6325d0&>(direction);
}

// Hands the owner's +0x298 the direction to face.
static inline void Face(UnkPoisonFlyDive_l6325d0* self, UnkDiveDir_l6325d0 direction) {
    void* sink = self->owner->field_0x298;
    UnkDiveParams_l6325d0 params;
    params.direction = direction;
    params.has_direction = true;
    fn_71006f4b0c(sink, &params, 1);
}

void fn_71006325d0(UnkPoisonFlyDive_l6325d0* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    switch (self->state) {
    case 1: {
        fn_7100631650(reinterpret_cast<UnkPoisonFlyDive_l631650*>(self));
        UnkActor* target = fn_7100d7c990(self->owner);
        Face(self, Words(target->field_0x44 - self->owner->field_0x44 > 0.0f ? g_unk_710164a35c : g_unk_710164a368));
        SetState(self, 2);
        break;
    }
    case 2:
    case 3: {
        fn_71006314b4(reinterpret_cast<UnkPoisonFlyDive_ovb0133*>(self));
        void* sink = self->owner->field_0x298;
        UnkDiveParams_l6325d0 params;
        params.direction.x = self->direction.x;
        params.direction.y = self->direction.y;
        params.direction.z = self->direction.z;
        params.has_direction = true;
        fn_71006f4b0c(sink, &params, 1);
        break;
    }
    case 4: {
        const Vector3 position = Position(self->owner);
        f32 dx = self->destination.x - position.x;
        f32 dy = self->destination.y - position.y;
        f32 dz = self->destination.z - position.z;
        if (dx * dx + dy * dy + dz * dz <= 10000.0f ||
            fn_71006328c0(reinterpret_cast<UnkDiveAttack_l6328c0*>(self))) {
            SetState(self, 6);
            break;
        }
        UnkDiveHit_l6325d0 hit;
        if (fn_7100632aac(reinterpret_cast<UnkPoisonFlyDiveAttack_l632aac*>(self),
                          reinterpret_cast<UnkHit_l632aac*>(&hit)))
            fn_7100632c8c(reinterpret_cast<UnkPoisonFlyDive_l632c8c*>(self),
                          reinterpret_cast<UnkDiveHit_l632c8c*>(&hit));
        break;
    }
    case 6: {
        const Matrix44& m = fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38));
        Face(self, Words(m.m[2] > 0.0f ? g_unk_710164a35c : g_unk_710164a368));
        break;
    }
    }
}
