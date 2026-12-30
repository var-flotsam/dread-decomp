// build-flags: debug-info
// CGoliathXBurstProjectionBombMovement's unit (tools/tu_map.py unit 840): the bomb's update. It eases the bomb
// to its place, runs the delays before the launch and the detonation, makes a tracker chase the player, turns the
// bomb with the rotating floor it lies on, and once it has gone off grows its blast and the trail of smaller ones
// along the directions still free, until all are over and the bomb is removed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU285.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassGoliathXBurstProjectionBombMovement.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;
using base::math::Vector3;

extern const u64 g_unk_710164a010;  // the timeline action a tracker plays while it chases

void fn_7100146e0c(UnkSwitchObject* self, bool enable);

struct UnkBurstBombMovement_b60;
void fn_710058b4ac(UnkBurstBombMovement_b60* self);
struct UnkBombMovement_l58b9a8;
bool fn_710058b9a8(UnkBombMovement_l58b9a8* self, const CVector3D* position);
struct UnkGoliathBombMovement_l58b5ec;
void CGoliathXBurstProjectionBombMovement_RecordOwnerPositionAndShowNextModel(UnkGoliathBombMovement_l58b5ec* self);

// The bomb's actor.
struct UnkBurstBombActor_l58a9fc : UnkActor {
    u8 pad_0x380[0x30];
    bool moved;  // 0x3b0

    // Slot 0x118: tells the actor which part of its transform changed.
    void NotifyMoved(Transform* transform, const u32& parts) {
        reinterpret_cast<void (*)(UnkBurstBombActor_l58a9fc*, Transform*, const u32*)>(vtable[0x118 / 8])(this, transform, &parts);
    }
    void SetPosition(const Vector3& position) {
        Transform* transform = reinterpret_cast<Transform*>(field_0x38);
        transform->SetTranslation(position);
        NotifyMoved(transform, 1);
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkBurstBombActor_l58a9fc, moved) == 0x3b0, "UnkBurstBombActor_l58a9fc layout");

// A point or a direction of the trail: a plane vector and the depth.
struct UnkBurstTrailVector_l58a9fc {
    base::math::CVector2D xy;
    f32 z;

    UnkBurstTrailVector_l58a9fc() {}
    UnkBurstTrailVector_l58a9fc(const UnkBurstTrailVector_l58a9fc& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
    }
    UnkBurstTrailVector_l58a9fc& operator=(const UnkBurstTrailVector_l58a9fc& o) {
        xy = o.xy;
        z = o.z;
        return *this;
    }
    UnkBurstTrailVector_l58a9fc& operator=(const CVector3D& v) {
        xy.x = v.x;
        xy.y = v.y;
        z = v.z;
        return *this;
    }
    const CVector3D& AsVector() const { return reinterpret_cast<const CVector3D&>(*this); }
};
static_assert(sizeof(UnkBurstTrailVector_l58a9fc) == 0xc, "UnkBurstTrailVector_l58a9fc layout");

// A smaller blast of the trail.
struct UnkBurstTrailBlast_l58a9fc {
    UnkBurstTrailVector_l58a9fc position;
    f32 radius;
    f32 time;

    UnkBurstTrailBlast_l58a9fc() : radius(0.0f), time(0.0f) {}
    void Reset() {
        radius = 0.0f;
        time = 0.0f;
    }
};
static_assert(sizeof(UnkBurstTrailBlast_l58a9fc) == 0x14, "UnkBurstTrailBlast_l58a9fc layout");

// An actor the blast has hit (game/WeaponHit.h).
struct UnkBurstBombHit_l58a9fc {
    UnkRefPtr actor;
    u8 pad_0x8[0x10];
};

