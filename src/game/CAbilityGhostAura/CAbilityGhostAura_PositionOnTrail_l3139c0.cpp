// CAbilityGhostAura unit: the position on the recorded trail at a time (turned into a distance by the ability's
// speed), moving the trail's cursor forward; also reports a marked point passed on the way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l310164 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};

using UnkGhostAuraTrail_l310164 = base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>;

struct UnkGhostAuraEntry_b0040;
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);

struct UnkTrailActor_l3139c0 {
    u8 pad_0x0[0x38];
    Transform transform;
};

struct UnkTrailOwner_l3139c0 {
    u8 pad_0x0[0x30];
    UnkTrailActor_l3139c0* actor;
};

struct UnkTrailWalker_l3139c0 {
    u8 pad_0x0[0xc0];
    UnkTrailOwner_l3139c0* owner;
    u8 pad_0xc8[0x3c8 - 0xc8];
    UnkGhostAuraTrail_l310164 trail;  // 0x3c8
    u8 pad_0x3f0[0x458 - 0x3f0];
    u32 cursor;  // 0x458
    u8 pad_0x45c[0x470 - 0x45c];
    f32 speed;  // 0x470
    u8 pad_0x474[0x496 - 0x474];
    bool field_0x496;  // the mark of the point at the cursor
};
static_assert(__builtin_offsetof(UnkTrailWalker_l3139c0, field_0x496) == 0x496, "layout");

struct UnkGhostAura_b0040;
struct UnkGhostAuraPos_b0040;

// Makes room for the element at `index` and sets the count to hold it.
static inline void GrowTo(UnkGhostAuraTrail_l310164* trail, u32 index) {
    u32 cap = trail->capacity;
    if (cap <= index && trail->step != 0) {
        u32 new_capacity = trail->GrownCapacity(index);
        if (cap < new_capacity) {
            auto* p = static_cast<UnkGhostAuraTrailPoint_l310164*>(trail->allocator->Allocate(
                (u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l310164), 8, trail->flags));
            if (trail->data) {
                UnkGhostAuraTrailPoint_l310164* src = trail->data;
                UnkGhostAuraTrailPoint_l310164* dst = p;
                for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                    new (dst) UnkGhostAuraTrailPoint_l310164(*src);
                trail->allocator->Free(trail->data);
            }
            trail->data = p;
            trail->capacity = new_capacity;
        }
    }
    fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(trail), index + 1);
}

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraTrailPoint_l310164& At(UnkGhostAuraTrail_l310164* trail, u32 index) {
    if (trail->grow_on_access && index >= trail->count)
        GrowTo(trail, index);
    return trail->data[index];
}

// The same, with the two tests the other way round.
static inline UnkGhostAuraTrailPoint_l310164& AtRangeFirst(UnkGhostAuraTrail_l310164* trail, u32 index) {
    if (index >= trail->count && trail->grow_on_access)
        GrowTo(trail, index);
    return trail->data[index];
}

// The last element.
static inline UnkGhostAuraTrailPoint_l310164& Last(UnkGhostAuraTrail_l310164* trail) {
    return At(trail, trail->count - 1);
}

// The point at `distance` along the trail, between two of its points; false when they coincide.
static inline bool Interpolate(const UnkGhostAuraTrailPoint_l310164& prev, const UnkGhostAuraTrailPoint_l310164& next,
                               f32 distance, Vector3* out) {
    const Vector3 delta = next.pos - prev.pos;
    f32 length_sq = LengthSq(delta);
    if (length_sq > 0.0f) {
        f32 t = (distance - prev.walked) / sqrtf(length_sq);
        *out = Vector3(prev.pos.x + delta.x * t, prev.pos.y + delta.y * t, delta.z * t + prev.pos.z);
        return true;
    }
    return false;
}

static inline bool IsNear(f32 value, f32 center, f32 epsilon) {
    return center - epsilon <= value && center + epsilon >= value;
}

// The position between the point at the cursor, which was just moved, and the one before it.
static inline bool PositionBehindCursor(UnkTrailWalker_l3139c0* self, Vector3* out, bool* passed_mark,
                                        Vector3* mark_pos, f32 distance) {
    UnkGhostAuraTrail_l310164* trail = &self->trail;
    if (self->cursor == 0 || self->cursor >= trail->count) {
        *out = Last(trail).pos;
        return true;
    }
    const UnkGhostAuraTrailPoint_l310164& prev = At(trail, self->cursor - 1);
    const UnkGhostAuraTrailPoint_l310164& next = At(trail, self->cursor);
    self->field_0x496 = next.field_0x10;
    if (prev.field_0x10 && passed_mark && mark_pos) {
        *passed_mark = true;
        *mark_pos = prev.pos;
    }
    return Interpolate(prev, next, distance, out);
}

// The position before the point at the cursor, or that point when it is close enough.
static inline bool PositionBeforeCursor(UnkTrailWalker_l3139c0* self, Vector3* out, f32 distance) {
    UnkGhostAuraTrail_l310164* trail = &self->trail;
    const UnkGhostAuraTrailPoint_l310164& at = trail->data[self->cursor];
    self->field_0x496 = at.field_0x10;
    if (self->cursor == 0 || IsNear(at.walked, distance, 0.1f)) {
        *out = at.pos;
        return true;
    }
    const UnkGhostAuraTrailPoint_l310164& prev = At(trail, self->cursor - 1);
    const UnkGhostAuraTrailPoint_l310164& next = At(trail, self->cursor);
    return Interpolate(prev, next, distance, out);
}

// Moves the cursor to the first point at `distance` or beyond, or past the last one.
static inline void AdvanceCursor(UnkTrailWalker_l3139c0* self, f32 distance) {
    while (self->trail.data[self->cursor].walked < distance) {
        if (++self->cursor >= self->trail.count)
            return;
    }
}

// NON_MATCHING(minor): the order of the two moves that save the first two arguments
bool fn_71003139c0(UnkGhostAura_b0040* aura, UnkGhostAuraPos_b0040* pos, void* passed_mark, void* mark_pos, f32 time) {
    UnkTrailWalker_l3139c0* self = reinterpret_cast<UnkTrailWalker_l3139c0*>(aura);
    Vector3* out = reinterpret_cast<Vector3*>(pos);
    UnkGhostAuraTrail_l310164* trail = &self->trail;
    if (self->cursor >= trail->count) {
        if (trail->count != 0)
            *out = Last(trail).pos;
        else
            *out = self->owner->actor->transform.GetTranslation();
        return true;
    }

    f32 distance = self->speed * time;
    if (!(distance <= AtRangeFirst(trail, self->cursor).walked)) {
        AdvanceCursor(self, distance);
        return PositionBehindCursor(self, out, static_cast<bool*>(passed_mark), static_cast<Vector3*>(mark_pos),
                                    distance);
    }
    return PositionBeforeCursor(self, out, distance);
}
