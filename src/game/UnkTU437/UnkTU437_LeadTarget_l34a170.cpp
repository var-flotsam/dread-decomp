// Unit 437 (CAimComponent by its hint): aims at the locked target. Takes the target's position, leads it by the motion
// it makes while a shot travels to it when `lead` asks for that, then turns the aim toward the point over `dt`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/CountedRef.h"
#include "base/UnkAtExit.h"
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/CreateAndCacheResourceOnLookupMiss.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU0.h"
#include "game/UnkTU344.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCharClassMissileMovement.h"
#include "reflected/CGun.h"
#include "reflected/CMovementComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkStruct_71729cf280;
extern UnkStruct_71729cf280 g_tunable_shot_manager;

extern CStrId g_unk_71726a4698;  // the "MOVEMENT" component kind's id, built on first use
extern u64 g_unk_71726a46a0;     // its guard
extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

struct UnkAim_b49;
struct UnkAimActor_b49;
struct UnkAimActor_l3520bc;
struct UnkAimTurn_ovb0198g;
struct UnkMotionSelf_l3519c0;
struct UnkMotionOwner_l3519c0;
struct UnkActorDef345;
struct UnkActorDefEntry345;

UnkActorDefEntry345* fn_7100255368(const UnkActorDef345* self, const u64* id);
base::math::Vector3 CAimComponent_GetActorTargetPosition(UnkAim_b49* self, UnkAimActor_b49* actor);
base::math::Vector3 fn_71003520bc(UnkNoArg, UnkAimActor_l3520bc* actor, const base::math::Vector3* fallback);
base::math::Vector3 fn_71003519c0(UnkMotionSelf_l3519c0* self, UnkMotionOwner_l3519c0* owner, f32 dt);
void TurnAimAngleTowardTargetWithBandSpeed(UnkAimUpdate_b49* self, f32 dt, f32 value);

// An angle in radians.
struct UnkAngle_l34a170 {
    f32 radians;
};

struct UnkLeadActor_l34a170 {
    u8 pad_0x0[0x38];
    f32 matrix[16];  // 0x38
    u8 pad_0x78[0x178];
    CMovementComponent* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    void* guns;  // 0x2a8

    Vector3 Position() const { return Vector3(matrix[3], matrix[7], matrix[11]); }
};
static_assert(__builtin_offsetof(UnkLeadActor_l34a170, guns) == 0x2a8, "layout");

// The counted holder of the aimed actor.
struct UnkLeadHeld_l34a170 : base::RefCounted {
    UnkLeadActor_l34a170* actor;  // 0x10
};

// The aim record at +0x580 of the component.
struct UnkLeadRecord_l34a170 {
    UnkAngle_l34a170 angle;   // 0x0
    UnkAngle_l34a170 target;  // 0x4
    UnkAngle_l34a170 wanted;  // 0x8
    u8 pad_0xc[0x18];
    Vector3 point;  // 0x24, the point aimed at
    u8 pad_0x30[0x18];
    base::CountedRef held;  // 0x48
};
static_assert(__builtin_offsetof(UnkLeadRecord_l34a170, held) == 0x48, "layout");

struct UnkLeadTunable_l34a170 {
    u8 pad_0x0[0x68];
    f32 speed;  // 0x68
};

struct UnkLeadAim_l34a170 {
    u8 pad_0x0[0x30];
    UnkLeadActor_l34a170* owner;  // 0x30
    u8 pad_0x38[0x278];
    UnkLeadTunable_l34a170* tunable;  // 0x2b0
    u8 pad_0x2b8[0x8];
    f32 band_lo;  // 0x2c0
    f32 band_hi;  // 0x2c4
    u8 pad_0x2c8[0x2b8];
    UnkLeadRecord_l34a170 record;  // 0x580
    u8 pad_0x5d0[0xb0];
    base::CountedRef target;  // 0x680
};
static_assert(__builtin_offsetof(UnkLeadAim_l34a170, record) == 0x580, "layout");
static_assert(__builtin_offsetof(UnkLeadAim_l34a170, target) == 0x680, "layout");

