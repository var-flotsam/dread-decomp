// Unit 2573 (no reliable name): reports what an attack did to an actor: works out the kind of hit, keeps the hit on
// the attack's list and, the first time this actor takes a hit of this kind, starts the explosion effect and tells
// the attack's owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkHitInfo.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

struct UnkAttackData_b0258e;
struct UnkHitActor_b0258e;
struct UnkHitActor_ecee50;
struct UnkHitAttack_ecee50;
struct UnkHitInfo_ecee50;
struct UnkHitOwner_lece654;
struct UnkHitActor_lece654;
struct UnkRefRecord10Vec_b0011;
struct UnkShotManager_ed64dc;

s32 fn_7100ecdf00(UnkAttackData_b0258e* a, UnkHitActor_b0258e* actor, void*, const u32* pos, const u32* dir, u8* out);
void fn_7100ece654(UnkHitOwner_lece654* self, UnkHitActor_lece654* actor, const UnkHitInfo* info);
void fn_7100ecf4c8(UnkRefRecord10Vec_b0011* self, u32 n);
void CShotManager_StartExplosionEffect(UnkShotManager_ed64dc* self, const void* a, const void* b, u32, u32 type, u32, u32 variant);

// The callee's fourth argument is the scale (its own file declares a word there).
typedef void (*StartExplosionEffectFn_lece124)(UnkShotManager_ed64dc* self, const Vector3* position,
                                               const Vector3* rotation, const Vector3* scale, u32 type, u32, u32 variant);

// What a hit did (the values' names are not known).
enum : s32 {
    UnkHitKind_1_lece124 = 1,
    UnkHitKind_2_lece124 = 2,
    UnkHitKind_6_lece124 = 6,
    UnkHitKind_7_lece124 = 7,
    UnkHitKind_8_lece124 = 8,
    UnkHitKind_11_lece124 = 11,
    UnkHitKind_12_lece124 = 12,
};

struct UnkHitLife_lece124 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkHitActor_lece124 {
    u8 pad_0x0[0x1b8];
    UnkHitLife_lece124* life;  // 0x1b8
    u8 pad_0x1c0[0x80];
    void* field_0x240;

    bool IsInState2() const { return field_0x240 && life && life->state == 2; }
};

// A kind of hit an actor has already taken.
struct UnkTakenHit_lece124 {
    UnkRefPtr actor;
    s32 kind;

    UnkTakenHit_lece124(const UnkRefPtr& actor, s32 kind) : actor(actor), kind(kind) {}

    UnkWeakTarget* Actor() const {
        const WeakHandle* handle = static_cast<const WeakHandle*>(actor.ptr);
        return handle ? handle->target : nullptr;
    }
};
static_assert(sizeof(UnkTakenHit_lece124) == 0x10, "taken hit layout");

struct UnkHitAttack_lece124;

// The attack's owner, told of each kind of hit through its own virtual.
struct UnkHitOwner_lece124 {
    void Notify(u32 slot, u32 flags, const Vector3* point, UnkHitActor_lece124* actor,
                UnkHitAttack_lece124* attack) {
        using NotifyFn = void (*)(UnkHitOwner_lece124*, u32, const Vector3*, UnkHitActor_lece124*,
                                  UnkHitAttack_lece124*);
        reinterpret_cast<NotifyFn>((*reinterpret_cast<void***>(this))[slot / 8])(this, flags, point, actor, attack);
    }
};

struct UnkHitOwnerLink_lece124 {
    u8 pad_0x0[0x10];
    UnkHitOwner_lece124* owner;  // 0x10
};

struct UnkHitAttack_lece124 {
    u8 pad_0x0[0x8];
    u32 effect_type;  // 0x8
    u32 field_0xc;
    u8 pad_0x10[0x10];
    u32 flags;  // 0x20
    u8 pad_0x24[0x18];
    Vector3 point;  // 0x3c
    u8 pad_0x48[0x20];
    UnkHitOwnerLink_lece124* owner;  // 0x68
    u8 pad_0x70[0x48];
    f32 direction_x;  // 0xb8
    f32 direction_y;  // 0xbc
    u8 pad_0xc0[0x60];
    base::global::CRntVector<UnkTakenHit_lece124> taken_hits;  // 0x120

    bool HasOwner() const { return owner && owner->owner; }
    bool IsCharged() const { return flags & 0x8000000; }
    u32 EffectVariant() const {
        u32 variant = field_0xc == 1;
        if (IsCharged())
            variant = 2;
        return variant;
    }

    void StartExplosion(const Vector3* at, f32 angle, u32 variant) {
        auto* manager = static_cast<UnkShotManager_ed64dc*>(g_unk_71726af0b0);
        const Vector3 position = *at;
        const Vector3 rotation(0.0f, 0.0f, angle);
        const Vector3 scale(1.0f, 1.0f, 1.0f);
        reinterpret_cast<StartExplosionEffectFn_lece124>(CShotManager_StartExplosionEffect)(
            manager, &position, &rotation, &scale, effect_type, field_0xc, variant);
    }

