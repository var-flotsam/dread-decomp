// CChozoCommanderPowerPulseAttack's unit (tools/tu_map.py unit 655): the attack's update. While the pulse is on,
// it opens to its full angle, aims the two beams' end effects at the walls they hit, hurts the player inside the
// opening every half second, and ends once it has been open long enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU53.h"
#include "game/UnkTU54.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypeIdArg;

struct UnkKiCounter_l42f13c;
void fn_710042bb44(UnkKiCounter_l42f13c* self, f32 dt);  // The base's update.

extern const u64 g_unk_7101649528;  // the pulse's point on the owner's model
extern const UnkVec2Result g_unk_7101649530 __attribute__((visibility("hidden")));  // the beam's direction at angle 0

// A direction, copied as two words (x and y together, then z).
struct UnkFacing_l438c40 {
    CVector2D xy;
    f32 z;

    UnkFacing_l438c40(const UnkFacing_l438c40& o) : xy(o.xy), z(o.z) {}
};
extern const UnkFacing_l438c40 g_unk_7101649538 __attribute__((visibility("hidden")));  // facing right
extern const UnkFacing_l438c40 g_unk_7101649544 __attribute__((visibility("hidden")));  // facing left
extern CStrId g_unk_71726c8248 __attribute__((visibility("hidden")));               // the pulse's damage id

// The hashes of the pulse's effects: the opening, and the ends of the two beams.
static const u64 kPulseEffect = 0xa7ced53e2d59b7ee;
static const u64 kLeftEndEffect = 0xcc53ae9afabc962c;
static const u64 kRightEndEffect = 0xc93d7d78035eb26b;
static const u64 kBodyTrack = 0x71b15e29dc542a11;
static const u64 kActionTrack = 0xf4061ff25a2163d6;

static const f32 kPi = 3.1415927f;
static const f32 kReach = 5000.0f;
static const f32 kHeight = 7000.0f;
static const f32 kBeamLength = 10000.0f;

struct UnkPulseDef_l438c40 {
    u8 pad_0x0[0x100];
    f32 max_angle;      // 0x100
    f32 open_time;      // 0x104
    f32 opening_time;   // 0x108
    u8 pad_0x10c[0x4];
    CStrId curve;       // 0x110: how the pulse opens
};
static_assert(__builtin_offsetof(UnkPulseDef_l438c40, curve) == 0x110, "layout");

struct UnkPulse_l438c40 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkPulseDef_l438c40* def;  // 0x50
    bool active;               // 0x58
    u8 pad_0x59[0x3];
    f32 time;           // 0x5c
    f32 angle;          // 0x60
    f32 last_angle;     // 0x64
    bool open;          // 0x68
    u8 pad_0x69[0x3];
    f32 open_for;       // 0x6c
    f32 damage_timer;   // 0x70
    bool field_0x74;    // 0x74: the start of the pulse is asked for
    bool started;       // 0x75
};
static_assert(__builtin_offsetof(UnkPulse_l438c40, started) == 0x75, "layout");

// ---- the opening ----

inline UnkVec2Result Scaled_l438c40(const UnkVec2Result& v, f32 s) { return UnkVec2Result(v.x * s, v.y * s); }

template <class A, class B>
inline UnkVec2Result Sum_l438c40(const A& a, const B& b) {
    return UnkVec2Result(a.x + b.x, a.y + b.y);
}

