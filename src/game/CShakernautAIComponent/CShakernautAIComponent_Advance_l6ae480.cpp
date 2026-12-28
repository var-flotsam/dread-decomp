// CShakernautAIComponent unit: moves one of the two tracked points a step the way the owner faces and records an
// impact there; whether the ground still goes on from the new point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// One slot: a timer (below zero when idle) and a counted object released with the slot.
struct UnkShakernautSlot_l6ae480 {
    f32 timer;
    u32 field_0x4;
    u64 field_0x8;
    u64 field_0x10;
    base::RefCounted* object;  // 0x18

    UnkShakernautSlot_l6ae480() : field_0x8(0), field_0x10(0), object(nullptr) {
        timer = -1.0f;
        field_0x4 = 0;
    }
};
static_assert(sizeof(UnkShakernautSlot_l6ae480) == 0x20, "layout");

using UnkShakernautSlots_l6ae480 = base::global::CRntVector<UnkShakernautSlot_l6ae480>;

// Grows the array's storage to hold n slots.
struct UnkVector_71006b2318;
void fn_71006b2318(UnkVector_71006b2318* self, u32 capacity);

struct UnkShkImpact_ovb0041;
struct UnkShkPoint_ovb0041;
struct UnkShkTarget_ovb0041;
void fn_71006b14ec(UnkShkImpact_ovb0041* self, const UnkShkPoint_ovb0041* at, bool unused, UnkShkTarget_ovb0041* target);

struct UnkShakernautAI_l6ae480;
bool fn_71006b17d0(UnkShakernautAI_l6ae480* self, bool forward, const CVector2D* from, f32* distance);

struct UnkAdvanceOwner_l6ae480 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
};

// The two tracks: each a point that advances and the slots of the impacts it leaves.
struct UnkTracks_l6ae480 {
    UnkShakernautSlots_l6ae480 slots_a;  // 0x0
    UnkShakernautSlots_l6ae480 slots_b;  // 0x28
    bool active[2];                      // 0x50
    u32 done[2];                         // 0x54
    f32 elapsed[2];                      // 0x5c
    CVector2D pos_a;                     // 0x64
    CVector2D pos_b;                     // 0x6c
};
static_assert(__builtin_offsetof(UnkTracks_l6ae480, pos_b) == 0x6c, "layout");

struct UnkAdvance_l6ae480 {
    u8 pad_0x0[0x30];
    UnkAdvanceOwner_l6ae480* owner;  // 0x30
    u8 pad_0x38[0x14818 - 0x38];
    UnkTracks_l6ae480 tracks;  // 0x14818
};
static_assert(__builtin_offsetof(UnkAdvance_l6ae480, tracks) == 0x14818, "layout");

// The slot at `index`; the array first grows to hold it.
static inline UnkShakernautSlot_l6ae480& SlotAt(UnkShakernautSlots_l6ae480& slots, u32 index) {
    if (slots.grow_on_access && slots.count <= index) {
        u32 capacity = slots.capacity;
        if (capacity <= index && slots.step != 0)
            capacity = slots.GrownCapacity(index);
        fn_71006b2318(reinterpret_cast<UnkVector_71006b2318*>(&slots), capacity);
        u32 n = index + 1;
        fn_71006b2318(reinterpret_cast<UnkVector_71006b2318*>(&slots), n);
        for (u32 i = slots.count; i < n; ++i)
            new (&slots.data[i]) UnkShakernautSlot_l6ae480();
        slots.count = n;
    }
    return slots.data[index];
}

static inline CVector3D ColumnZ(const base::math::Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

static inline f32 Dot(const CVector2D& a, const CVector2D& b) { return a.x * b.x + a.y * b.y; }

// Whether the owner faces along `axis`.
static inline bool Faces(const UnkAdvanceOwner_l6ae480* owner, const CVector2D& axis) {
    CVector2D facing;
    const CVector3D forward = ColumnZ(fn_710002614c(&owner->xform));
    fn_710007b430(&facing, &forward);
    return Dot(facing, axis) > 0.0f;
}

// Whether the ground goes on ahead of `pos`, the way the owner faces.
static inline bool GroundAhead(UnkAdvance_l6ae480* self, CVector2D pos, const CVector2D& axis) {
    f32 distance = 50.0f;
    bool ahead;
    {
        CVector2D facing;
        const CVector3D forward = ColumnZ(fn_710002614c(&self->owner->xform));
        fn_710007b430(&facing, &forward);
        ahead = Dot(facing, axis) > 0.0f;
    }
    const CVector2D from = pos;
    return fn_71006b17d0(reinterpret_cast<UnkShakernautAI_l6ae480*>(self), ahead, &from, &distance);
}

static inline void RecordImpact(UnkAdvance_l6ae480* self, UnkShakernautSlot_l6ae480* slot, const CVector2D* pos) {
    fn_71006b14ec(reinterpret_cast<UnkShkImpact_ovb0041*>(slot), reinterpret_cast<const UnkShkPoint_ovb0041*>(pos), false,
                  reinterpret_cast<UnkShkTarget_ovb0041*>(self->owner));
}

bool fn_71006ae480(UnkAdvance_l6ae480* self, bool first) {
    const CVector2D right = {1.0f, 0.0f};
    UnkTracks_l6ae480& tracks = self->tracks;
    if (first) {
        const f32 length = tracks.done[0] == 0 ? 150.0f : 100.0f;
        const bool ahead = Faces(self->owner, right);
        const f32 step_y = right.y * length;
        CVector2D moved;
        if (ahead) {
            tracks.pos_a.x = moved.x = right.x * length + tracks.pos_a.x;
            tracks.pos_a.y = moved.y = step_y + tracks.pos_a.y;
        } else {
            tracks.pos_a.x = moved.x = tracks.pos_a.x - right.x * length;
            tracks.pos_a.y = moved.y = tracks.pos_a.y - step_y;
        }
        const CVector2D* point = &tracks.pos_a;
        const bool goes_on = GroundAhead(self, moved, right);
        RecordImpact(self, &SlotAt(tracks.slots_a, tracks.done[0]), point);
        if (!goes_on)
            return false;
    } else {
        const f32 length = tracks.done[1] == 0 ? 150.0f : 100.0f;
        const bool ahead = Faces(self->owner, right);
        const f32 step_y = right.y * length;
        CVector2D moved;
        if (ahead) {
            tracks.pos_b.x = moved.x = right.x * length + tracks.pos_b.x;
            tracks.pos_b.y = moved.y = step_y + tracks.pos_b.y;
        } else {
            tracks.pos_b.x = moved.x = tracks.pos_b.x - right.x * length;
            tracks.pos_b.y = moved.y = tracks.pos_b.y - step_y;
        }
        const CVector2D* point = &tracks.pos_b;
        const bool goes_on = GroundAhead(self, moved, right);
        RecordImpact(self, &SlotAt(tracks.slots_b, tracks.done[1]), point);
        if (!goes_on)
            return false;
    }
    return true;
}