    bool HasTakenHit(const UnkHitActor_lece124* actor, s32 kind) const {
        for (const UnkTakenHit_lece124* hit = taken_hits.begin(); hit != taken_hits.end(); ++hit) {
            if (hit->Actor() == reinterpret_cast<const UnkWeakTarget*>(actor) && hit->kind == kind)
                return true;
        }
        return false;
    }

    // Appends a taken hit, built in place; grows the list like CRntVector::PushBackCopy (including its hang).
    void AddTakenHit(const UnkRefPtr& actor, s32 kind) {
        u32 n = taken_hits.count;
        u32 new_capacity = taken_hits.capacity;
        if (new_capacity <= n && taken_hits.step != 0)
            new_capacity = taken_hits.GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100ecf4c8(reinterpret_cast<UnkRefRecord10Vec_b0011*>(&taken_hits), new_capacity);
        new (&taken_hits.data[taken_hits.count]) UnkTakenHit_lece124(actor, kind);
        ++taken_hits.count;
    }
};
static_assert(__builtin_offsetof(UnkHitAttack_lece124, taken_hits) == 0x120, "attack layout");

// Takes a counted reference to a weak handle.
static inline UnkRefPtr MakeRef(WeakHandle* handle) {
    UnkRefPtr ref;
    if (handle)
        ++handle->ref_count;
    ref.ptr = handle;
    return ref;
}

void fn_7100ece124(UnkHitAttack_ecee50* attack, UnkHitActor_ecee50* target, const u32* pos, const u32* dir,
                   UnkHitInfo_ecee50* info, s32* result) {
    auto* self = reinterpret_cast<UnkHitAttack_lece124*>(attack);
    auto* actor = reinterpret_cast<UnkHitActor_lece124*>(target);
    bool is_new = !actor->IsInState2();
    const s32 kind = fn_7100ecdf00(reinterpret_cast<UnkAttackData_b0258e*>(self),
                                   reinterpret_cast<UnkHitActor_b0258e*>(actor), const_cast<u32*>(pos), pos, dir,
                                   reinterpret_cast<u8*>(&is_new));
    const bool is_plain = kind == UnkHitKind_1_lece124;
    if (kind == UnkHitKind_11_lece124)
        *result = 1;
    const s32 handled = *result;
    if (is_plain || handled == 0)
        fn_7100ece654(reinterpret_cast<UnkHitOwner_lece654*>(self), reinterpret_cast<UnkHitActor_lece654*>(actor),
                      reinterpret_cast<const UnkHitInfo*>(info));
    const bool is_taken = is_new && self->HasTakenHit(actor, kind);
    if (is_taken)
        is_new = false;
    const bool is_first = !is_taken && is_new;
    if (!is_first)
        return;
    {
        UnkRefPtr ref = MakeRef(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
        self->AddTakenHit(ref, kind);
    }

    f32 angle = atan2f(self->direction_y, self->direction_x) + 1.5707964f;
    if (angle < 0.0f)
        angle += 6.2831855f;
    const Vector3* point = &self->point;

    if (is_plain) {
        self->StartExplosion(point, angle, self->EffectVariant());
        if (self->HasOwner())
            self->owner->owner->Notify(0x160, self->flags, point, actor, self);
        return;
    }
    switch (kind) {
    case UnkHitKind_7_lece124:
        self->StartExplosion(point, angle, self->EffectVariant());
        if (self->HasOwner())
            self->owner->owner->Notify(0x160, self->flags, point, actor, self);
        break;
    case UnkHitKind_2_lece124:
    case UnkHitKind_8_lece124:
        self->StartExplosion(point, angle, self->IsCharged() ? 2 : 4);
        if (self->HasOwner())
            self->owner->owner->Notify(0x168, self->flags, point, actor, self);
        break;
    case UnkHitKind_6_lece124:
        self->StartExplosion(point, angle, self->IsCharged() ? 2 : 4);
        if (self->HasOwner())
            self->owner->owner->Notify(0x170, self->flags, point, actor, self);
        break;
    case UnkHitKind_12_lece124:
        self->StartExplosion(point, angle, 3);
        break;
    default:
        self->StartExplosion(point, angle, self->EffectVariant());
        const bool has_owner = self->HasOwner();
        if (kind == UnkHitKind_11_lece124) {
            if (has_owner)
                self->owner->owner->Notify(0x160, self->flags, point, actor, nullptr);
        } else if (has_owner) {
            self->owner->owner->Notify(0x178, self->flags, point, actor, self);
        }
        break;
    }
}