struct UnkBurstBombMovement_l58a9fc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBurstBombActor_l58a9fc* owner;  // 0x30
    u8 pad_0x38[0x44];
    f32 tracker;  // 0x7c, positive for a tracker
    u8 pad_0x80[0x1b0];
    WeakHandle* target;  // 0x230
    u8 pad_0x238[0x218];
    CRntVector<UnkBurstBombHit_l58a9fc> hits;  // 0x450
    u8 pad_0x478[0x10];
    bool exploding;  // 0x488
    f32 radius;      // 0x48c
    u8 pad_0x490[0x8];
    f32 time;  // 0x498
    u8 pad_0x49c[0x4];
    WeakHandle* floor;  // 0x4a0, the rotating floor the bomb lies on
    f32 floor_angle;    // 0x4a8
    u8 pad_0x4ac[0x34];
    CCharClassGoliathXBurstProjectionBombMovement* def;  // 0x4e0
    u8 pad_0x4e8[0x8];
    f32 step_time;  // 0x4f0, until the trail's next step
    u8 step;        // 0x4f4
    bool launched;  // 0x4f5
    f32 timer;      // 0x4f8
    bool waiting;   // 0x4fc
    f32 delay;      // 0x500
    u32 bounces;    // 0x504
    f32 ease_time;  // 0x508
    u8 pad_0x50c[0xc];
    u32 next_model;  // 0x518
    u8 pad_0x51c[0x4];
    UnkSwitchObject* models_a[128];  // 0x520
    UnkSwitchObject* models_b[128];  // 0x920
    CRntVector<UnkBurstTrailBlast_l58a9fc> trail;        // 0xd20
    CRntVector<UnkBurstTrailVector_l58a9fc> directions;  // 0xd48
    u8 pad_0xd70[0xc];
    CVector3D start;  // 0xd7c, where the bomb went off
    u8 pad_0xd88[0x4];
    bool field_0xd8c;
    Vector3 ease_from;  // 0xd90
    Vector3 ease_to;    // 0xd9c
    u8 pad_0xda8;
    bool chasing;  // 0xda9

    bool HasTarget() const { return target && target->target; }

    // Slot 0x2f8: hurts what is within `size` of `position`; the last two pairs are the handlers of an actor
    // hit and of tiles hit (slots 0x2b8 and 0x2b0).
    void Hurt(const CVector3D* position, const u32* ignored, f32 size) {
        typedef void (*Fn)(UnkBurstBombMovement_l58a9fc*, u32, const CVector3D*, const u32*, u64, u32, u64, u32, f32);
        reinterpret_cast<Fn>(vtable[0x2f8 / 8])(this, 0x814a0, position, ignored, 0x2b8, 1, 0x2b0, 1, size);
    }
};
static_assert(__builtin_offsetof(UnkBurstBombMovement_l58a9fc, target) == 0x230, "UnkBurstBombMovement_l58a9fc layout");
static_assert(__builtin_offsetof(UnkBurstBombMovement_l58a9fc, radius) == 0x48c, "UnkBurstBombMovement_l58a9fc layout");
static_assert(__builtin_offsetof(UnkBurstBombMovement_l58a9fc, def) == 0x4e0, "UnkBurstBombMovement_l58a9fc layout");
static_assert(__builtin_offsetof(UnkBurstBombMovement_l58a9fc, trail) == 0xd20, "UnkBurstBombMovement_l58a9fc layout");
static_assert(__builtin_offsetof(UnkBurstBombMovement_l58a9fc, chasing) == 0xda9, "UnkBurstBombMovement_l58a9fc layout");

// `v` with each component times `s`.
static inline CVector3D Scaled_l58a9fc(CVector3D v, f32 s) {
    v.x *= s;
    v.y *= s;
    v.z *= s;
    return v;
}