static inline void Move(Vector3& to, const Vector3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

static inline void MoveBack(Vector3& to, const Vector3& v) {
    to.x = to.x - v.x;
    to.y = to.y - v.y;
    to.z = to.z - v.z;
}

static inline Vector3 Difference(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The angles of a direction: fn_710007a7f0 reads it in place (UnkTU54.h declares it by value).
inline Vector3 AngleOf_l438c40(const UnkFacing_l438c40& direction) {
    return reinterpret_cast<Vector3 (*)(const UnkFacing_l438c40&)>(fn_710007a7f0)(direction);
}

static inline void SetAngle(UnkActor* actor, const Vector3& angle) {
    reinterpret_cast<void (*)(UnkActor*, const Vector3&, bool)>(actor->vtable[0xd8 / 8])(actor, angle, true);
}

// Appends the point of `v` projected on the plane.
static inline void AddPoint(UnkTileOutline* outline, const Vector3& v) {
    CVector2D p;
    fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&v));
    UnkTilePoint point;
    point.x = p.x;
    point.y = p.y;
    point.z = 0.0f;
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// A collision shape made of polygons.
struct UnkOutlineShape_l438c40 {
    void** vtable;
    u8 body[0x118];

    UnkOutlineShape_l438c40() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkOutlineShape_l438c40() { fn_7100d62bd8(this); }
};
static_assert(sizeof(UnkOutlineShape_l438c40) == 0x120, "layout");

// The last step of the opening counts as fully open.
static inline void SnapToOne(f32& t) {
    if (t >= 0.995f)
        t = 1.0f;
}

static inline f32 Clamp01(f32 t) { return !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f; }

// from at t below 0, to at t of 1 or more, in between linearly.
static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

// ---- the messages ----

// Which way the owner faces, for its navigation.
struct UnkFacingParams_l438c40 {
    void** vtable;
    CVector3D direction;  // 0x8
    bool has_direction;   // 0x14
    u8 pad_0x15[0x7];
    u8 field_0x1c;
    u8 pad_0x1d[0x3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[0x3];
    u32 kind;  // 0x34

    void Set(const CVector3D& facing) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        kind = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        direction = facing;
        has_direction = true;
    }
};

struct UnkPulseDamage_l438c40 {
    void* vtable;
    u8 pad_0x8[0x19];
    bool field_0x21;
    u8 pad_0x22[0x7];
    bool field_0x29;
    u8 pad_0x2a[0x2];
    f32 field_0x2c;
    u8 pad_0x30[0x84];
    u32 field_0xb4;
    u8 id_raw[0x8];  // 0xb8: a CStrId
    u8 pad_0xc0[0x40];

    UnkPulseDamage_l438c40() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkPulseDamage_l438c40() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    CStrId& Id() { return *reinterpret_cast<CStrId*>(id_raw); }
};
static_assert(sizeof(UnkPulseDamage_l438c40) == 0x100, "layout");

struct UnkPulseLife_l438c40 {
    void** vtable;

    void vf_0x188(UnkPulseDamage_l438c40* damage) {
        reinterpret_cast<void (*)(UnkPulseLife_l438c40*, UnkPulseDamage_l438c40*)>(vtable[0x188 / 8])(this, damage);
    }
};

struct UnkPulseColor_l438c40 {
    f32 r, g, b, a;

    UnkPulseColor_l438c40(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

// A part of the owner's effects.
struct UnkPulsePart_l438c40 {
    void** vtable;
    u8 pad_0x8[0x3];
    u8 kind;  // 0xb

    void vf_0xd0(u32 a, u32 b, const UnkPulseColor_l438c40* color, bool flag) {
        reinterpret_cast<void (*)(UnkPulsePart_l438c40*, u32, u32, const UnkPulseColor_l438c40*, bool)>(
            vtable[0xd0 / 8])(this, a, b, color, flag);
    }
    void vf_0xd8(u32 a, u32 b, const UnkPulseColor_l438c40* color, bool flag) {
        reinterpret_cast<void (*)(UnkPulsePart_l438c40*, u32, u32, const UnkPulseColor_l438c40*, bool)>(
            vtable[0xd8 / 8])(this, a, b, color, flag);
    }
    // White, with the alpha given.
    void SetAlpha(f32 alpha) {
        UnkPulseColor_l438c40 color(1.0f, 1.0f, 1.0f, 1.0f);
        vf_0xd8(0, 0, &color, true);
        color.a = !(alpha <= 0.0f) ? alpha : 0.0f;
        vf_0xd0(0, 0, &color, true);
    }
};

static inline UnkWorld* Effects(UnkPulse_l438c40* self) { return static_cast<UnkWorld*>(self->owner->field_0x280); }

static inline void SetEffect(void* effects, u64 hash, bool on) {
    fn_710114ffb8(static_cast<UnkRinkaControl_ruc*>(effects), hash, on, false);
}

// The part of that name when the effects still show it, else null.
static inline UnkPulsePart_l438c40* FindPart(UnkWorld* effects, u64 hash) {
    auto* part = reinterpret_cast<UnkPulsePart_l438c40*>(fn_7101152b90(effects, hash));
    return part && fn_710114e668(reinterpret_cast<UnkObject*>(effects), part->kind) ? part : nullptr;
}

// ---- the collision-tree segment query ----

struct UnkPulseRefObject_l438c40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};

struct UnkPulseHitRef_l438c40 {
    UnkPulseRefObject_l438c40* ptr;

    UnkPulseHitRef_l438c40() : ptr(nullptr) {}
    ~UnkPulseHitRef_l438c40() {
        if (UnkPulseRefObject_l438c40* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkPulseHit_l438c40 {
    UnkPulseHitRef_l438c40 object;
    UnkPulseHitRef_l438c40 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkPulseHit_l438c40()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit query the segment test fills.
struct UnkPulseQuery_l438c40 {
    void** vtable;
    UnkPulseHit_l438c40 hit;
    bool field_0x50;

    UnkPulseQuery_l438c40() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkPulseQuery_l438c40() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkPulseSegment_l438c40 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkPulseSegment_l438c40(const CVector2D& s, const UnkVec2Result& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The unit vector along `v`.
static inline Vector3 Normalized(const Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

static inline f32 Dot(const Vector3& a, const Vector3& b) {
    f32 xy = a.x * b.x + a.y * b.y;
    return a.z * b.z + xy;
}

// `v` bounced off a wall with this normal.
static inline Vector3 Reflected(const Vector3& v, const Vector3& normal) {
    f32 twice = 2.0f * Dot(normal, v);
    return Vector3(v.x - normal.x * twice, v.y - normal.y * twice, v.z - normal.z * twice);
}

void fn_7100438c40(UnkPulse_l438c40* self, f32 dt) {
    fn_710042bb44(reinterpret_cast<UnkKiCounter_l42f13c*>(self), dt);
    if (!self->active) {
        if (UnkWorld* effects = Effects(self)) {
            fn_710114fe8c(effects, kPulseEffect, false, false);
            if (auto* part = reinterpret_cast<UnkPulsePart_l438c40*>(fn_7101152b90(Effects(self), kPulseEffect)))
                part->SetAlpha(1.0f);
        }
        return;
    }

    if (self->field_0x74 && !self->started) {
        auto* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
        if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708())) {
            CStrId action = *fn_7101177ae8(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), kBodyTrack);
            auto* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
            if (animation && action.data->Key() == 0x3e52c28f7c89b5bd && fn_71011782ec(animation, kBodyTrack)) {
                self->started = true;
                fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x705923660309e254, false);
            }
        }
    }

    Vector3 origin = Position(self->owner);
    if (void* model = self->owner->field_0x228) {
        fn_710117364c(model, &g_unk_7101649528, reinterpret_cast<UnkGrappleAnswer_b50*>(&origin));
        Move(origin, Vector3(0.0f, -10.0f, 0.0f));
    }
    CVector2D start;
    fn_710007b430(&start, reinterpret_cast<const CVector3D*>(&origin));
    UnkVec2Result direction = RotateVec2ByAngle(g_unk_7101649530, self->angle);

    // The opening: the two beams' ends, raised at the back, and the point they leave from.
    UnkVec2Result right = Sum_l438c40(Scaled_l438c40(direction, kReach), start);
    UnkVec2Result mirrored(-direction.x, direction.y);
    UnkVec2Result left = Sum_l438c40(Scaled_l438c40(mirrored, kReach), start);
    UnkVec2Result left_top = Sum_l438c40(left, UnkVec2Result(0.0f, kHeight));
    Vector3 apex(origin.x, origin.y, origin.z);
    Vector3 near_right(right.x, right.y, apex.z);
    Vector3 far_right(right.x, left_top.y, apex.z);
    Vector3 far_left(left_top.x, left_top.y, apex.z);
    Vector3 near_left(left_top.x, right.y, apex.z);
    UnkTileOutline outline;
    AddPoint(&outline, near_left);
    AddPoint(&outline, far_left);
    AddPoint(&outline, far_right);
    AddPoint(&outline, near_right);
    AddPoint(&outline, apex);
    fn_7100119f98(&outline, true);

    bool inside = false;
    UnkPulseLife_l438c40* life = nullptr;
    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        life = reinterpret_cast<UnkPulseLife_l438c40*>(target->field_0x1c0);
        // Inside by the target's position, or by its body.
        {
            Vector3 position = Position(target);
            CVector2D point;
            fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
            inside = fn_7100116de0(reinterpret_cast<UnkEntry*>(&outline), &point, false, true, 1.0f);
        }
        if (!inside && target->field_0x200) {
            UnkOutlineShape_l438c40 shape;
            fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(&shape), &outline);
            if (void* body = fn_71010d7a6c(target->field_0x200))
                inside = fn_7100d57ca0(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&shape), shape.body, body, nullptr, 0);
        }
    }

    self->time += dt;
    f32 progress = fn_7100076020(Clamp01(self->time / self->def->opening_time), self->def->curve.Text());
    SnapToOne(progress);
    if (self->open) {
        f32 before = self->open_for;
        self->open_for = before + dt;
        if (!inside || (before < self->def->open_time && self->open_for >= self->def->open_time)) {
            if (self->owner->field_0x220) {
                // The pulse is over: turn to the target and play the ending.
                UnkFacing_l438c40 facing = fn_7100d7c990(self->owner)->field_0x44 > self->owner->field_0x44
                                               ? g_unk_7101649538
                                               : g_unk_7101649544;
                SetAngle(self->owner, AngleOf_l438c40(facing));
                if (void* navigation = self->owner->field_0x298) {
                    UnkFacingParams_l438c40 params;
                    params.Set(reinterpret_cast<const CVector3D&>(facing));
                    fn_71006f4b0c(navigation, &params, 1);
                }
                void* animation = self->owner->field_0x220;
                switch (static_cast<u32>(facing.xy.x >= 0.0f)) {
                case 1:
                    // Declared ahead of later case labels (no lifetime markers): each request keeps its own slots.
                    UnkReflTypeIdArg right_mode, right_layers;
                    right_mode.id = 0;
                    right_layers.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(animation, 0x059bd73c0f154b64, kActionTrack, &right_mode,
                                                          &g_action_blend_time_zero, &g_anim_time_ref_start,
                                                          &right_layers);
                    break;
                case 0:
                    UnkReflTypeIdArg left_mode, left_layers;
                    left_mode.id = 0;
                    left_layers.id = base::global::timeline::AllLayers().bits;
                    CAnimationComponent_SendActionToTrack(animation, 0x7e85a61e95d46d67, kActionTrack, &left_mode,
                                                          &g_action_blend_time_zero, &g_anim_time_ref_start,
                                                          &left_layers);
                    break;
                default:
                    break;
                }
                self->active = false;
                if (UnkWorld* effects = Effects(self)) {
                    fn_710114fe8c(effects, kPulseEffect, false, false);
                    SetEffect(self->owner->field_0x280, kLeftEndEffect, false);
                    SetEffect(self->owner->field_0x280, kRightEndEffect, false);
                }
                if (life)
                    fn_710116a170(life, self->owner->field_0x30);
            }
        }
    } else {
        self->angle = Lerp(0.0f, self->def->max_angle, progress);
        if (self->angle >= self->def->max_angle) {
            self->angle = self->def->max_angle;
            self->open_for = 0.0f;
            self->open = true;
        }
    }

    auto* scenario = g_unk_7101d47310->field_0x608;
    if (scenario) {
        UnkTree* tree = static_cast<UnkTree*>(scenario->field_0x820);
        if (tree && self->active) {
            UnkWorld* effects = Effects(self);
            UnkPulseSegment_l438c40 left_beam(start, Sum_l438c40(Scaled_l438c40(mirrored, kBeamLength), start));
            UnkPulseQuery_l438c40 left_hit;
            if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&left_beam), &left_hit, 2)) {
                Vector3 point = left_hit.hit.point;
                point.z = origin.z;
                Vector3 normal = left_hit.hit.normal;
                Vector3 along = point;
                MoveBack(along, origin);
                along = Normalized(along);
                if (effects) {
                    // The beam's end is turned the way the beam bounces off.
                    Vector3 bounced = Reflected(along, normal);
                    SetEffect(effects, kLeftEndEffect, true);
                    auto* fx = reinterpret_cast<UnkFxObject_ovb0041*>(FindPart(effects, kLeftEndEffect));
                    fn_7100146d84(fx, &point);
                    Vector3 angle(0.0f, 0.0f, atan2f(bounced.y, bounced.x));
                    fn_7100146d98(fx, &angle);
                }
            } else {
                SetEffect(effects, kLeftEndEffect, false);
            }
            UnkPulseSegment_l438c40 right_beam(start, Sum_l438c40(Scaled_l438c40(direction, kBeamLength), start));
            UnkPulseQuery_l438c40 right_hit;
            if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&right_beam), &right_hit, 2)) {
                Vector3 point = right_hit.hit.point;
                point.z = origin.z;
                Vector3 normal = right_hit.hit.normal;
                Vector3 along = point;
                MoveBack(along, origin);
                along = Normalized(along);
                if (effects) {
                    Vector3 bounced = Reflected(along, normal);
                    SetEffect(effects, kRightEndEffect, true);
                    auto* fx = reinterpret_cast<UnkFxObject_ovb0041*>(FindPart(effects, kRightEndEffect));
                    fn_7100146d84(fx, &point);
                    Vector3 angle(0.0f, 0.0f, atan2f(bounced.y, bounced.x));
                    fn_7100146d98(fx, &angle);
                }
            } else {
                SetEffect(effects, kRightEndEffect, false);
            }
        }
    }

    self->damage_timer -= dt;
    if (inside) {
        if (self->damage_timer <= 0.0f) {
            self->damage_timer = 0.5f;
            UnkPulseDamage_l438c40 damage;
            damage.Id() = g_unk_71726c8248;
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&damage),
                          reinterpret_cast<const f32*>(&g_tunable_char_class_attack_component)[0xbc / 4]);
            damage.field_0xb4 = 0x10000000;
            damage.field_0x21 = true;
            damage.field_0x29 = true;
            damage.field_0x2c = self->damage_timer;
            if (life) {
                life->vf_0x188(&damage);
                fn_710116a168(life, self->owner->field_0x30);
            }
        }
    } else if (life) {
        fn_710116a170(life, self->owner->field_0x30);
    }

    if (UnkWorld* effects = Effects(self)) {
        if (auto* part = reinterpret_cast<UnkPulsePart_l438c40*>(fn_7101152b90(effects, kPulseEffect))) {
            f32 alpha = self->last_angle / kPi;
            self->last_angle = self->angle;
            part->SetAlpha(alpha);
        }
    }
}
