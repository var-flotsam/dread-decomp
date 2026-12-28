// CChozoRobotSoldierCannonShotAttack's unit (680): the attack's update. Counts down to the next shot (+0x38), warns
// shortly before it, and when it is due spawns the beam, plays the shot, places the beam at the cannon's muzzle and
// starts it towards the target (or the first wall between).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkPowerUpLifeType_b52.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkRobotSoldierAI_b61a2;
struct UnkCannonShotSend_ovb0111;
struct UnkCannonShotAttack_l465598;  // the attack, as the caller of its update names it

void fn_7100471554(UnkRobotSoldierAI_b61a2* self, bool also);
void fn_7100466a1c(UnkCannonShotSend_ovb0111* self);
const base::reflection::CType* fn_71004789e4();  // the beam's movement component class

struct UnkRefl_fn_7100466c78;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100466c78>(void*);

// The beam actor's definition and the name of its collider.
extern CStrId g_unk_71726cba18 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726cba20 __attribute__((visibility("hidden")));
// The muzzle's point on the owner's model.
extern const u64 g_unk_7101649768;

struct UnkRobotSoldierAI_l465d98 : ReflectedObject {
    u8 pad_0x8[0x27788];
    bool field_0x27790;
};
static_assert(__builtin_offsetof(UnkRobotSoldierAI_l465d98, field_0x27790) == 0x27790, "layout");

// The direction the AI component gives its cannon; false when it has none.
struct UnkSoldierAI_l474760;
bool fn_7100474760(UnkSoldierAI_l474760* self, Vector3* out);

template <class T>
struct UnkOpt_l465d98 {
    T value;
    bool has;
};

// The block handed to the navigation object (kind 5, as game_s2/UnkParams.h), with its direction typed.
struct UnkCannonShotParams_l465d98 {
    void** vtable;
    UnkOpt_l465d98<Vector3> direction;  // 0x8
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkCannonBeam_l465d98 {
    void** vtable;
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    void SetPosition(const Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkCannonBeam_l465d98*, const Vector3&, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void SetAngle(const Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkCannonBeam_l465d98*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angle, flag);
    }
};

// A collision hit (0x48 bytes): two counted references, an id, the point, two vectors and flags.
struct UnkHitRef_l465d98 {
    UnkRefObject* ptr;

    UnkHitRef_l465d98() : ptr(nullptr) {}
    ~UnkHitRef_l465d98() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l465d98 {
    f32 x, y, z;
    UnkHitVec_l465d98(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l465d98 {
    UnkHitRef_l465d98 object;
    UnkHitRef_l465d98 field_0x8;
    s32 id;
    UnkHitVec_l465d98 point;
    UnkHitVec_l465d98 field_0x20;
    UnkHitVec_l465d98 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l465d98()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l465d98) == 0x48, "UnkCollisionHit_l465d98 layout");

// The query's callback object: the closest hit so far and the query's origin.
struct UnkSegmentHitQuery_l465d98 {
    void** vtable;
    UnkCollisionHit_l465d98 hit;
    bool found;  // 0x50
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l465d98(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l465d98() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l465d98 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l465d98(const CVector2D& s, const CVector2D& e) {
        start = s;
        end = e;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkHitExtra_l465d98 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkHitExtra_l465d98() : field_0x0(0), field_0x4(0), field_0x8(0) {}
};

// The beam's collider.
struct UnkBeamCollider_l465d98 {
    void** vtable;
    u8 pad_0x8[0x150];
    void* field_0x158;

    void* vf_0x70() { return reinterpret_cast<void* (*)(UnkBeamCollider_l465d98*)>(vtable[0x70 / 8])(this); }
};

// The beam's movement component.
struct UnkBeamMovement_l465d98 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x28];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x5d8 - 0x4c];
    bool charged;        // 0x5d8
    bool field_0x5d9;

    void vf_0x290(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkBeamMovement_l465d98*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkBeamMovement_l465d98*)>(vtable[0x2c0 / 8])(this); }
    void vf_0x328(const UnkHitVec_l465d98* point, UnkHitExtra_l465d98* extra, UnkCollisionHit_l465d98* hit,
                  UnkBeamCollider_l465d98* collider) {
        reinterpret_cast<void (*)(UnkBeamMovement_l465d98*, const UnkHitVec_l465d98*, UnkHitExtra_l465d98*,
                                  UnkCollisionHit_l465d98*, UnkBeamCollider_l465d98*)>(vtable[0x328 / 8])(
            this, point, extra, hit, collider);
    }
    void vf_0x330(UnkActor* target, const CVector3D& at, UnkCollisionHit_l465d98* hit,
                  UnkBeamCollider_l465d98* collider) {
        CVector3D pos;
        pos.x = at.x;
        pos.y = at.y;
        pos.z = at.z;
        UnkHitExtra_l465d98 extra;
        reinterpret_cast<void (*)(UnkBeamMovement_l465d98*, UnkActor*, const CVector3D*, const UnkHitExtra_l465d98*,
                                  UnkCollisionHit_l465d98*, UnkBeamCollider_l465d98*)>(vtable[0x330 / 8])(
            this, target, &pos, &extra, hit, collider);
    }
};

// The owner's collision mask at +0x378.
struct UnkCannonShotOwner_l465d98 {
    u8 pad_0x0[0x378];
    u32 collision_mask;
};

struct UnkCannonShot_l465d98 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    f32 angle;           // 0x30
    f32 target_angle;    // 0x34
    f32 timer;           // 0x38
    f32 charge_timer;    // 0x3c
    s32 shots;           // 0x40
    u32 field_0x44;
    f32 field_0x48;
    bool has_target;  // 0x4c
    u8 pad_0x4d[0xf];
    bool field_0x5c;
    bool field_0x5d;
    bool warned;       // 0x5e
    bool charged;      // 0x5f
    WeakHandle* beam;  // 0x60
};
static_assert(__builtin_offsetof(UnkCannonShot_l465d98, beam) == 0x60, "layout");