namespace {

inline f32 Clamp01(f32 v) { return v <= 0.0f ? 0.0f : (v >= 1.0f ? 1.0f : v); }

inline f32 Mix(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

inline Vector3 Mix(const Vector3& from, const Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    f32 rest = 1.0f - t;
    Vector3 a(rest * from.x, rest * from.y, rest * from.z);
    Vector3 b(t * to.x, t * to.y, t * to.z);
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CVector3D PositionOf(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The radius of a blast `time` after it began.
inline f32 BlastRadius(const CCharClassGoliathXBurstProjectionBombMovement* def, const f32& time) {
    f32 growth = def->fExplosionGrowthTime;
    return Mix(0.0f, def->fExplosionRadius, Clamp01(time / growth));
}

// Removes the element at `it`, moving the later ones down; returns the one that took its place.
template <class T>
inline T* EraseElement(CRntVector<T>& v, T* it) {
    u32 index = (u32)(it - v.data);
    if (index < v.count) {
        for (u32 i = index; i < v.count - 1; ++i)
            v.data[i] = v.data[i + 1];
        v.count = v.count - 1;
    }
    return &v.data[index];
}

}  // namespace

void fn_710058a9fc(UnkBurstBombMovement_l58a9fc* self, f32 dt) {
    self->time += dt;

    if (UNK_CHANGED(self->ease_to.x, g_unk_710164779c.x) || UNK_CHANGED(self->ease_to.y, g_unk_710164779c.y) ||
        UNK_CHANGED(self->ease_to.z, g_unk_710164779c.z)) {
        self->ease_time += dt;
        f32 t = Clamp01(self->ease_time);
        self->owner->SetPosition(Mix(self->ease_from, self->ease_to, t));
    }

    if (self->waiting) {
        self->timer += dt;
        if (self->timer >= self->delay) {
            self->delay = 0.0f;
            fn_710058b4ac(reinterpret_cast<UnkBurstBombMovement_b60*>(self));
        }
    }

    if (!self->HasTarget() && !self->launched && !self->exploding)
        fn_7100232c68(self->owner);

    if (self->launched) {
        self->timer += dt;
        if (self->timer >= self->def->fDetonationTime)
            CGoliathXBurstProjectionBombMovement_RecordOwnerPositionAndShowNextModel(
                reinterpret_cast<UnkGoliathBombMovement_l58b5ec*>(self));
    }

    if (self->tracker > 0.0f) {
        bool chasing = false;
        if (!self->launched || self->timer <= 0.15f) {
            const UnkActor* player = reinterpret_cast<const UnkActor*>(fn_7100dec788(g_unk_7101d47310));
            CVector3D way = PositionOf(player) - PositionOf(self->owner);
            if (LengthSq(way) > 100.0f) {
                if (fabsf(way.x) < fabsf(way.y))
                    way.x *= self->def->fClosestAxisSpeedMultiplier;
                else
                    way.y *= self->def->fClosestAxisSpeedMultiplier;
                CVector3D heading = Normalized(way);
                CVector3D at = PositionOf(self->owner);
                f32 speed = self->def->fSpeed;
                CVector3D step = Scaled_l58a9fc(heading * speed, dt);
                Vector3 next(at.x + step.x, at.y + step.y, at.z + step.z);
                self->owner->vf_0xd0(&next, true);
                chasing = true;
            }
        }
        if (self->chasing != chasing) {
            if (chasing)
                fn_7100d7c828(self->owner, &g_unk_710164a010, false);
            else
                fn_7100d7c94c(self->owner, &g_unk_710164a010);
            self->chasing = chasing;
        }
    }

    if (self->exploding && self->radius < self->def->fExplosionRadius) {
        self->radius = BlastRadius(self->def, self->time);
        u32 ignored = 0;
        CVector3D position = PositionOf(self->owner);
        self->Hurt(&position, &ignored, self->radius);
    }

    if (self->floor && self->floor->target) {
        base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(self->floor->target));
        f32 angle = atan2f(m.m[5], m.m[1]);
        f32 turned = angle - self->floor_angle;
        self->floor_angle = angle;
        f32 center_y = m.m[7];
        f32 center_x = m.m[3];
        f32 x = self->owner->field_0x44;
        f32 y = self->owner->field_0x54;
        CVector3D arm{x - center_x, y - center_y, 0.0f};
        f32 length = Length(arm);
        CVector3D direction = Normalized(arm);
        f32 turn = turned + atan2f(direction.y, direction.x);
        f32 c = cosf(turn);
        f32 s = sinf(turn);
        UnkBurstBombActor_l58a9fc* owner = self->owner;
        owner->field_0x44 = center_x + length * c;
        owner->field_0x54 = center_y + length * s;
        owner->moved = true;
    }

    if (!self->exploding)
        return;

    if (self->step_time > 0.0f && self->step <= 30) {
        self->step_time -= dt;
        if (self->step_time <= 0.0f) {
            ++self->step;
            if (!self->field_0xd8c)
                self->hits.Clear();
            for (UnkBurstTrailVector_l58a9fc* it = self->directions.data; self->directions.end() != it;) {
                CVector3D offset = it->AsVector() * 100.0f * (f32)self->step;
                CVector3D probe = offset;
                if (!fn_710058b9a8(reinterpret_cast<UnkBombMovement_l58b9a8*>(self), &probe)) {
                    it = EraseElement(self->directions, it);
                    continue;
                }
                UnkBurstTrailBlast_l58a9fc blast;
                blast.position = offset + self->start;
                self->trail.PushBackCopy(blast);

                Vector3 angle(0.0f, 0.0f, 0.0f);
                UnkSwitchObject* model =
                    self->tracker > 0.0f ? self->models_b[self->next_model] : self->models_a[self->next_model];
                bool shown = model->field_0x121;
                ++it;
                fn_7100146dac(model, true);
                fn_7100146d84(reinterpret_cast<UnkFxObject_ovb0041*>(model),
                              reinterpret_cast<const Vector3*>(&blast.position));
                fn_7100146d98(reinterpret_cast<UnkFxObject_ovb0041*>(model), &angle);
                fn_7100146e60(model, true);
                if (!shown)
                    fn_7100208a40(model->field_0x28);
                fn_7100146e0c(model, true);
                u32 next = self->next_model + 1;
                self->next_model = next < 128 ? next : 0;
            }
            self->step_time = self->def->fSubExplosionStepTime;
        }
    }

    for (UnkBurstTrailBlast_l58a9fc* it = self->trail.data; self->trail.end() != it;) {
        if (it->time > self->def->fSubExplosionLifeTime) {
            it->Reset();
            it = EraseElement(self->trail, it);
        } else {
            UnkBurstTrailBlast_l58a9fc* blast = it++;
            blast->time += dt;
            if (blast->radius < self->def->fExplosionRadius)
                blast->radius = BlastRadius(self->def, blast->time);
            u32 ignored = 0;
            self->Hurt(&blast->position.AsVector(), &ignored, blast->radius);
        }
    }

    if (self->trail.count == 0) {
        self->exploding = false;
        self->next_model = 0;
        if ((!self->HasTarget() || self->bounces == 0) && !self->launched)
            fn_7100232c68(self->owner);
    }
}
