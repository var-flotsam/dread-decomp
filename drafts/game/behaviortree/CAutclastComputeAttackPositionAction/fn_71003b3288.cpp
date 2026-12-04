// behaviortree::CAutclastComputeAttackPositionAction's unit: looks for a point on the owner's AI path from
// which to charge the target, probing from four sides of it, then falls back to fn_71003b3e10's pick, and
// stores the point and the edge's normal under the action's two keys. Names and layouts are placeholders.
#include <math.h>

#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPath.h"
#include "game/UnkActor.h"
#include "game/UnkContact2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::ReflectedObject;

struct UnkAIPathVertex {
    CVector2D pos;
    f32 field_0x8;
};

inline u32 UnkAIPath::EdgeCount() const { return count - (!closed & (count != 0)); }
inline void UnkAIPath::Edge(UnkSegment2D* seg, u32 i) const { new (seg) UnkSegment2D(vertices[i].pos, (count - 1 == i ? vertices : &vertices[i + 1])->pos); }

struct UnkCachedSegment2D {
    f32 x0, y0;  // 0x0
    f32 x1, y1;  // 0x8
    f32 length;  // 0x10, < 0 when not computed yet
};

struct UnkVec2fP {
    f32 x, y;
};

struct UnkContact_710012be70;
struct UnkSelf;
struct UnkAutclastAction_ovb0088;

f32 fn_7100125f00(UnkCachedSegment2D* self, const UnkVec2fP* p);
bool fn_710012be70(const UnkSegment2D* a, const UnkSegment2D* b, UnkContact_710012be70* out, bool collinear,
                   f32 tolerance);
void fn_71003b50c4(f32* pos, const f32* dir);
f32 fn_710035e5f8(const UnkAIPath* self, u32 edge_from, u32 edge_to, f32 t_from, f32 t_to);
void fn_7100395600(UnkSelf* behavior, void* record, const CVector3D* value);
f32 fn_71003b5d1c(const CVector2D* dir, ReflectedObject* char_class);
bool fn_71003b381c(UnkAutclastAction_ovb0088* self, u32 edge, UnkAIPath* path, CVector2D* pos);
void fn_71003b3e10(UnkAutclastAction_ovb0088* self, UnkAIPath* path, const CVector2D* target, s32* edge,
                   CVector2D* pos);

// The four directions the target is approached from, each a quarter turn from the last.
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101647de8[4];

struct UnkAutclastTunable_l3b3288 {
    u8 pad_0x0[0x2c];
    f32 spot_spacing;  // 0x2c
};

struct UnkAutclastMovement_l3b3288 {
    u8 pad_0x0[0x984];
    u32 edge;  // 0x984
    u8 pad_0x988[0x18];
    UnkCachedSegment2D segment;  // 0x9a0
};

struct UnkAutclastAI_l3b3288 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x50];
    UnkAIPath path;  // 0x68
};
static_assert(__builtin_offsetof(UnkAutclastAI_l3b3288, path) == 0x68, "path");

struct UnkComputeAttackPosition_l3b3288 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0xc];
    CVector3D attack_pos;  // 0x2c
    bool found;            // 0x38
    u8 pad_0x39[7];
    u8 pos_key[8];     // 0x40
    u8 normal_key[8];  // 0x48
};

struct UnkAutclastAIClassTag_l3b3288;
template <>
struct base::reflection::UnkCastTraits<UnkAutclastAIClassTag_l3b3288> {
    static const CType* type() { return fn_71003ba008(); }
};

static inline void FlatPosition(CVector2D* out, const UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    CVector3D pos = {x, y, z};
    fn_710007b430(out, &pos);
}

// How far the Autclast reaches charging along `dir`.
inline f32 ChargeReach(CVector2D dir, ReflectedObject* char_class) { return fn_71003b5d1c(&dir, char_class); }

// Whether the actor can charge from `from` along `dir`.
inline bool IsChargeClear(UnkActor* actor, const CVector2D* from, CVector2D dir) {
    return fn_71003b514c(reinterpret_cast<UnkAutclastBody_ovb0088*>(actor), from, &dir);
}

