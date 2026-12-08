// behaviortree::CEmmySearchingAction: drops the queued search targets after the given one (or all of
// them on a restart) and picks as many new ones again, starting from the given target and skipping
// the nodes it and its parent stand on. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

extern "C" float sqrtf(float);
extern void* g_unk_7101a47fd0[];

struct UnkEmmyAI_b0068;
bool fn_71005472bc(UnkEmmyAI_b0068* ai);
void CollectRecordChildrenAcceptedByFilter(void* source, bool flag, u32 mode, base::global::CRntVector<void*>* out);

struct UnkSearchingAction_l51bb04;
struct UnkSearcher_l51bb04;
struct UnkCandidates_l51bb04;
struct UnkVisitedList_l51bb04;
bool fn_710051bb04(UnkSearchingAction_l51bb04* self, UnkSearcher_l51bb04* searcher,
                   UnkCandidates_l51bb04* candidates, UnkVisitedList_l51bb04* visited,
                   const base::math::CVector2D* wanted, bool ahead);

// A 2D vector returned through memory (it has a copy constructor of its own).
struct UnkVec2_l51ade4 : base::math::CVector2D {
    UnkVec2_l51ade4() {}
    UnkVec2_l51ade4(const UnkVec2_l51ade4& other) {
        x = other.x;
        y = other.y;
    }
    explicit UnkVec2_l51ade4(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkEmmyAI_l51ade4 {
    virtual const base::reflection::CType* refl_GetDynamicClass();
};

struct UnkActor_l51ade4 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x1d8];
    UnkEmmyAI_l51ade4* ai;

    base::math::CVector3D GetPos() const { return {field_0x44, field_0x54, field_0x64}; }
};
static_assert(__builtin_offsetof(UnkActor_l51ade4, ai) == 0x240, "ai");

// A queued search target: the node to go to and the target it was picked from.
struct UnkTarget_l51ade4 {
    void* vtable;
    base::math::CVector2D* node;
    UnkTarget_l51ade4* parent;
    f32 field_0x18;
    f32 field_0x1c;

    UnkTarget_l51ade4(const UnkTarget_l51ade4& other)
        : vtable(reinterpret_cast<char*>(g_unk_7101a47fa8) + 0x10), node(other.node), parent(other.parent),
          field_0x18(other.field_0x18), field_0x1c(other.field_0x1c) {}

    void Assign(const UnkTarget_l51ade4& other) {
        node = other.node;
        parent = other.parent;
        field_0x18 = other.field_0x18;
        field_0x1c = other.field_0x1c;
    }

    UnkVec2_l51ade4 GetPos() {
        return reinterpret_cast<UnkVec2_l51ade4 (*)(UnkTarget_l51ade4*)>(static_cast<void**>(vtable)[2])(this);
    }
};

struct UnkTargetNode_l51ade4 {
    UnkTarget_l51ade4 value;
    UnkTargetNode_l51ade4* next;
};

struct UnkTargetList_l51ade4 {
    u32 count;
    UnkTargetNode_l51ade4* head;
    UnkTargetNode_l51ade4* tail;
    base::IAllocator* allocator;
    u32 tag;

    UnkTargetNode_l51ade4* At(u32 index) {
        if (index < count) {
            UnkTargetNode_l51ade4* target = head;
            for (u32 left = count; left != 0; --left, --index) {
                if (index == 0)
                    return target;
                target = target->next;
            }
        }
        return nullptr;
    }

    void RemoveAt(u32 index) {
        if (count == 0)
            return;
        UnkTargetNode_l51ade4* target = head;
        if (!target)
            return;
        if (index == 0) {
            head = target->next;
        } else {
            UnkTargetNode_l51ade4* prev;
            do {
                prev = target;
                target = target->next;
                if (!target)
                    return;
            } while (--index != 0);
            prev->next = target->next;
            if (target == tail)
                tail = prev;
        }
        if (--count == 0) {
            head = nullptr;
            tail = nullptr;
        }
        allocator->Free(target);
    }

