// behaviortree::CEmmyPatrolBaseAction's unit (tools/tu_map.py unit 803): the patrol point at an index of an
// array of them, growing the array up to it with zeroed points when the index is past the end
// (CRntVector::GrowAt written out).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a47d80[];

struct UnkPatrolCell_l515ffc {
    u32 x;
    u32 y;
};

// A cell of the patrol's grid in a polymorphic wrapper.
struct UnkPatrolPoint_l515ffc {
    void** vtable = g_unk_7101a47d80 + 2;
    UnkPatrolCell_l515ffc cell;

    UnkPatrolPoint_l515ffc() = default;
    UnkPatrolPoint_l515ffc(UnkPatrolPoint_l515ffc&& other) {
        cell.x = other.cell.x;
        cell.y = other.cell.y;
    }
    ~UnkPatrolPoint_l515ffc() { reinterpret_cast<void (*)(UnkPatrolPoint_l515ffc*)>(vtable[0])(this); }
};
static_assert(sizeof(UnkPatrolPoint_l515ffc) == 0x10, "UnkPatrolPoint_l515ffc layout");

using UnkPatrolPoints_l515ffc = base::global::CRntVector<UnkPatrolPoint_l515ffc>;

// Appends zeroed points until the array holds `n`; the capacity is there already.
// CLEANUP(steering): loop pragma: keeps the fill loop from being unrolled by two
static inline void FillTo(UnkPatrolPoints_l515ffc* self, u32 n) {
#pragma clang loop unroll(disable)
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkPatrolPoint_l515ffc();
    self->count = n;
}

// CLEANUP(steering): loop pragma: keeps the fill loop of FillTo from being unrolled by two
void* fn_7100515ffc(void* points, u32 index) {
    auto* self = static_cast<UnkPatrolPoints_l515ffc*>(points);
    if (self->grow_on_access && self->count <= index) {
        // First to the next multiple of the step, then to exactly index + 1 points.
        u32 cap = self->capacity;
        if (cap <= index && self->step != 0) {
            u32 grown = self->GrownCapacity(index);
            if (cap < grown) {
                self->Reserve(grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            self->Reserve(n);
        FillTo(self, n);
    }
    return &self->data[index];
}