bool fn_71003b3288(UnkAutclastAction_ovb0088* action) {
    auto* self = reinterpret_cast<UnkComputeAttackPosition_l3b3288*>(action);
    UnkActor* target = fn_7100d7c990(self->actor);
    self->found = false;
    if (!target)
        return false;
    auto* movement = static_cast<UnkAutclastMovement_l3b3288*>(self->actor->field_0x218);
    if (fn_71010cc3a4(movement) != 1)
        return false;

    CVector2D own_pos;
    FlatPosition(&own_pos, self->actor);
    CVector2D target_pos;
    FlatPosition(&target_pos, target);
    auto* ai = static_cast<UnkAutclastAI_l3b3288*>(self->actor->field_0x240);
    CVector2D best_pos;
    FlatPosition(&best_pos, target);
    CVector3D best_normal;
    best_normal.x = 0;
    best_normal.y = 0;
    best_normal.z = 0;

    f32 dx = own_pos.x - target_pos.x;
    f32 dy = own_pos.y - target_pos.y;
    f32 best_dist = sqrtf(dx * dx + dy * dy);
    u32 from_edge = movement->edge;
    UnkAIPath* path = &ai->path;
    f32 from_t = fn_7100125f00(&movement->segment, reinterpret_cast<const UnkVec2fP*>(&own_pos));

    for (u64 side = 0; side < 4; side++) {
        ReflectedObject* obj = static_cast<UnkAutclastAI_l3b3288*>(self->actor->field_0x240)->char_class;
        ReflectedObject* char_class =
            obj ? base::reflection::refl_CastTo<UnkAutclastAIClassTag_l3b3288>(obj) : nullptr;
        f32 dir_x = g_unk_7101647de8[side].x;
        f32 dir_y = g_unk_7101647de8[side].y;
        f32 reach = ChargeReach({-dir_x, -dir_y}, char_class);
        f32 spacing = reinterpret_cast<UnkAutclastTunable_l3b3288*>(&g_unk_71726bd2c8)->spot_spacing;
        const CVector2D& across = g_unk_7101647de8[(side + 1) % 4];
        f32 across_x = across.x;
        f32 across_y = across.y;
        for (f32 k = -1.5f; k <= 1.6f; k += 1.5f) {
            CVector2D start;
            start.x = target_pos.x + spacing * (k * across_x);
            start.y = target_pos.y + spacing * (k * across_y);
            UnkSegment2D probe(start, CVector2D{dir_x * reach + start.x, dir_y * reach + start.y});

            CVector2D hit = {0, 0};
            bool hit_found = false;
            u32 hit_edge = 0;
            f32 hit_dist = 1.7446744e+19f;
            for (u32 e = 0; e < path->EdgeCount(); e++) {
                UnkSegment2D edge;
                path->Edge(&edge, e);
                UnkContact2D contact = {};
                if (!fn_710012be70(&edge, &probe, reinterpret_cast<UnkContact_710012be70*>(&contact), false,
                                   0.0f))
                    continue;
                CVector2D point;
                fn_710007b430(&point, &contact.point);
                CVector2D away = {-dir_x, -dir_y};
                fn_71003b50c4(&point.x, &away.x);
                f32 px = point.x - target_pos.x;
                f32 py = point.y - target_pos.y;
                f32 d = px * px + py * py;
                if (d < hit_dist) {
                    hit_dist = d;
                    hit_found = true;
                    hit_edge = e;
                    hit = point;
                }
            }
            if (!hit_found || !fn_71003b381c(action, hit_edge, path, &hit))
                continue;
            if (!IsChargeClear(self->actor, &hit, {-dir_x, -dir_y}))
                continue;
            UnkSegment2D edge;
            path->Edge(&edge, hit_edge);
            f32 t = fn_7100125f00(reinterpret_cast<UnkCachedSegment2D*>(&edge), reinterpret_cast<const UnkVec2fP*>(&hit));
            f32 dist = fabsf(fn_710035e5f8(path, from_edge, hit_edge, from_t, t));
            if (!self->found || dist < best_dist) {
                best_pos = hit;
                self->found = true;
                best_dist = dist;
            }
        }
    }

    s32 edge_index = -1;
    CVector2D pos = {0, 0};
    fn_71003b3e10(action, path, &target_pos, &edge_index, &pos);
    if (edge_index >= 0) {
        UnkSegment2D edge;
        path->Edge(&edge, edge_index);
        UnkVec2Result normal = fn_7100125e78(&edge);
        fn_71003b50c4(&pos.x, &normal.x);
        if (fn_71003b514c(reinterpret_cast<UnkAutclastBody_ovb0088*>(self->actor), &pos,
                          reinterpret_cast<const CVector2D*>(&normal))) {
            f32 t = fn_7100125f00(reinterpret_cast<UnkCachedSegment2D*>(&edge), reinterpret_cast<const UnkVec2fP*>(&pos));
            f32 dist = fn_710035e5f8(path, from_edge, edge_index, from_t, t);
            if (!self->found || fabsf(dist) < best_dist) {
                best_pos = pos;
                best_normal.x = normal.x;
                best_normal.y = normal.y;
                best_normal.z = 0;
                self->found = true;
            }
        }
    }

    if (!self->found)
        return false;
    CVector3D attack_pos;
    attack_pos.x = best_pos.x;
    attack_pos.y = best_pos.y;
    attack_pos.z = 0;
    self->attack_pos = attack_pos;
    fn_7100395600(reinterpret_cast<UnkSelf*>(self), self->pos_key, &attack_pos);
    fn_7100395600(reinterpret_cast<UnkSelf*>(self), self->normal_key, &best_normal);
    return true;
}
