// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): drops the search path's steps
// after a given one (or all of them on a restart) and picks as many new ones, never going back to the
// records the given step and its parent stand on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

extern char g_unk_7101a47fd0[];

struct UnkRecord_b257g;
struct UnkChild_b257g;
void CollectRecordChildrenAcceptedByFilter(void* self, bool a, u32 b, base::global::CRntVector<void*>* out);

// A 2D position returned through memory (it has a copy constructor of its own).
struct UnkPos2_l51ade4 : base::math::CVector2D {
    UnkPos2_l51ade4(const UnkPos2_l51ade4& other) : base::math::CVector2D(other) {}
    explicit UnkPos2_l51ade4(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkEmmyAI_l51ade4 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l51ade4*)>(vtable[0])(this);
    }
};

struct UnkEmmyActor_l51ade4 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0x54 - 0x48];
    f32 field_0x54;
    u8 pad_0x58[0x64 - 0x58];
    f32 field_0x64;
    u8 pad_0x68[0x240 - 0x68];
    UnkEmmyAI_l51ade4* ai;  // 0x240

    base::math::CVector3D GetPosition() const { return {field_0x44, field_0x54, field_0x64}; }
};
static_assert(__builtin_offsetof(UnkEmmyActor_l51ade4, ai) == 0x240, "layout");

// One step of the path: the record it stands on and the step it was reached from.
struct UnkPathStep_l51ade4 {
    void** vtable;
    UnkRecord_b257g* record;  // 0x8
    UnkPathStep_l51ade4* parent;  // 0x10
    u32 field_0x18;
    u32 field_0x1c;

    UnkPathStep_l51ade4(const UnkPathStep_l51ade4& other)
        : vtable(g_unk_7101a47fa8 + 2), record(other.record), parent(other.parent), field_0x18(other.field_0x18),
          field_0x1c(other.field_0x1c) {}
    UnkPathStep_l51ade4& operator=(const UnkPathStep_l51ade4& other) {
        record = other.record;
        parent = other.parent;
        field_0x18 = other.field_0x18;
        field_0x1c = other.field_0x1c;
        return *this;
    }

    UnkPos2_l51ade4 GetPosition() {
        return reinterpret_cast<UnkPos2_l51ade4 (*)(UnkPathStep_l51ade4*)>(vtable[2])(this);
    }
};

struct UnkPathNode_l51ade4 {
    UnkPathStep_l51ade4 step;
    UnkPathNode_l51ade4* next;  // 0x20
};

struct UnkPath_l51ade4 {
    void* vtable;
    u32 count;  // 0x8
    UnkPathNode_l51ade4* head;  // 0x10
    UnkPathNode_l51ade4* tail;  // 0x18
    base::IAllocator* allocator;  // 0x20

    // The step at `index`, or null.
    UnkPathStep_l51ade4* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkPathNode_l51ade4** link = &head;
        for (u32 i = 0; i < count; ++i) {
            UnkPathNode_l51ade4* node = *link;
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
        UnkPathNode_l51ade4* prev = nullptr;
        UnkPathNode_l51ade4* node = head;
        if (!node)
            return;
        UnkPathNode_l51ade4* next = node->next;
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

    // Frees every step.
    void Clear() {
        for (UnkPathNode_l51ade4* node = head; node;) {
            UnkPathNode_l51ade4* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkRecordListNode_l51ade4 {
    UnkRecord_b257g* value;
    UnkRecordListNode_l51ade4* next;  // 0x8
};

// The records a search must not pick again.
struct UnkRecordList_l51ade4 {
    void* vtable;
    u32 count;
    UnkRecordListNode_l51ade4* head;
    UnkRecordListNode_l51ade4* tail;
    base::IAllocator* allocator;
    u32 tag;

    UnkRecordList_l51ade4()
        : vtable(g_unk_7101a47fd0 + 0x10), count(0), head(nullptr), tail(nullptr),
          allocator(GetDefaultAllocator()), tag(0x13) {}
    ~UnkRecordList_l51ade4() {
        vtable = g_unk_7101a47fd0 + 0x10;
        if (UnkRecordListNode_l51ade4* node = head) {
            base::IAllocator* freer = allocator;
            do {
                UnkRecordListNode_l51ade4* next = node->next;
                freer->Free(node);
                node = next;
            } while (node);
        }
    }

    void PushBack(UnkRecord_b257g* value) {
        auto* node = static_cast<UnkRecordListNode_l51ade4*>(
            allocator->Allocate(sizeof(UnkRecordListNode_l51ade4), 8, tag));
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
};

// A list of the records that are set of the two given.
inline UnkRecordList_l51ade4 ListRecords(UnkRecord_b257g* first, UnkRecord_b257g* second) {
    UnkRecordList_l51ade4 records;
    if (first)
        records.PushBack(first);
    if (second)
        records.PushBack(second);
    return records;
}

struct UnkEmmySearchingAction_l51ade4 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51ade4* actor;  // 0x18
    u8 pad_0x20[0x12af0 - 0x20];
    bool field_0x12af0;
    u8 pad_0x12af1[0xf];
    UnkPath_l51ade4 path;  // 0x12b00
};
static_assert(__builtin_offsetof(UnkEmmySearchingAction_l51ade4, path.allocator) == 0x12b20, "layout");

struct UnkEmmyAI_b0068;
struct UnkSearchingAction_l51bb04;
struct UnkSearcher_l51bb04;
struct UnkCandidates_l51bb04;
struct UnkVisitedList_l51bb04;
bool fn_710051bb04(UnkSearchingAction_l51bb04* self, UnkSearcher_l51bb04* searcher,
                   UnkCandidates_l51bb04* candidates, UnkVisitedList_l51bb04* visited,
                   const base::math::CVector2D* wanted, bool ahead);

void fn_710051ade4(UnkEmmySearchingAction_l51ade4* self, u32 index,
                   const base::global::CRntVector<UnkChild_b257g*>& children, void* target, bool restart) {
    UnkEmmyAI_l51ade4* ai = self->actor->ai;
    if (!ai || !fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return;

    self->field_0x12af0 = false;
    UnkPathStep_l51ade4 step = *self->path.At(index);
    UnkRecordList_l51ade4 visited = ListRecords(step.parent ? step.parent->record : nullptr, step.record);

    u32 picks = self->path.count;
    if (restart) {
        self->path.Clear();
    } else {
        picks = picks - index - 1;
        for (u32 i = 0; i < picks; ++i)
            self->path.RemoveAt(self->path.count - 1);
    }

    base::global::CRntVector<UnkChild_b257g*> found(children);
    for (u32 i = 0; i < picks; ++i) {
        if (!fn_710051bb04(reinterpret_cast<UnkSearchingAction_l51bb04*>(self),
                           reinterpret_cast<UnkSearcher_l51bb04*>(&step),
                           reinterpret_cast<UnkCandidates_l51bb04*>(&found),
                           reinterpret_cast<UnkVisitedList_l51bb04*>(&visited),
                           static_cast<const base::math::CVector2D*>(target), restart))
            break;
        step = *self->path.At(self->path.count - 1);
        if (picks == 1) {
            // A single step that ends close to the actor is followed by one more.
            UnkPos2_l51ade4 actorPos(self->actor->GetPosition());
            picks = base::math::Length(step.GetPosition() - actorPos) < 300.0f ? 2 : 1;
        }
        found.Clear();
        CollectRecordChildrenAcceptedByFilter(step.record, fn_71005472bc(reinterpret_cast<UnkEmmyAI_b0068*>(ai)), 0,
                                              reinterpret_cast<base::global::CRntVector<void*>*>(&found));
    }
    found.Free();
}
