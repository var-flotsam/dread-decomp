// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): extends the search path by one
// step, to the child of its last record that lies most along the direction the path is heading.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkVec2.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

struct UnkRecord_b257g;
struct UnkChild_b257g;
void CollectRecordChildrenAcceptedByFilter(void* self, bool a, u32 b, base::global::CRntVector<void*>* out);

struct UnkEmmyAI_l51aaec {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l51aaec*)>(vtable[0])(this);
    }
};

struct UnkEmmyActor_l51aaec {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38
    u8 pad_0x68[0x1d8];
    UnkEmmyAI_l51aaec* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkEmmyActor_l51aaec, ai) == 0x240, "layout");

// A step of the path: the record it stands on (which starts with its position) and the step before.
struct UnkPathStep_l51aaec {
    void* vtable;
    UnkRecord_b257g* record;      // 0x8
    UnkPathStep_l51aaec* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c

    UnkPathStep_l51aaec(UnkRecord_b257g* record, UnkPathStep_l51aaec* parent)
        : vtable(g_unk_7101a47fa8 + 2), record(record), parent(parent), cost(3.4028235e38f),
          estimate(3.4028235e38f) {}
};

struct UnkPathNode_l51aaec {
    UnkPathStep_l51aaec step;
    UnkPathNode_l51aaec* next;  // 0x20

    UnkPathNode_l51aaec(UnkRecord_b257g* record, UnkPathStep_l51aaec* parent) : step(record, parent), next(nullptr) {}
};

// The path's steps, a singly linked list.
struct UnkPathList_l51aaec {
    u32 count;                    // 0x0
    UnkPathNode_l51aaec* head;    // 0x8
    UnkPathNode_l51aaec* tail;    // 0x10
    base::IAllocator* allocator;  // 0x18
    u32 flags;                    // 0x20

    // The step at `index`, or null.
    UnkPathStep_l51aaec* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkPathNode_l51aaec** link = &head;
        for (u32 i = 0; i < count; ++i) {
            UnkPathNode_l51aaec* node = *link;
            if (i == index)
                return &node->step;
            link = &node->next;
        }
        return nullptr;
    }

    void PushBack(UnkRecord_b257g* record, UnkPathStep_l51aaec* parent) {
        void* memory = allocator->Allocate(sizeof(UnkPathNode_l51aaec), 8, flags);
        if (!memory)
            return;
        UnkPathNode_l51aaec* node = new (memory) UnkPathNode_l51aaec(record, parent);
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }
};

struct UnkPath_l51aaec {
    void* vtable;
    UnkPathList_l51aaec list;  // 0x8
};

struct UnkEmmySearchingAction_b0068 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51aaec* actor;  // 0x18
    u8 pad_0x20[0x12af0 - 0x20];
    bool field_0x12af0;
    u8 pad_0x12af1[0xf];
    UnkPath_l51aaec path;  // 0x12b00
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_b0068, path.list.flags) == 0x12b28, "layout");

UnkVec2 fn_710055657c(UnkEmmyAI_l51aaec* ai, const base::math::CVector2D* from, const base::math::CVector2D* to,
                      bool normalize);

static inline const base::math::CVector2D* Position(const void* record) {
    return static_cast<const base::math::CVector2D*>(record);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710051aaec(UnkEmmySearchingAction_b0068* self) {
    UnkEmmyAI_l51aaec* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return;
    if (self->path.list.count == 0)
        return;

    self->field_0x12af0 = true;
    UnkPathStep_l51aaec* last = self->path.list.At(self->path.list.count - 1);
    UnkRecord_b257g* record = last->record;
    UnkRecord_b257g* previous = nullptr;
    if (self->path.list.count >= 2)
        previous = self->path.list.At(self->path.list.count - 2)->record;

    base::global::CRntVector<void*> children(0xf);
    CollectRecordChildrenAcceptedByFilter(record, false, 0, &children);

    base::math::CVector2D from;
    if (previous) {
        from.x = Position(previous)->x;
        from.y = Position(previous)->y;
    } else {
        f32(*m)[4] = self->actor->transform;
        f32 x = m[0][3];
        f32 y = m[1][3];
        f32 z = m[2][3];
        base::math::CVector3D position;
        position.x = x;
        position.y = y;
        position.z = z;
        fn_710007b430(&from, &position);
    }

    UnkVec2 heading = fn_710055657c(ai, &from, Position(record), true);
    void* best = nullptr;
    f32 bestScore = -1.0f;
    for (u32 i = 0; i < children.count; ++i) {
        void* child = children[i];
        if (child == previous)
            continue;
        UnkVec2 direction = fn_710055657c(ai, Position(record), Position(child), false);
        f32 score = heading.x * direction.x + heading.y * direction.y;
        if (score > bestScore) {
            bestScore = score;
            best = child;
        }
    }
    if (best)
        self->path.list.PushBack(static_cast<UnkRecord_b257g*>(best), last);
    children.Free();
}
