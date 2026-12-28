// Unit 1128 (tools/tu_map.py): an answer for a path walker by its actor's movement. In state 1: whether the walker's goal is
// within `range`, or a random share of what is left of the path segment. In state 4: from fn_71007080dc, or none, and
// a flag set when the movement's record holds the last node's cell.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkPath442.h"
#include "game/UnkTU376.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

extern "C" int rand();
struct UnkStruct_71003609b8_Target;
UnkStruct_71003609b8_Target* fn_71010cc3bc(void* obj);

bool fn_71007080dc(void* self);

// A cell of the navigation mesh and the side of it.
struct UnkNavCell_l705cec {
    u16 cell;
    u8 side;
    u8 pad_0x3;

    bool IsValid() const { return cell != 0xffff && side != 0xff; }
    bool operator==(const UnkNavCell_l705cec& other) const { return cell == other.cell && side == other.side; }
};

// A record with a list of cells (fn_71002b57bc builds one, fn_71002b5c90 assigns one, fn_71002b6094 destroys one).
struct UnkCellRecord_l705cec {
    u8 pad_0x0[0x2];
    s16 field_0x2;
    u8 pad_0x4[0x1a];
    s16 field_0x1e;
    u8 pad_0x20[0x60];
    UnkNavCell_l705cec* cells;  // 0x80
    u32 cell_count;             // 0x88
    u8 pad_0x8c[0x74];

    UnkCellRecord_l705cec() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    bool Holds(const UnkNavCell_l705cec* cell) const {
        const UnkNavCell_l705cec* end = cells + cell_count;
        for (const UnkNavCell_l705cec* c = cells; c != end; ++c) {
            if (*c == *cell)
                return true;
        }
        return false;
    }
    ~UnkCellRecord_l705cec() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkCellRecord_l705cec& operator=(const UnkCellRecord_l705cec& other) {
        fn_71002b5c90(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
        return *this;
    }
};
static_assert(sizeof(UnkCellRecord_l705cec) == 0x100, "layout");

struct UnkMovement_l705cec {
    u8 pad_0x0[0x974];
    f32 x;              // 0x974
    f32 y;              // 0x978
    u8 pad_0x97c[0x8];
    u32 segment;        // 0x984
    u8 pad_0x988[0xee8];
    UnkCellRecord_l705cec record;  // 0x1870
    bool has_record;     // 0x1970
    u8 pad_0x1971[0x32];
    bool field_0x19a3;

    // The distance to `point` in the plane.
    f32 DistanceTo(const Vector3& point) const {
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&point));
        f32 dx = flat.x - x;
        f32 dy = flat.y - y;
        return sqrtf(dx * dx + dy * dy);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l705cec, field_0x19a3) == 0x19a3, "layout");

// The AI's path: its points (UnkPath442's layout).
struct UnkAIPath_l705cec {
    CVector3D* points;  // 0x0
    u32 count;          // 0x8
    u8 pad_0xc[0x20];
    u8 closed;          // 0x2c

    u32 SegmentCount() const { return count - ((closed == 0) & (count != 0)); }
    const UnkPath442* AsPath() const { return reinterpret_cast<const UnkPath442*>(this); }
};

struct UnkAI_l705cec {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkAIPath_l705cec path;  // 0x68

    // vtable slot 0x6e8
    bool vf_0x6e8() { return reinterpret_cast<bool (*)(UnkAI_l705cec*)>(vtable[0xdd])(this); }
};

struct UnkActor_l705cec {
    u8 pad_0x0[0x218];
    UnkMovement_l705cec* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkAI_l705cec* ai;              // 0x240
};

struct UnkPathNode_l705cec {
    u8 pad_0x0[0x8];
    UnkNavCell_l705cec cell;  // 0x8
    u8 pad_0xc[0xd];
    u8 side;                  // 0x19
    u16 field_0x1a;
    u8 pad_0x1c[0x1a];
    s16 field_0x36;
    u8 pad_0x38[0x20];
    bool field_0x58;
    f32 min_from_start;       // 0x5c
    f32 min_to_end;           // 0x60
    u8 pad_0x64[0xbc];
};
static_assert(sizeof(UnkPathNode_l705cec) == 0x120, "layout");

struct UnkPathNodeList_l705cec {
    void** vtable;
    u32 field_0x8;
    // Room for 530 nodes.
    alignas(UnkPathNode_l705cec) u8 storage[530 * sizeof(UnkPathNode_l705cec)];  // 0xc

    UnkPathNode_l705cec& operator[](u32 i) { return reinterpret_cast<UnkPathNode_l705cec*>(storage)[i]; }
    // vtable slot 0x28
    u32 Count() { return reinterpret_cast<u32 (*)(UnkPathNodeList_l705cec*)>(vtable[5])(this); }
};

