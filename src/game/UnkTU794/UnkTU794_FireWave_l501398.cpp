// UnkTU794 (unit 794): an EMMI fires its freezing wave: spawns the wave's actor, fades the charge sound out for one of
// four shot sounds, starts the wait for the next shot, lights the screen up, then places the wave at the shooter's eye,
// sends it at the point aimed at, and hits the target at once when the wave already touches it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTU794.h"
#include "game/UnkVec_710048a194.h"
#include "game/sound/UnkSoundDesc.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

const base::reflection::CType* fn_7100501ea8();
f32 fn_71009eae0c(char* p0);

base::reflection::ReflectedObject* fn_7100501bd4(void* entity);  // its "MOVEMENT" component

// The wave actor's definition, its collider's name and the four shot sounds.
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726dda80;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726dda88;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726dda98;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ddaa0;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ddaa8;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726ddab0;

struct alignas(8) UnkPowerUpLifeType_b52 {
    u32 id;
};

namespace {

// The game manager as far as the screen's flash.
struct UnkManagerView_l501398 {
    u8 pad_0x0[0x1078];
    u8 screen_fade[1];
};

// A counted reference of a hit.
struct UnkHitRef_l501398 {
    UnkRefObject* ptr;

    UnkHitRef_l501398() : ptr(nullptr) {}
    ~UnkHitRef_l501398() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l501398 {
    f32 x, y, z;

    UnkHitVec_l501398(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkHit_l501398 {
    UnkHitRef_l501398 object;
    UnkHitRef_l501398 field_0x8;
    s32 id;
    UnkHitVec_l501398 point;  // 0x14
    UnkHitVec_l501398 field_0x20;
    UnkHitVec_l501398 normal;  // 0x2c
    f32 fraction;              // 0x38
    u32 flags;
    u32 field_0x40;

    UnkHit_l501398()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l501398) == 0x48, "UnkHit_l501398 layout");

// The closest hit of a query from a point.
struct UnkHitQuery_l501398 {
    void** vtable;
    UnkHit_l501398 hit;
    bool found;  // 0x50
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkHitQuery_l501398(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_l501398() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkHitExtra_l501398 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkHitExtra_l501398() : field_0x0(0), field_0x4(0), field_0x8(0) {}
};

struct UnkWaveCollider_l501398 {
    void** vtable;
    u8 pad_0x8[0x150];
    void* field_0x158;

    void* vf_0x70() { return reinterpret_cast<void* (*)(UnkWaveCollider_l501398*)>(vtable[0x70 / 8])(this); }
};

// The wave's movement component.
struct UnkWaveMovement_l501398 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x5e8 - 0x4c];
    CVector2D start;  // 0x5e8
    CVector2D end;    // 0x5f0
    f32 speed_scale;  // 0x5f8

    void vf_0x290(UnkActor* shooter) {
        reinterpret_cast<void (*)(UnkWaveMovement_l501398*, UnkActor*)>(vtable[0x290 / 8])(this, shooter);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkWaveMovement_l501398*)>(vtable[0x2c0 / 8])(this); }
    void vf_0x330(UnkActor* target, const Vector3* at, const UnkHitExtra_l501398* extra, UnkHit_l501398* hit,
                  UnkWaveCollider_l501398* collider) {
        reinterpret_cast<void (*)(UnkWaveMovement_l501398*, UnkActor*, const Vector3*, const UnkHitExtra_l501398*,
                                  UnkHit_l501398*, UnkWaveCollider_l501398*)>(vtable[0x330 / 8])(this, target, at,
                                                                                                 extra, hit, collider);
    }
};
static_assert(__builtin_offsetof(UnkWaveMovement_l501398, speed_scale) == 0x5f8, "UnkWaveMovement_l501398 layout");

}  // namespace

static inline const UnkWaveTunables& Tunables() {
    return reinterpret_cast<const UnkWaveTunables&>(g_tunable_emmy_ai_component);
}

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline void SetRotation(UnkActor* actor, const Vector3* rotation, bool flag) {
    reinterpret_cast<void (*)(UnkActor*, const Vector3*, bool)>(actor->vtable[0xd8 / 8])(actor, rotation, flag);
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = (rand() & 0x7fff) * (1.0 / 32767.0);
    return r * (hi - lo) + lo;
}