static const f32 kWarningTime = 0.15f;
static const f32 kChargeTime = 0.25f;
static const f32 kSoon = 0.006f;

static inline bool IsNear(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

static inline void SetIdentity(f32* m) {
    m[0] = m[1] = m[2] = m[3] = 0.0f;
    m[4] = m[5] = m[6] = m[7] = 0.0f;
    m[8] = m[9] = m[10] = m[11] = 0.0f;
    m[12] = m[13] = m[14] = m[15] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

// Sets the timeline value of `key` for every layer.
static inline void SetTimeline(void* timeline, u64 key) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(timeline), &key, &mask.id, false, -1.0f);
}

void fn_7100465d98(UnkCannonShotAttack_l465598* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkCannonShot_l465d98*>(attack);
    auto* component = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710046ea2c()))
        return;
    auto* soldier = static_cast<UnkRobotSoldierAI_l465d98*>(component);
    auto* ai = reinterpret_cast<UnkRobotSoldierAI_b49*>(component);
    f32 timer = self->timer;
    if (!(timer > 0.0f))
        return;
    self->timer = timer - dt;
    if (fn_7100d7b184(reinterpret_cast<UnkBossOwner_b49*>(self->owner)) && self->timer > kWarningTime) {
        self->field_0x48 = kSoon;
        self->timer = 0.0f;
        return;
    }
    bool normal = !fn_7100472fa4(ai) && !fn_71004718fc(ai);
    if (!self->has_target && self->shots != 0 && normal && self->timer > kWarningTime) {
        self->field_0x48 = kSoon;
        self->timer = 0.0f;
        return;
    }
    if (normal && timer > kWarningTime && self->timer <= kWarningTime) {
        if (!IsNear(self->angle, self->target_angle, 0.1f)) {
            self->timer = timer;
        } else if (!self->warned) {
            self->warned = true;
            if (void* timeline = self->owner->field_0x2e8)
                SetTimeline(timeline, StringCrc64("shotwarning", 11));
        }
    }
    if (!(self->timer <= 0.0f))
        return;
    if (fn_7100472fa4(ai)) {
        self->timer = kSoon;
        return;
    }
    if (fn_71004718fc(ai) && self->charge_timer < kChargeTime) {
        f32 charged_for = self->charge_timer;
        self->charge_timer = charged_for + dt;
        if (charged_for > kChargeTime - kWarningTime && self->charge_timer <= kChargeTime - kWarningTime &&
            !self->warned) {
            self->warned = true;
            if (void* timeline = self->owner->field_0x2e8)
                SetTimeline(timeline, StringCrc64("chargedshotwarning", 18));
        }
        self->timer = kSoon;
        return;
    }

    UnkPowerUpLifeType_b52 type;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    ++g_unk_71726cba18.data->reads;
    const char* text = reinterpret_cast<const char*>(&g_unk_71726cba18.data->String());
    u32 type_id = g_unk_7172a0ba48;
    type.id = type_id;
    UnkPowerUpLifeEntry_b52* spawned = fn_710119438c(factory, text, &g_unk_71726cba18, type, nullptr);
    if (!spawned)
        return;
    self->charged = false;
    if (fn_71004718fc(ai)) {
        fn_7100471554(reinterpret_cast<UnkRobotSoldierAI_b61a2*>(component), false);
        self->field_0x5c = true;
        self->charged = true;
        AssignRef(&self->beam, reinterpret_cast<WeakHandle*>(fn_7100232f18(spawned)));
    }
    if (self->charged) {
        Vector3 direction(0.0f, 0.0f, 0.0f);
        const bool found = fn_7100474760(reinterpret_cast<UnkSoldierAI_l474760*>(soldier), &direction);
        auto* shooter = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        switch (static_cast<u32>(found)) {
        case 0:
            // Declared ahead of later case labels (no lifetime markers): each request keeps its own slots.
            base::reflection::UnkReflTypeIdArg mode, layers;
            mode.id = 0;
            layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(shooter, 0x29c0a7b92ebd197a, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &layers);
            break;
        case 1:
            base::reflection::UnkReflTypeIdArg found_mode, found_layers;
            found_mode.id = 0;
            found_layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(shooter, 0x25c94b5378a5d65e, 0xf4061ff25a2163d6, &found_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &found_layers);
            break;
        default:
            break;
        }
        // Turns the owner the way the shot goes when its AI component navigates.
        if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(component))) {
            UnkCannonShotParams_l465d98 params;
            params.field_0x30 = 0;
            params.field_0x20 = 0;
            params.field_0x28 = 0;
            params.vtable = g_unk_7101a25b10 + 2;
            params.field_0x39 = 0;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.kind = 5;
            params.field_0x18 = 0;
            params.field_0x1c = 1;
            params.direction.value = direction;
            params.direction.has = true;
            fn_71006f4b0c(navigation, &params, 1);
        }
    } else {
        fn_7100466a1c(reinterpret_cast<UnkCannonShotSend_ovb0111*>(self));
    }
    if (void* timeline = self->owner->field_0x2e8) {
        if (self->charged)
            SetTimeline(timeline, StringCrc64("chargedbeamburst", 16));
        else
            SetTimeline(timeline, StringCrc64("beamburst", 9));
    }

    auto* xform = reinterpret_cast<Transform*>(self->owner->field_0x38);
    Vector3 position = xform->GetTranslation();
    const base::math::Matrix44& transform = xform->GetMatrix();
    Vector3 direction(transform.m[2], transform.m[6], transform.m[10]);
    if (void* animation = self->owner->field_0x220)
        fn_7101176a88(static_cast<UnkActorTarget*>(animation), true);
    base::math::Matrix44 muzzle;
    SetIdentity(muzzle.m);
    if (fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_7101649768, &muzzle, 0)) {
        position = Vector3(muzzle.m[3], muzzle.m[7], muzzle.m[11]);
        direction = Vector3(muzzle.m[0], muzzle.m[4], muzzle.m[8]);
    }
    // fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
    Vector3 angle = reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
    auto* beam = reinterpret_cast<UnkCannonBeam_l465d98*>(spawned);
    beam->SetPosition(position, true);
    beam->SetAngle(angle, true);

    auto* movement = reinterpret_cast<UnkBeamMovement_l465d98*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_7100466c78>(beam));
    if (!movement)
        return;
    ReflectedObject* char_class = movement->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71004789e4()))
        return;
    movement->direction = direction;
    movement->vf_0x290(self->owner);
    movement->charged = self->charged;
    movement->field_0x5d9 = soldier->field_0x27790;
    movement->vf_0x2c0();

    void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200);
    void* container = fn_710043acb4(beam);
    if (!container)
        return;
    auto* collider = reinterpret_cast<UnkBeamCollider_l465d98*>(
        fn_71008640a4(static_cast<UnkCollisionContainer*>(container), &g_unk_71726cba20));
    if (!body || !collider)
        return;

    f32 beam_z = beam->z;
    CVector2D beam_xy = {beam->x, beam->y};
    UnkSegmentHitQuery_l465d98 query(
        reinterpret_cast<Transform*>(fn_7100d7c990(self->owner)->field_0x38)->GetTranslation());
    fn_7100d57ca0(static_cast<UnkLavaDropsShape_A2_b71*>(collider->field_0x158), collider->vf_0x70(), body, &query, 0);
    if (query.found) {
        UnkActor* to = fn_7100d7c990(self->owner);
        UnkActor* at = fn_7100d7c990(self->owner);
        movement->vf_0x330(to, CVector3D{at->field_0x44, at->field_0x54, at->field_0x64}, &query.hit, collider);
    } else {
        void* tracker = g_unk_7101d47310->field_0x608->field_0x820;
        UnkActor* from = self->owner;
        UnkHitSegment_l465d98 segment(CVector2D{from->field_0x44, from->field_0x54}, beam_xy);
        UnkSegmentHitQuery_l465d98 wall(reinterpret_cast<Transform*>(from->field_0x38)->GetTranslation());
        fn_7100d5c518(static_cast<UnkTree*>(tracker), reinterpret_cast<UnkCannonShotOwner_l465d98*>(from)->collision_mask,
                      reinterpret_cast<const UnkBox*>(&segment), &wall, 2);
        if (wall.found) {
            const UnkHitVec_l465d98& p = wall.hit.point;
            if (p.x - 0.001f > beam_xy.x || p.x + 0.001f < beam_xy.x || p.y - 0.001f > beam_xy.y ||
                p.y + 0.001f < beam_xy.y || p.z - 0.001f > beam_z || p.z + 0.001f < beam_z) {
                UnkHitExtra_l465d98 extra;
                movement->vf_0x328(&wall.hit.point, &extra, &wall.hit, collider);
            }
        }
    }
}
