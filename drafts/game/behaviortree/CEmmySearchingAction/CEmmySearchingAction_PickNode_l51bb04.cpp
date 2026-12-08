// behaviortree::CEmmySearchingAction: among the candidate nodes not yet visited, picks the one whose
// direction from the searcher best lines up with a wanted direction, records it as visited and queues
// a search target for it. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

extern "C" float sqrtf(float);

// A 2D vector returned through memory (it has a copy constructor of its own).
struct UnkVec2_l51bb04 : base::math::CVector2D {
    UnkVec2_l51bb04() {}
    UnkVec2_l51bb04(const UnkVec2_l51bb04& other) {
        x = other.x;
        y = other.y;
    }
    explicit UnkVec2_l51bb04(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkEmmyAI_l51bb04 {
    virtual const base::reflection::CType* refl_GetDynamicClass();
};

UnkVec2_l51bb04 fn_710055657c(UnkEmmyAI_l51bb04* ai, const UnkVec2_l51bb04* from,
                              const base::math::CVector2D* to, bool first);

struct UnkActor_l51bb04 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x1d8];
    UnkEmmyAI_l51bb04* ai;

    base::math::CVector3D GetPos() const { return {field_0x44, field_0x54, field_0x64}; }
};
static_assert(__builtin_offsetof(UnkActor_l51bb04, ai) == 0x240, "ai");

struct UnkPosSource_l51bb04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkVec2_l51bb04 GetPos();
};

struct UnkSearcher_l51bb04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkVec2_l51bb04 GetPos();
    base::math::CVector2D* pos;
    UnkPosSource_l51bb04* source;
};

struct UnkCandidates_l51bb04 {
    base::math::CVector2D** data;
    u32 count;
};

struct UnkAllocator_l51bb04 {
    void** vtable;
    void* Alloc(u64 size, u64 align, u32 tag) {
        return reinterpret_cast<void* (*)(UnkAllocator_l51bb04*, u64, u64, u32)>(vtable[8])(this, size, align, tag);
    }
};

struct UnkVisitedNode_l51bb04 {
    base::math::CVector2D* value;
    UnkVisitedNode_l51bb04* next;
};

struct UnkVisitedList_l51bb04 {
    u8 pad_0x0[8];
    u32 count;
    UnkVisitedNode_l51bb04* head;
    UnkVisitedNode_l51bb04* tail;
    UnkAllocator_l51bb04* allocator;
    u32 tag;

    s32 IndexOf(const base::math::CVector2D* value) const {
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
    base::math::CVector2D* target;
    UnkSearcher_l51bb04* searcher;
    f32 field_0x18;
    f32 field_0x1c;
    UnkTargetNode_l51bb04* next;
};

struct UnkTargetList_l51bb04 {
    u32 count;
    UnkTargetNode_l51bb04* head;
    UnkTargetNode_l51bb04* tail;
    UnkAllocator_l51bb04* allocator;
    u32 tag;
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
                   const base::math::CVector2D* wanted, bool ahead) {
    UnkEmmyAI_l51bb04* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        return false;

    base::math::CVector2D* origin = searcher->pos;
    UnkVec2_l51bb04 from = searcher->source ? searcher->source->GetPos() : UnkVec2_l51bb04(self->actor->GetPos());
    UnkVec2_l51bb04 facing = fn_710055657c(ai, &from, searcher->pos, true);

    f32 fallbackScore = -3.4028235e+38f;
    f32 bestScore = -3.4028235e+38f;
    base::math::CVector2D* best = nullptr;
    base::math::CVector2D* fallback = nullptr;
    for (u64 i = 0; i < candidates->count; ++i) {
        base::math::CVector2D* node = candidates->data[i];
        if (visited->IndexOf(node) >= 0)
            continue;

        UnkVec2_l51bb04 here = searcher->GetPos();
        UnkVec2_l51bb04 toward = fn_710055657c(ai, &here, node, false);

        f32 dx = node->x - origin->x;
        f32 dy = node->y - origin->y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            dx /= length;
            dy /= length;
        }
        f32 score = dx * wanted->x + dy * wanted->y;
        f32 side = facing.x * toward.x + facing.y * toward.y;
        if (ahead ? side > 0.0f : side < 0.0f) {
            if (!best && score > fallbackScore) {
                fallbackScore = score;
                fallback = node;
            }
        } else if (score > bestScore) {
            bestScore = score;
            best = node;
        }
    }

    if (!best && !fallback)
        return false;

    UnkTargetList_l51bb04* targets = &self->targets;
    base::math::CVector2D* chosen = best ? best : fallback;

    UnkVisitedNode_l51bb04* entry =
        static_cast<UnkVisitedNode_l51bb04*>(visited->allocator->Alloc(0x10, 8, visited->tag));
    if (entry) {
        entry->value = chosen;
        entry->next = nullptr;
        if (visited->count == 0) {
            visited->head = entry;
            visited->tail = entry;
            visited->count = 1;
        } else {
            visited->tail->next = entry;
            entry->next = nullptr;
            visited->tail = entry;
            visited->count = visited->count + 1;
        }
    }

    UnkTargetNode_l51bb04* target =
        static_cast<UnkTargetNode_l51bb04*>(targets->allocator->Alloc(0x28, 8, targets->tag));
    if (target) {
        target->vtable = reinterpret_cast<char*>(g_unk_7101a47fa8) + 0x10;
        target->target = chosen;
        target->searcher = searcher;
        target->field_0x18 = 3.4028235e+38f;
        target->field_0x1c = 3.4028235e+38f;
        target->next = nullptr;
        if (targets->count == 0) {
            targets->head = target;
            targets->tail = target;
            targets->count = 1;
        } else {
            targets->tail->next = target;
            target->next = nullptr;
            targets->tail = target;
            targets->count = targets->count + 1;
        }
    }
    return true;
}