struct UnkPathWalker_l705cec {
    u8 pad_0x0[0x12ac8];
    UnkPathNodeList_l705cec list;  // 0x12ac8
    u8 pad_0x37f18[0xb0];
    u32 current;                   // 0x37fc8
    Vector3 goal;                  // 0x37fcc
    u8 pad_0x37fd8[0x4];
    bool field_0x37fdc;
};
static_assert(__builtin_offsetof(UnkPathWalker_l705cec, current) == 0x37fc8, "layout");
static_assert(__builtin_offsetof(UnkPathWalker_l705cec, field_0x37fdc) == 0x37fdc, "layout");

struct UnkWalkerUser_l705cec {
    u8 pad_0x0[0x8];
    f32 factor;                     // 0x8
    UnkActor_l705cec* owner;        // 0x10
    UnkPathWalker_l705cec* walker;  // 0x18
    bool field_0x20;
};

// The squared distance between the two points in the plane.
static inline f32 DistanceSquared_l705cec(const Vector3& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static inline f32 Random01() {
    return (rand() & 0x7fff) * (1.0 / 32767.0);
}

bool fn_7100705cec(UnkWalkerUser_l705cec* self, f32 range, f32 s1) {
    UnkMovement_l705cec* movement = self->owner->movement;
    if (!movement)
        return false;

    if (fn_71010cc3a4(movement) == 1) {
        if (self->field_0x20) {
            self->field_0x20 = false;
            return true;
        }
        if (s1 + 0.1f >= 0.0f && s1 - 0.1f <= 0.0f)
            return true;

        UnkPathWalker_l705cec* walker = self->walker;
        u32 index = walker->current;
        if (index == ~0u)
            return false;
        const UnkPathNode_l705cec& node = walker->list[index];
        Vector3 goal = walker->goal;
        f32 distance = movement->DistanceTo(goal);
        bool near;
        if (node.field_0x1a == 0xffff)
            near = distance <= range;
        else
            near = node.field_0x36 == -1 && distance <= range;
        if (!self->owner)
            return near;
        UnkAI_l705cec* ai = self->owner->ai;
        if (node.field_0x1a == 0xffff || near || ai == nullptr)
            return near;
        if (node.field_0x36 == -1 || !node.field_0x58)
            return false;
        if (movement->segment > ai->path.SegmentCount())
            return false;
        const UnkNavCell_l705cec* cell =
            reinterpret_cast<const UnkNavCell_l705cec*>(GetPathSegmentEntryOrFallback(ai->path.AsPath(), movement->segment));
        if (cell->IsValid() && cell->cell == node.field_0x1a && cell->side == node.side) {
            // True once the end of the segment on the goal's side is near enough, by a random factor.
            u32 segment = movement->segment;
            CVector3D* points = ai->path.points;
            UnkSegment2D line(reinterpret_cast<const CVector2D&>(points[segment]),
                              reinterpret_cast<const CVector2D&>(
                                  ai->path.count - 1 == segment ? points[0] : points[segment + 1]));
            f32 length = fn_710035e544(ai->path.AsPath(), movement->segment);
            f32 dx = movement->x - line.start.x;
            f32 dy = movement->y - line.start.y;
            f32 travelled = sqrtf(dx * dx + dy * dy);
            f32 min_from_start = node.min_from_start;
            if (travelled >= min_from_start) {
                f32 remaining = length - travelled;
                f32 min_to_end = node.min_to_end;
                if (remaining >= min_to_end) {
                    bool towards_start =
                        DistanceSquared_l705cec(goal, line.start) < DistanceSquared_l705cec(goal, line.end);
                    f32 left = towards_start ? travelled : remaining;
                    f32 minimum = towards_start ? min_from_start : min_to_end;
                    if (minimum > self->factor * left) {
                        self->factor = Random01() * 0.3f + 0.5f;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    if (!fn_71010cc3bc(movement))
        return false;
    if (fn_71010cc3a4(movement) != 4)
        return false;
    if (!movement->field_0x19a3) {
        if (!fn_71007080dc(self))
            return false;
        self->walker->field_0x37fdc = true;
        return true;
    }
    if (self->field_0x20 || !self->owner)
        return false;
    UnkAI_l705cec* ai = self->owner->ai;
    if (!ai)
        return false;
    if (!ai->vf_0x6e8())
        return false;
    UnkPathWalker_l705cec* walker = self->walker;
    u32 index = walker->current;
    if (index == ~0u || index != walker->list.Count() - 1)
        return false;
    // Whether the movement's record holds the last node's cell.
    UnkCellRecord_l705cec record;
    if (movement->has_record)
        record = movement->record;
    if (movement->has_record && record.field_0x2 != -1 && record.field_0x1e != -1) {
        if (record.Holds(&walker->list[index].cell))
            self->field_0x20 = true;
    }
    return false;
}