    void Clear() {
        for (UnkTargetNode_l51ade4* target = head; target;) {
            UnkTargetNode_l51ade4* next = target->next;
            allocator->Free(target);
            target = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// The nodes a search must not pick again.
struct UnkVisitedList_l51ade4 {
    struct Entry {
        base::math::CVector2D* node;
        Entry* next;
    };

    void* vtable;
    u32 count;
    Entry* head;
    Entry* tail;
    base::IAllocator* allocator;
    u32 tag;

    // Starts the list with the nodes that are set of the two given.
    UnkVisitedList_l51ade4(base::math::CVector2D* first, base::math::CVector2D* second)
        : vtable(reinterpret_cast<char*>(g_unk_7101a47fd0) + 0x10), count(0), head(nullptr), tail(nullptr) {
        base::IAllocator* a = GetDefaultAllocator();
        allocator = a;
        tag = 0x13;
        if (first)
            PushBack(a, first);
        if (second)
            PushBack(a, second);
    }
    ~UnkVisitedList_l51ade4() {
        vtable = reinterpret_cast<char*>(g_unk_7101a47fd0) + 0x10;
        base::IAllocator* a = allocator;
        for (Entry* entry = head; entry;) {
            Entry* next = entry->next;
            a->Free(entry);
            entry = next;
        }
    }

    void PushBack(base::IAllocator* a, base::math::CVector2D* node) {
        Entry* entry = static_cast<Entry*>(a->Allocate(sizeof(Entry), 8, 0x13));
        if (!entry)
            return;
        entry->node = node;
        entry->next = nullptr;
        if (count == 0) {
            head = entry;
            tail = entry;
            count = 1;
        } else {
            tail->next = entry;
            entry->next = nullptr;
            tail = entry;
            ++count;
        }
    }
};

struct UnkSearchingAction_l51ade4 {
    u8 pad_0x0[0x18];
    UnkActor_l51ade4* actor;
    u8 pad_0x20[0x12ad0];
    bool field_0x12af0;
    u8 pad_0x12af1[0x17];
    UnkTargetList_l51ade4 targets;
};
static_assert(__builtin_offsetof(UnkSearchingAction_l51ade4, targets) == 0x12b08, "targets");

void fn_710051ade4(UnkSearchingAction_l51ade4* self, u32 index, base::global::CRntVector<void*>* nodes,
                   const base::math::CVector2D* wanted, bool restart) {
    UnkEmmyAI_l51ade4* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()))
        return;

    self->field_0x12af0 = false;
    UnkTarget_l51ade4 from(self->targets.At(index)->value);

    base::math::CVector2D* parentNode = from.parent ? from.parent->node : nullptr;
    UnkVisitedList_l51ade4 visited(parentNode, from.node);

    u32 picks = self->targets.count;
    if (restart) {
        self->targets.Clear();
    } else {
        picks = picks - index - 1;
        for (u32 i = 0; i != picks; ++i)
            self->targets.RemoveAt(self->targets.count - 1);
    }

    base::global::CRntVector<void*> candidates(*nodes);
    for (u32 i = 0; i < picks; ++i) {
        if (!fn_710051bb04(reinterpret_cast<UnkSearchingAction_l51bb04*>(self),
                           reinterpret_cast<UnkSearcher_l51bb04*>(&from),
                           reinterpret_cast<UnkCandidates_l51bb04*>(&candidates),
                           reinterpret_cast<UnkVisitedList_l51bb04*>(&visited), wanted, restart))
            break;
        from.Assign(self->targets.At(self->targets.count - 1)->value);
        if (picks == 1) {
            UnkVec2_l51ade4 actorPos(self->actor->GetPos());
            UnkVec2_l51ade4 pos = from.GetPos();
            f32 dx = pos.x - actorPos.x;
            f32 dy = pos.y - actorPos.y;
            picks = sqrtf(dx * dx + dy * dy) < 300.0f ? 2 : 1;
        }
        candidates.Clear();
        CollectRecordChildrenAcceptedByFilter(from.node, fn_71005472bc(reinterpret_cast<UnkEmmyAI_b0068*>(ai)), 0,
                                              &candidates);
    }
    candidates.Free();
}