struct UnkLeadTrackInfo_l34a170 {
    u8 pad_0x0[0x14];
    s32 field_0x14;
};

// The shot manager's tunable, as far as this reads it.
struct UnkLeadShotTunable_l34a170 {
    u8 pad_0x0[0x22b8];
    f32 speed;  // 0x22b8
};

static inline UnkLeadActor_l34a170* HeldActor_l34a170(const base::CountedRef& ref) {
    auto* held = static_cast<UnkLeadHeld_l34a170*>(ref.ptr);
    return held ? held->actor : nullptr;
}

static inline const CStrId& MovementKind_l34a170() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a46a0), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a46a0)) {
            CStrId_Construct(&g_unk_71726a4698, "MOVEMENT", true);
            __cxa_atexit(CStrId_Destroy, &g_unk_71726a4698, g_unk_7101a19000);
            __cxa_guard_release(&g_unk_71726a46a0);
        }
    }
    return g_unk_71726a4698;
}

// The missile movement of the actor definition the gun shoots, null when it shoots something else.
static inline const CCharClassMissileMovement* MissileOf_l34a170(const CStrId& projectile) {
    UnkSpawnDefRef_b52 def = fn_710119396c(g_unk_71726a0220, &projectile);
    auto* movement = reinterpret_cast<base::reflection::ReflectedObject*>(fn_7100255368(
        reinterpret_cast<const UnkActorDef345*>(def.ptr), reinterpret_cast<const u64*>(&MovementKind_l34a170())));
    if (movement && !fn_710009d50c(movement->refl_GetDynamicClass(), CCharClassMissileMovement::refl_GetClass()))
        movement = nullptr;
    return reinterpret_cast<const CCharClassMissileMovement*>(movement);
}

