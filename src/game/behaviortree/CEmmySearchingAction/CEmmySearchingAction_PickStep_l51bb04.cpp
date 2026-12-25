// behaviortree::CEmmySearchingAction: among the candidate nodes not yet visited, picks the one whose
// direction from the searcher best lines up with a wanted direction, records it as visited and queues
// a search target for it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>
#include <new>

#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkEmmyAI_l51aaec;

struct UnkEmmyAI_l51bb04 {
    virtual const base::reflection::CType* refl_GetDynamicClass();
};

static inline UnkHeading2D PathHeading(UnkEmmyAI_l51bb04* ai, const CVector2D& from, const CVector2D* to, bool arriving) {
    return fn_710055657c(reinterpret_cast<UnkEmmyAI_l51aaec*>(ai), &from, to, arriving);
}

struct UnkActor_l51bb04 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x1d8];
    UnkEmmyAI_l51bb04* ai;

    CVector3D GetPos() const { return {field_0x44, field_0x54, field_0x64}; }
};
static_assert(__builtin_offsetof(UnkActor_l51bb04, ai) == 0x240, "ai");

struct UnkPosSource_l51bb04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkHeading2D GetPos();
};

struct UnkSearcher_l51bb04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkHeading2D GetPos();
    CVector2D* pos;
    UnkPosSource_l51bb04* source;
};

struct UnkCandidates_l51bb04 {
    CVector2D** data;
    u32 count;
};

struct UnkAllocator_l51bb04 {
    void** vtable;
    void* Alloc(u64 size, u64 align, u32 tag) {
        return reinterpret_cast<void* (*)(UnkAllocator_l51bb04*, u64, u64, u32)>(vtable[8])(this, size, align, tag);
    }
};

struct UnkVisitedNode_l51bb04 {
    CVector2D* value;
    UnkVisitedNode_l51bb04* next;
};

struct UnkVisitedList_l51bb04 {
    u8 pad_0x0[8];
    u32 count;
    UnkVisitedNode_l51bb04* head;
    UnkVisitedNode_l51bb04* tail;
    UnkAllocator_l51bb04* allocator;
    u32 tag;

    void PushBack(CVector2D* value) {
        auto* node = static_cast<UnkVisitedNode_l51bb04*>(allocator->Alloc(sizeof(UnkVisitedNode_l51bb04), 8, tag));
        if (!node)
            return;
        node->value = value;
        node->next = nullptr;
        if (count == 0) {
            tail = node;
            head = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }

    s32 IndexOf(const CVector2D* value) const {
        u32 index = 0;
        for (UnkVisitedNode_l51bb04* node = head; node; node = node->next, ++index) {
            if (node->value == value)
                return static_cast<s32>(index);
        }
        return -1;
    }
};

struct UnkTargetNode_l51bb04 {
    void* vtable;
    CVector2D* target;
    UnkSearcher_l51bb04* searcher;
    f32 cost;      // 0x18
    f32 estimate;  // 0x1c
    UnkTargetNode_l51bb04* next;

    UnkTargetNode_l51bb04(CVector2D* target, UnkSearcher_l51bb04* searcher)
        : vtable(g_unk_7101a47fa8 + 2), target(target), searcher(searcher), cost(FLT_MAX), estimate(FLT_MAX),
          next(nullptr) {}
};

struct UnkTargetList_l51bb04 {
    u32 count;
    UnkTargetNode_l51bb04* head;
    UnkTargetNode_l51bb04* tail;
    UnkAllocator_l51bb04* allocator;
    u32 tag;

    void PushBack(CVector2D* target, UnkSearcher_l51bb04* searcher) {
        void* memory = allocator->Alloc(sizeof(UnkTargetNode_l51bb04), 8, tag);
        if (!memory)
            return;
        auto* node = new (memory) UnkTargetNode_l51bb04(target, searcher);
        if (count == 0) {
            tail = node;
            head = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
    }
};

struct UnkSearchingAction_l51bb04 {
    u8 pad_0x0[0x18];
    UnkActor_l51bb04* actor;
    u8 pad_0x20[0x12ae8];
    UnkTargetList_l51bb04 targets;
};
static_assert(__builtin_offsetof(UnkSearchingAction_l51bb04, targets) == 0x12b08, "targets");

bool fn_710051bb04(UnkSearchingAction_l51bb04* self, UnkSearcher_l51bb04* searcher,
                   UnkCandidates_l51bb04* candidates, UnkVisitedList_l51bb04* visited,
                   const CVector2D* wanted, bool ahead) {
    UnkEmmyAI_l51bb04* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        return false;

    CVector2D* origin = searcher->pos;
    UnkHeading2D from = searcher->source ? searcher->source->GetPos() : UnkHeading2D(self->actor->GetPos());
    UnkHeading2D facing = PathHeading(ai, from, searcher->pos, true);

    // The best on the wanted side of the path's heading, and the best of the rest until one is found there.
    f32 fallbackScore = -FLT_MAX;
    CVector2D* fallback = nullptr;
    f32 bestScore = -FLT_MAX;
    CVector2D* best = nullptr;
    for (u32 i = 0; i < candidates->count; ++i) {
        CVector2D* node = candidates->data[i];
        if (visited->IndexOf(node) >= 0)
            continue;

        UnkHeading2D toward = PathHeading(ai, searcher->GetPos(), node, false);
        UnkHeading2D direction(*node - *origin);
        base::math::Normalize(direction);
        f32 score = base::math::Dot(direction, *wanted);
        f32 side = base::math::Dot(facing, toward);
        if (ahead ? side <= 0.0f : side >= 0.0f) {
            if (score > bestScore) {
                bestScore = score;
                best = node;
            }
        } else if (!best) {
            if (score > fallbackScore) {
                fallbackScore = score;
                fallback = node;
            }
        }
    }

    if (!fallback && !best)
        return false;

    CVector2D* chosen = best ? best : fallback;
    visited->PushBack(chosen);
    self->targets.PushBack(chosen, searcher);
    return true;
}
