// CAbilityGhostAura unit: sweeps the player's capsule along the recorded trail, stretch by stretch, and cuts the
// trail short where an actor or the level is in the way; then writes the trail's length and how much of the way
// asked for it covers. Names and layouts are placeholders.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l310164 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};

using UnkGhostAuraTrail_l310164 = base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>;

struct UnkCastAura_l30d92c;
struct UnkCastShape_l30d92c;
struct UnkGhostAuraEntry_b0040;
struct UnkShape;

// The original's unit defines these two, so the compiler knows they keep none of the pointers; noescape says so here.
bool fn_710030d464(UnkNoArg self, UnkShape* __attribute__((noescape)) shape,
                   const Vector3* __attribute__((noescape)) from, const Vector3* __attribute__((noescape)) dir,
                   f32* __attribute__((noescape)) distance);
bool fn_710030d92c(UnkCastAura_l30d92c* self, UnkCastShape_l30d92c* __attribute__((noescape)) shape,
                   const Vector3* __attribute__((noescape)) from, const Vector3* __attribute__((noescape)) dir,
                   f32* __attribute__((noescape)) distance);
void fn_71003121b0(UnkSelf_710030c0c0* self, UnkGhostAuraTrail_l310164& trail, f32 walked);
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);

constexpr f32 kFar_l3104e8 = 3.40282347e+38f;

struct UnkClipCapsule_l3104e8 {
    void* vtable;
    base::math::Matrix44 transform;  // 0x8
};

struct UnkClipLink_l3104e8 {
    u8 pad_0x0[0x30];
    void* actor;  // 0x30
};

struct UnkClipAura_l3104e8 {
    u8 pad_0x0[0xc0];
    UnkClipLink_l3104e8* link;  // 0xc0
    u8 pad_0xc8[0x490 - 0xc8];
    f32 half_width;  // 0x490
};

// The distances the dash keeps from an actor, by its side and whether the point is on the ground.
struct UnkClipTunables_l3104e8 {
    u8 pad_0x0[0x7c];
    f32 air_margin_2;     // 0x7c
    f32 air_margin_1;     // 0x80
    f32 ground_margin_2;  // 0x84
    f32 ground_margin_1;  // 0x88
};

static inline const UnkClipTunables_l3104e8& Tunables() {
    return reinterpret_cast<const UnkClipTunables_l3104e8&>(g_tunable_ability_ghost_aura);
}

// A polygon collection shape built from one outline.
struct UnkClipPolygon_l3104e8 {
    u8 pad_0x0[0x98];
    bool field_0x98;
    u8 pad_0x99[0x120 - 0x99];

    explicit UnkClipPolygon_l3104e8(UnkTileOutline* outline) {
        fn_7100d62b04(this);
        fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(this), outline);
        field_0x98 = true;
    }
    ~UnkClipPolygon_l3104e8() { fn_7100d62bd8(this); }
};
static_assert(sizeof(UnkClipPolygon_l3104e8) == 0x120, "layout");

