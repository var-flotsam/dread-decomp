// CQuetzoaEnergyWaveAttack (tools/tu_map.py unit 968): launches the wave. Spawns the actor the AI component
// names, aims it at the target from the owner (or, failing that, from the AI component's fallback point when
// it is close enough), places it and starts its movement along the aim. Names and layouts are placeholders.
#include <math.h>

#include "base/UnkMatrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkActor.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "types.h"

using base::global::CStrId;

struct UnkActorDefFactory;
struct UnkPowerUpLifeEntry_b52;
struct UnkPowerUpLifeType_b52;
struct UnkWeakRef14a20;
struct UnkWeakTarget;

void fn_7100646088(UnkWeakRef14a20* self, UnkWeakTarget* other);

struct UnkRefl_fn_7100646190;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100646190>(void*);

struct UnkVec3_ovb0102 {
    f32 x, y, z;
};

struct UnkEnergyWaveAttack_ovb0102 {
    void** vtable;
    UnkActor* owner;  // +0x8
    u8 pad_0x10[0x20];
    UnkVec3_ovb0102 dir;  // +0x30
};

// Whether the wave can travel from `pos` along `dir`.
bool fn_71006457c4(UnkEnergyWaveAttack_ovb0102* self, const UnkVec3_ovb0102* pos, const UnkVec3_ovb0102* dir);

struct UnkWaveName_l645c4c {
    u8 unk_0x0[0x10];
    char text[0x34];
    u32 use_count;  // 0x44
};

struct alignas(8) UnkWaveDefType_l645c4c {
    u32 id;
};

// The Quetzoa's AI component.
struct UnkQuetzoaAI_l645c4c {
    void** vtable;
    u8 pad_0x8[0x14aec];
    UnkVec3_ovb0102 wave_point;  // 0x14af4

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkQuetzoaAI_l645c4c*)>(vtable[0])(this);
    }
    // The wave actor's definition.
    CStrId WaveName() { return reinterpret_cast<CStrId (*)(UnkQuetzoaAI_l645c4c*)>(vtable[0x840 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l645c4c, wave_point) == 0x14af4, "layout");

struct UnkWave_l645c4c {
    void** vtable;

    void SetPosition(const UnkVec3_ovb0102* position, bool flag) {
        reinterpret_cast<void (*)(UnkWave_l645c4c*, const UnkVec3_ovb0102*, bool)>(vtable[0xd0 / 8])(this, position,
                                                                                                  flag);
    }
};

struct UnkWaveMovement_l645c4c {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkVec3_ovb0102 dir;  // 0x40

    void SetOwner(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkWaveMovement_l645c4c*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void Start() { reinterpret_cast<void (*)(UnkWaveMovement_l645c4c*)>(vtable[0x2c0 / 8])(this); }
};

static inline f32 Sign(f32 f) {
    return (f32)((s32)(f > 0.0f) - (s32)(f < 0.0f));
}

// The direction from the wave's origin (115 units ahead along the facing sign, 20 up from `pos`)
// to the owner's target, mirrored by the facing; false when there is no target or the angle is more
// than 70 degrees off the horizontal.
static inline bool Aim(UnkEnergyWaveAttack_ovb0102* self, const UnkVec3_ovb0102* pos, const f32* facing,
                       UnkVec3_ovb0102* dir) {
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;
    f32 sign = Sign(*facing);
    f32 x = pos->x + sign * 115.0f;
    f32 y = pos->y + 20.0f;
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 dx = tx - x;
    f32 dy = ty - y;
    f32 angle = atan2f(dy, dx * sign);
    if (!(angle >= -1.2217305f && angle <= 1.2217305f))
        return false;
    f32 c = cosf(angle) * sign;
    f32 s = sinf(angle);
    dir->x = c;
    dir->y = s;
    dir->z = 0.0f;
    return true;
}

static inline void Offset(UnkVec3_ovb0102* pos, const f32* facing) {
    f32 sign = Sign(*facing);
    UnkVec3_ovb0102 offset = {sign * -211.0f, 78.0f, 0.0f};
    pos->x += offset.x;
    pos->y += offset.y;
    pos->z += offset.z;
}

static inline UnkVec3_ovb0102 Add(const UnkVec3_ovb0102& a, const UnkVec3_ovb0102& b) {
    UnkVec3_ovb0102 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline UnkVec3_ovb0102 Position(UnkActor* actor) {
    UnkVec3_ovb0102 r = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return r;
}

static inline f32 DistanceSq(const UnkVec3_ovb0102& a, const UnkVec3_ovb0102& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

static inline f32 Facing(UnkActor* owner) {
    return fn_710002614c(reinterpret_cast<const UnkMatrix44*>(owner->field_0x38)).m[2];
}

void fn_7100645c4c(UnkEnergyWaveAttack_ovb0102* self) {
    auto* ai = static_cast<UnkQuetzoaAI_l645c4c*>(self->owner->field_0x240);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_7100649630()))
        ai = nullptr;
    CStrId name = ai->WaveName();

    UnkActorDefFactory* factory = g_unk_71726a0220;
    auto* text = reinterpret_cast<UnkWaveName_l645c4c*>(name.data);
    ++text->use_count;
    const char* path = text->text;
    UnkWaveDefType_l645c4c type;
    type.id = g_unk_7172a0ba48;
    auto* wave = reinterpret_cast<UnkWave_l645c4c*>(
        fn_710119438c(factory, path, &name, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
    if (!ai || !wave)
        return;
    fn_7100646088(reinterpret_cast<UnkWeakRef14a20*>(ai), reinterpret_cast<UnkWeakTarget*>(wave));

    f32 sign = Sign(Facing(self->owner));
    UnkVec3_ovb0102 offset = {sign * 115.0f, 20.0f, 0.0f};
    UnkActor* owner = self->owner;
    UnkVec3_ovb0102 origin = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    UnkVec3_ovb0102 spawn = Add(origin, offset);
    auto* movement = reinterpret_cast<UnkWaveMovement_l645c4c*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_7100646190>(wave));
    if (!movement)
        return;

    owner = self->owner;
    UnkVec3_ovb0102 pos = Position(owner);
    f32 facing = fn_710002614c(reinterpret_cast<const UnkMatrix44*>(owner->field_0x38)).m[2];
    UnkVec3_ovb0102 dir;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    if (Aim(self, &pos, &facing, &dir) && fn_71006457c4(self, &pos, &dir)) {
        self->dir.x = dir.x;
        self->dir.y = dir.y;
        self->dir.z = dir.z;
    } else {
        // Aim from the AI component's point instead, when the wave would start close enough.
        UnkVec3_ovb0102 from = {ai->wave_point.x, ai->wave_point.y, ai->wave_point.z};
        Offset(&from, &facing);
        UnkVec3_ovb0102 start = {from.x + offset.x, from.y + offset.y, from.z + offset.z};
        if (DistanceSq(spawn, start) <= 2500.0f && Aim(self, &from, &facing, &dir) &&
            fn_71006457c4(self, &from, &dir)) {
            self->dir.x = dir.x;
            self->dir.y = dir.y;
            self->dir.z = dir.z;
            spawn = start;
        }
    }
    wave->SetPosition(&spawn, true);
    movement->dir = self->dir;
    movement->SetOwner(self->owner);
    movement->Start();
}