static inline void Normalize(Vector3& v) {
    const f32 inverse = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// Starts the wait for the next shot over and lets the charge sound fade out.
static inline void Restart(UnkWaveShooter* self) {
    self->wait = Tunables().field_0x84;
    if (self->owner->vf_0x2f8())
        self->charge = 0.0f;
    else
        self->charge = Tunables().field_0x88;
    self->field_0x24 = false;
    base::snd::SoundSlot* slot = self->sound.ref;
    if (slot && slot->serial == self->sound.serial && self->sound.serial != -1 && slot->object)
        fn_7100105a80(slot->object, 0.2f, 0.0f);
}

// How much faster the wave flies at a target that moves fast.
static inline f32 SpeedScale(UnkActor* target) {
    if (!target || !target->field_0x208)
        return 1.0f;
    const UnkWaveTunables& tunables = Tunables();
    const f32 speed = fn_71009eae0c(static_cast<char*>(target->field_0x208));
    const f32 fast = tunables.field_0xbc;
    const f32 slow = tunables.field_0xb8;
    const f32 clamped = !(speed <= slow) ? (speed >= fast ? fast : speed) : slow;
    const f32 share = (clamped - slow) / (fast - slow);
    const f32 most = tunables.field_0xc0 / tunables.field_0xa8;
    return share * (most - 1.0f) + 1.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100501398(UnkWaveShooter* self) {
    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkPowerUpLifeType_b52 type;
    ++g_unk_71726dda80.data->reads;
    const char* path = reinterpret_cast<const char*>(&g_unk_71726dda80.data->String());
    u32 type_id = g_unk_7172a0ba48;
    type.id = type_id;
    auto* wave = reinterpret_cast<UnkActor*>(fn_710119438c(factory, path, &g_unk_71726dda80, type, nullptr));
    if (!wave)
        return;
    if (UnkSound* charging = self->sound.Get())
        fn_7100105a80(charging, 0.2f, 0.0f);

    UnkInlineSoundDesc desc;
    desc.kind.field_0x0 = 6;
    desc.field_0x6d = true;
    desc.field_0x3c = Tunables().field_0xb0;
    desc.field_0x40 = Tunables().field_0xb4;
    desc.field_0x44 = 1.0f;
    desc.field_0x6c = false;
    const f32 pick = RandomRange(0.0f, 4.0f);
    if (pick < 1.0f)
        desc.path = g_unk_71726dda98;
    else if (pick < 2.0f)
        desc.path = g_unk_71726ddaa0;
    else if (pick < 3.0f)
        desc.path = g_unk_71726ddaa8;
    else
        desc.path = g_unk_71726ddab0;
    fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->actor), &desc, &g_empty_str_id, false, true, true);

    Restart(self);
    self->wait = 0.0f;
    self->charge = 0.0f;
    self->field_0x20 = self->field_0x34;
    if (Tunables().field_0x98) {
        fn_7101053850(reinterpret_cast<UnkManagerView_l501398*>(g_unk_7101d47310)->screen_fade,
                      reinterpret_cast<const UnkVec_710048a194*>(&static_cast<const Vector3&>(Vector3(1.0f, 1.0f, 1.0f))),
                      false, 0.05f, 0.8f);
        fn_7101053c14(reinterpret_cast<UnkManagerView_l501398*>(g_unk_7101d47310)->screen_fade, 0.05f, 0.15f,
                      reinterpret_cast<const CVector3D*>(&static_cast<const Vector3&>(Vector3(1.0f, 1.0f, 1.0f))),
                      0.8f);
    }
    if (self->actor->field_0x220)
        fn_7101176a88(static_cast<UnkActorTarget*>(self->actor->field_0x220), true);

    Vector3 target(self->target);
    Vector3 eye = EyePosition(self->actor);
    eye.z = 0.0f;
    Vector3 direction(target.x - eye.x, target.y - eye.y, 0.0f);
    Normalize(direction);
    // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
    const Vector3 rotation = reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
    wave->vf_0xd0(&eye, true);
    SetRotation(wave, &rotation, true);

    auto* movement = reinterpret_cast<UnkWaveMovement_l501398*>(
        fn_7100501bd4(wave));
    if (!movement || !movement->char_class ||
        !fn_710009d50c(movement->char_class->refl_GetDynamicClass(), fn_7100501ea8()))
        return;
    CVector2D start;
    fn_710007b430(&start, reinterpret_cast<const CVector3D*>(&eye));
    movement->start.x = start.x;
    movement->start.y = start.y;
    CVector2D end;
    fn_710007b430(&end, reinterpret_cast<const CVector3D*>(&target));
    movement->end.x = end.x;
    movement->end.y = end.y;
    movement->speed_scale = SpeedScale(fn_7100d7c990(self->actor));
    movement->direction = direction;
    movement->vf_0x290(self->actor);
    movement->vf_0x2c0();

    void* body = fn_71010d7a6c(fn_7100d7c990(self->actor)->field_0x200);
    auto* container = static_cast<UnkCollisionContainer*>(fn_710043acb4(wave));
    if (!container)
        return;
    auto* collider = reinterpret_cast<UnkWaveCollider_l501398*>(fn_71008640a4(container, &g_unk_71726dda88));
    if (!body || !collider)
        return;
    UnkHitQuery_l501398 query(Position(fn_7100d7c990(self->actor)));
    fn_7100d57ca0(static_cast<UnkLavaDropsShape_A2_b71*>(collider->field_0x158), collider->vf_0x70(), body, &query, 0);
    if (query.found) {
        UnkActor* to = fn_7100d7c990(self->actor);
        const Vector3 position = Position(fn_7100d7c990(self->actor));
        const UnkHitExtra_l501398 extra;
        movement->vf_0x330(to, &position, &extra, &query.hit, collider);
    }
}