// A point of the plane the game plays in, from one in space.
struct UnkClipFlat_l3104e8 : CVector2D {
    explicit UnkClipFlat_l3104e8(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D InSpace(const Vector3& v) {
    return {v.x, v.y, v.z};
}

static inline void AddCorner(UnkTileOutline* outline, const CVector2D& corner) {
    Vector3 point(corner.x, corner.y, 0.0f);
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

static inline u32 Count(const UnkGhostAuraTrail_l310164& trail) {
    return trail.count;
}

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraTrailPoint_l310164& At(UnkGhostAuraTrail_l310164& trail, u32 index) {
    if (trail.grow_on_access && index >= trail.count) {
        u32 cap = trail.capacity;
        if (cap <= index && trail.step != 0) {
            u32 new_capacity = trail.GrownCapacity(index);
            if (cap < new_capacity) {
                auto* p = static_cast<UnkGhostAuraTrailPoint_l310164*>(trail.allocator->Allocate(
                    (u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l310164), 8, trail.flags));
                if (trail.data) {
                    UnkGhostAuraTrailPoint_l310164* src = trail.data;
                    UnkGhostAuraTrailPoint_l310164* dst = p;
                    for (u32 i = 0; i < trail.count; ++i, ++dst, ++src)
                        new (dst) UnkGhostAuraTrailPoint_l310164(*src);
                    trail.allocator->Free(trail.data);
                }
                trail.data = p;
                trail.capacity = new_capacity;
            }
        }
        fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(&trail), index + 1);
    }
    return trail.data[index];
}

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : !(v >= 1.0f) ? v : 1.0f;
}

// How far the dash stops before an actor.
static inline f32 ActorMargin(const UnkClipAura_l3104e8* self, u32 side, bool on_ground) {
    if (self->link && self->link->actor) {
        if (side == 1) {
            if (on_ground)
                return Tunables().ground_margin_1;
            return Tunables().air_margin_1;
        }
        if (side == 2) {
            if (on_ground)
                return Tunables().ground_margin_2;
            return Tunables().air_margin_2;
        }
    }
    return 0.0f;
}

void fn_71003104e8(UnkSelf_710030c0c0* aura, void* capsule_shape, u32 side, void* a3, void* length_out,
                   UnkGhostAuraTrail_l310164& trail, u32* fraction_out) {
    auto* self = reinterpret_cast<UnkClipAura_l3104e8*>(aura);
    f32* length = static_cast<f32*>(length_out);
    f32* fraction = reinterpret_cast<f32*>(fraction_out);
    if (trail.count <= 1) {
        trail.count = 0;
        *length = 0.0f;
        return;
    }

    const f32 wanted = trail.data[trail.count - 1].walked * Clamp01(*fraction);
    fn_71003121b0(aura, trail, wanted);
    auto* capsule = static_cast<UnkClipCapsule_l3104e8*>(capsule_shape);
    const Vector3 offset(capsule->transform.m[3], capsule->transform.m[7], capsule->transform.m[11]);
    const f32 half_height = fn_7100d60238(capsule);
    const f32 radius = fn_7100d60230(capsule);

    Vector3 prev = At(trail, 0).pos;
    f32 prev_x = prev.x;
    f32 prev_y = prev.y;
    UnkGhostAuraTrailPoint_l310164* prev_point = &At(trail, 0);
    bool clear = true;
    for (u32 i = 1; i < Count(trail); ++i) {
        UnkGhostAuraTrailPoint_l310164& cur = trail.data[i];
        const Vector3 pos = cur.pos;
        const bool is_last = i == Count(trail) - 1;
        const Vector3 delta = pos - Vector3(prev_x, prev_y, prev.z);
        Vector3 dir = Normalized(delta);
        const f32 dir_x = dir.x;
        const f32 dir_y = dir.y;
        const f32 stretch = Length(delta);
        const f32 margin = ActorMargin(self, side, At(trail, i).field_0x10);
        f32 distance = kFar_l3104e8;
        const f32 reach = is_last ? stretch + radius : stretch;

        // The capsule swept over the stretch, as a quad.
        const CVector2D up = CVector2D{0.0f, 1.0f} * (half_height + radius + 0.1f);
        const Vector3 from = offset + Vector3(prev_x, prev_y, prev.z);
        const UnkClipFlat_l3104e8 start(InSpace(from));
        const UnkClipFlat_l3104e8 end(InSpace(from + Vector3(dir_x, dir_y, dir.z) * reach));
        UnkTileOutline outline;
        AddCorner(&outline, start + up);
        AddCorner(&outline, start - up);
        AddCorner(&outline, end - up);
        AddCorner(&outline, end + up);
        fn_7100119f98(&outline, true);
        outline.field_0x2d = true;
        UnkClipPolygon_l3104e8 shape(&outline);

        if (fn_710030d92c(reinterpret_cast<UnkCastAura_l30d92c*>(self), reinterpret_cast<UnkCastShape_l30d92c*>(&shape),
                          &prev, &dir, &distance)) {
            distance -= margin + self->half_width;
            clear = false;
        }
        if (fn_710030d464(UnkNoArg(), reinterpret_cast<UnkShape*>(&shape), &prev, &dir, &distance)) {
            distance -= self->half_width;
            clear = false;
        } else if (distance >= 0.0f && distance < kFar_l3104e8 && distance > reach) {
            cur.pos = Vector3(dir_x, dir_y, dir.z) * distance + Vector3(prev_x, prev_y, prev.z);
            cur.walked = prev_point->walked + distance;
        }

        At(trail, i);  // read, and not used
        if (clear) {
            prev = pos;
            prev_x = pos.x;
            prev_y = pos.y;
            prev_point = &cur;
            continue;
        }

        // Something is in the way: end the trail `distance` past the previous point, which may be before it.
        u32 dropped = i + 1;
        if (!(distance >= 0.0f)) {
            const f32 target = prev_point->walked + distance;
            if (target < 0.0f) {
                for (; i < Count(trail); ++i)
                    trail.data->field_0x11 = true;
            } else {
                for (s32 j = static_cast<s32>(i) - 1; j >= 0; --j) {
                    UnkGhostAuraTrailPoint_l310164& before = At(trail, j);
                    if (before.walked < target) {
                        UnkGhostAuraTrailPoint_l310164& after = At(trail, j + 1);
                        const Vector3 to_after = Normalized(after.pos - before.pos);
                        after.walked = target;
                        after.pos = before.pos + to_after * (target - before.walked);
                        dropped = j + 2;
                        break;
                    }
                }
            }
        } else {
            cur.pos = Vector3(dir_x, dir_y, dir.z) * distance + Vector3(prev_x, prev_y, prev.z);
            cur.walked = prev_point->walked + distance;
        }
        for (u32 j = dropped; j < Count(trail); ++j)
            trail.data[j].field_0x11 = true;
        break;
    }

    fn_71003121b0(aura, trail, wanted);
    if (trail.count != 0) {
        const UnkGhostAuraTrailPoint_l310164 last = trail.data[trail.count - 1];
        *length = last.walked;
        *fraction = Clamp01(wanted / last.walked);
    }
    if (*length < 10.0f) {
        *length = 0.0f;
        *fraction = 1.0f;
        trail.count = 0;
    }
}
