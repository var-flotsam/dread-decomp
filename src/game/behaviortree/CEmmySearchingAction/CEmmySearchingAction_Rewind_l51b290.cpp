// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): drops the search path's steps
// after a given one and walks forward again from it, collecting each step's children for the next.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

extern char g_unk_7101a47fd0[];

struct UnkRecord_b257g;
struct UnkChild_b257g;
void CollectRecordChildrenAcceptedByFilter(void* self, bool a, u32 b, base::global::CRntVector<void*>* out);

struct UnkEmmyAI_l51b290 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l51b290*)>(vtable[0])(this);
    }
};

struct UnkEmmyActor_l51b290 {
    u8 pad_0x0[0x240];
    UnkEmmyAI_l51b290* ai;  // 0x240
};

// One step of the path: the record it stands on and where.
struct UnkPathStep_l51b290 {
    void* vtable;
    UnkRecord_b257g* record;  // 0x8
    u64 field_0x10;
    u32 field_0x18;
    u32 field_0x1c;

    UnkPathStep_l51b290(const UnkPathStep_l51b290& other)
        : vtable(g_unk_7101a47fa8 + 2), record(other.record), field_0x10(other.field_0x10),
          field_0x18(other.field_0x18), field_0x1c(other.field_0x1c) {}
    UnkPathStep_l51b290& operator=(const UnkPathStep_l51b290& other) {
        record = other.record;
        field_0x10 = other.field_0x10;
        field_0x18 = other.field_0x18;
        field_0x1c = other.field_0x1c;
        return *this;
    }
};

struct UnkPathNode_l51b290 {
    UnkPathStep_l51b290 step;
    UnkPathNode_l51b290* next;  // 0x20
};

struct UnkPath_l51b290 {
    void* vtable;
    u32 count;  // 0x8
    UnkPathNode_l51b290* head;  // 0x10
    UnkPathNode_l51b290* tail;  // 0x18
    base::IAllocator* allocator;  // 0x20

    // The step at `index`, or null.
    UnkPathStep_l51b290* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkPathNode_l51b290** link = &head;
        for (u32 i = 0; i < count; ++i) {
            UnkPathNode_l51b290* node = *link;
            if (i == index)
                return &node->step;
            link = &node->next;
        }
        return nullptr;
    }

    // Unlinks the step at `index` and frees it.
    void RemoveAt(u32 index) {
        if (index >= count)
            return;
        UnkPathNode_l51b290* prev = nullptr;
        UnkPathNode_l51b290* node = head;
        if (!node)
            return;
        UnkPathNode_l51b290* next = node->next;
        for (u32 i = 0; i < index; ++i) {
            if (!next)
                return;
            prev = node;
            node = next;
            next = node->next;
        }
        if (prev) {
            prev->next = next;
            if (node == tail)
                tail = prev;
        } else {
            head = next;
        }
        if (--count == 0) {
            head = nullptr;
            tail = nullptr;
        }
        allocator->Free(node);
    }
};

struct UnkTempListNode_l51b290 {
    void* value;
    UnkTempListNode_l51b290* next;  // 0x8
};

struct UnkTempList_l51b290 {
    void* vtable;
    u32 count;
    UnkTempListNode_l51b290* head;
    UnkTempListNode_l51b290* tail;
    base::IAllocator* allocator;
    u32 tag;

    UnkTempList_l51b290()
        : vtable(g_unk_7101a47fd0 + 0x10), count(0), head(nullptr), tail(nullptr),
          allocator(GetDefaultAllocator()), tag(0x13) {}
    ~UnkTempList_l51b290() {
        vtable = g_unk_7101a47fd0 + 0x10;
        if (UnkTempListNode_l51b290* node = head) {
            base::IAllocator* freer = allocator;
            do {
                UnkTempListNode_l51b290* next = node->next;
                freer->Free(node);
                node = next;
            } while (node);
        }
    }
};

struct UnkEmmySearchingAction_l51b290 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51b290* actor;  // 0x18
    u8 pad_0x20[0x12af0 - 0x20];
    bool field_0x12af0;
    u8 pad_0x12af1[0xf];
    UnkPath_l51b290 path;  // 0x12b00
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l51b290, path.allocator) == 0x12b20, "layout");

struct UnkEmmyAI_b0068;
struct UnkSearchingAction_l51bb04;
struct UnkSearcher_l51bb04;
struct UnkCandidates_l51bb04;
struct UnkVisitedList_l51bb04;
bool fn_710051bb04(UnkSearchingAction_l51bb04* self, UnkSearcher_l51bb04* searcher,
                   UnkCandidates_l51bb04* candidates, UnkVisitedList_l51bb04* visited,
                   const base::math::CVector2D* wanted, bool ahead);

void fn_710051b290(UnkEmmySearchingAction_l51b290* self, u32 index,
                   const base::global::CRntVector<UnkChild_b257g*>& children, void* target) {
    UnkEmmyAI_l51b290* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return;

    self->field_0x12af0 = false;
    UnkPathStep_l51b290 step = *self->path.At(index);
    UnkTempList_l51b290 list;
    u32 dropped = self->path.count - index - 1;
    for (u32 i = 0; i < dropped; ++i)
        self->path.RemoveAt(self->path.count - 1);

    base::global::CRntVector<UnkChild_b257g*> found(children);
    for (u32 i = 0; i < dropped; ++i) {
        if (!fn_710051bb04(reinterpret_cast<UnkSearchingAction_l51bb04*>(self),
                           reinterpret_cast<UnkSearcher_l51bb04*>(&step),
                           reinterpret_cast<UnkCandidates_l51bb04*>(&found),
                           reinterpret_cast<UnkVisitedList_l51bb04*>(&list),
                           static_cast<const base::math::CVector2D*>(target), false))
            break;
        step = *self->path.At(self->path.count - 1);
        found.Clear();
        CollectRecordChildrenAcceptedByFilter(step.record, fn_71005472bc(reinterpret_cast<UnkEmmyAI_b0068*>(ai)), 0,
                                              reinterpret_cast<base::global::CRntVector<void*>*>(&found));
    }
    found.Free();
}