static inline Vector3 Scaled_l34a170(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// The vector without its last 50 units.
static inline Vector3 Shortened_l34a170(const Vector3& v) {
    Vector3 direction = v;
    f32 length = Length(direction);
    direction.x /= length;
    direction.y /= length;
    direction.z /= length;
    return direction * fmaxf(length + -50.0f, 0.0f);
}

static inline Vector3 Motion_l34a170(UnkLeadAim_l34a170* self, f32 time) {
    return fn_71003519c0(reinterpret_cast<UnkMotionSelf_l3519c0*>(self),
                         reinterpret_cast<UnkMotionOwner_l3519c0*>(HeldActor_l34a170(self->record.held)), time);
}

// Turns the angle toward its target at `speed`, taking the short way round and stopping on the target.
static inline void Turn_l34a170(UnkLeadRecord_l34a170* record, const UnkLeadTunable_l34a170* tunable, f32 dt) {
    f32 x;
    if (dt < 0.0f) {
        record->angle = record->target;
        x = record->angle.radians;
    } else {
        f32 speed = tunable->speed;
        f32 y = record->target.radians;
        f32 target = y < 0.0f ? y + 6.2831855f : y;
        x = record->angle.radians;
        if (x < 0.0f) {
            x += 6.2831855f;
            record->angle.radians = x;
        }
        f32 diff = target - x;
        if (diff > 3.1415927f)
            target = y + -6.2831855f;
        else if (diff < -3.1415927f)
            target = y + 6.2831855f;
        if (x < target) {
            x = speed * dt + x;
            record->angle.radians = x;
            if (x > target) {
                x = target;
                record->angle.radians = target;
            }
        } else if (x > target) {
            x = x - speed * dt;
            record->angle.radians = x;
            if (x < target) {
                x = target;
                record->angle.radians = target;
            }
        }
    }
    record->angle.radians = fn_710007a1d0(x);
}

// Moves an angle inside the component's band of invalid angles to the band's nearer end.
static inline void LeaveBand_l34a170(const UnkLeadAim_l34a170* self, UnkAngle_l34a170& angle) {
    if (self->band_lo >= 0.0f && self->band_hi >= 0.0f) {
        f32 radians = angle.radians;
        f32 middle = self->band_lo + (self->band_hi - self->band_lo) * 0.5f;
        if (radians > self->band_lo && radians < middle)
            angle.radians = self->band_lo;
        else if (radians >= middle && radians < self->band_hi)
            angle.radians = self->band_hi;
    }
}

static const u64 kTrack_l34a170 = 0xf4061ff25a2163d6;

void fn_710034a170(UnkAimUpdate_l351830* component, f32 dt, bool lead) {
    auto* self = reinterpret_cast<UnkLeadAim_l34a170*>(component);
    auto* turn = reinterpret_cast<UnkAimTurn_ovb0198g*>(component);
    if (!HeldActor_l34a170(self->target))
        return;
    UnkLeadRecord_l34a170* record = &self->record;
    fn_710031d208(&record->held, &self->target);
    fn_7100347bd8(turn, 0.0f, &record->angle.radians);
    Vector3 position = CAimComponent_GetActorTargetPosition(
        reinterpret_cast<UnkAim_b49*>(self), reinterpret_cast<UnkAimActor_b49*>(HeldActor_l34a170(self->target)));
    record->point = position;

    UnkLeadActor_l34a170* actor = lead ? HeldActor_l34a170(record->held) : nullptr;
    if (actor && actor->animation) {
        CMovementComponent* movement = actor->movement;
        auto* info = static_cast<UnkLeadTrackInfo_l34a170*>(fn_7101177d2c(actor->animation, kTrack_l34a170));
        if (info && info->field_0x14 != 1) {
            auto* gun = static_cast<CGun*>(fn_710083cd30(static_cast<UnkComponent_710035131c*>(self->owner->guns)));
            const CCharClassMissileMovement* missile = nullptr;
            bool is_missile = false;
            if (gun->projectile_def.data != &g_string_pool->empty) {
                missile = MissileOf_l34a170(gun->projectile_def);
                if (missile) {
                    if (UnkLeadActor_l34a170* held = HeldActor_l34a170(record->held))
                        record->point =
                            fn_71003520bc(UnkNoArg(), reinterpret_cast<UnkAimActor_l3520bc*>(held), &position);
                    is_missile = true;
                }
            }
            if (movement && movement->in_air) {
                // Moves the point by the motion the actor makes until a shot reaches it.
                f32 speed = is_missile
                                ? missile->fInitialSpeed
                                : reinterpret_cast<const UnkLeadShotTunable_l34a170&>(g_tunable_shot_manager).speed;
                Vector3 way = Shortened_l34a170(self->owner->Position() - record->point);
                f32 inverse = 1.0f / speed;
                f32 time = Length(Scaled_l34a170(inverse, way));
                Vector3 motion = Motion_l34a170(self, time);
                f32 moved = LengthSq(motion);
                if (time < 0.2f && moved > 225.0f) {
                    way = Shortened_l34a170(self->owner->Position() - (motion + record->point));
                    motion = Motion_l34a170(self, Length(Scaled_l34a170(inverse, way)));
                }
                record->point.x = motion.x + record->point.x;
                record->point.y = motion.y + record->point.y;
                record->point.z = motion.z + record->point.z;
            }
        }
    }

    fn_71003493d8(turn, &record->angle.radians, 0.0f);
    if (dt >= 0.0f)
        Turn_l34a170(record, self->tunable, dt);
    else
        record->angle = record->target;
    UnkAngle_l34a170 angle = {record->angle.radians + 0.0f};
    LeaveBand_l34a170(self, angle);
    record->wanted = angle;
    TurnAimAngleTowardTargetWithBandSpeed(reinterpret_cast<UnkAimUpdate_b49*>(self), dt, record->wanted.radians);
}
