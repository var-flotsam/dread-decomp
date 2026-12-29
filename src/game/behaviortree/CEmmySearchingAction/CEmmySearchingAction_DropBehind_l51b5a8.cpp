// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): drops from a list of records those that lie
// well behind the direction the path is heading in at a given step, unless the step before stands on them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/behaviortree/UnkPathStepNode.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;

struct UnkChild_b257g;         // A record of the search graph; it starts with its position.

static inline const CVector2D& PositionOf_l51b5a8(const UnkChild_b257g* record) {
    return *reinterpret_cast<const CVector2D*>(record);
}

// A 2D position returned through memory (it has a copy constructor of its own).
struct UnkPos2_l51b5a8 : CVector2D {
    UnkPos2_l51b5a8(const UnkPos2_l51b5a8& other) : CVector2D(other) {}
};

// One step of the path: the record it stands on and the step it was reached from.
struct UnkPathStep_l51b5a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkPos2_l51b5a8 GetPosition();
    UnkChild_b257g* record;    // 0x8
    UnkPathStep_l51b5a8* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c
};

// The path's steps, a singly linked list.
struct UnkPathList_l51b5a8 {
    u32 count;                                   // 0x0
    UnkPathStepNode<UnkPathStep_l51b5a8>* head;  // 0x8

    // The step at `index`, or null.
    UnkPathStep_l51b5a8* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkPathStepNode<UnkPathStep_l51b5a8>** link = &head;
        for (u32 i = 0; i < count; ++i) {
            UnkPathStepNode<UnkPathStep_l51b5a8>* node = *link;
            if (i == index)
                return &node->step;
            link = &node->next;
        }
        return nullptr;
    }
};

struct UnkEmmySearch_l51b5a8 {
    u8 pad_0x0[0x12b08];
    UnkPathList_l51b5a8 steps;  // 0x12b08
};

void fn_710051b5a8(UnkEmmySearch_l51b5a8* self, u32 index, CRntVector<UnkChild_b257g*>* records) {
    CRntVector<UnkChild_b257g*> candidates(*records);
    UnkPathStep_l51b5a8* step = self->steps.At(index);
    UnkPathStep_l51b5a8* parent = step->parent;
    if (parent) {
        CVector2D heading = step->GetPosition() - step->parent->GetPosition();
        Normalize(heading);

        CRntVector<f32> scores(0xf);
        f32 best = -1.0f;
        for (UnkChild_b257g* record : *records) {
            CVector2D direction = PositionOf_l51b5a8(record) - step->GetPosition();
            Normalize(direction);
            const f32 score = Dot(heading, direction);
            scores.PushBackCopy(score);
            if (score > best)
                best = score;
        }

        const f32 threshold = best - 1.3f;
        for (u32 i = 0; i < candidates.count; ++i) {
            if (scores.GrowAt(i) < threshold && step->parent) {
                UnkChild_b257g* candidate = candidates.data[i];
                if (parent->record != candidate)
                    records->Remove(candidate);
            }
        }
        if (scores.data)
            scores.allocator->Free(scores.data);
    }
    if (candidates.data)
        candidates.allocator->Free(candidates.data);
}
