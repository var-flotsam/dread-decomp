// UnkTU1325: resets (or adds) the timed entry of a key, starts its timer, copies a list of values into
// it and sets its two flags. Names and layouts are placeholders.
#include "types.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTU1325.h"

using base::global::CStrId;

// A singly linked list of u32 values whose nodes come from an allocator.
struct UnkInputValueList_l872690 {
    struct Node {
        u32 value;
        Node* next;
    };
    void* vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkInputValueList_l872690(const UnkInputValueList_l872690& other)
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(other.allocator),
          flags(other.flags) {
        for (Node* it = other.head; it; it = it->next)
            PushBack(it->value);
    }

    ~UnkInputValueList_l872690() {
        vtable = g_unk_7101a46040 + 2;
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushBack(const u32& v) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        n->value = v;
        n->next = nullptr;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }
};

struct UnkValueNode_l86fef0 {
    u32 value;                    // 0x0
    UnkValueNode_l86fef0* next;  // 0x8
};

// The list of values of a timed entry (its vtable is g_unk_7101a46040 + 2).
struct UnkValues_l86fef0 {
    void** field_0x0;             // 0x0
    u32 count;                    // 0x8
    UnkValueNode_l86fef0* head;  // 0x10
    UnkValueNode_l86fef0* tail;  // 0x18
    base::IAllocator* allocator;  // 0x20
    u32 flags;                    // 0x28

    UnkValues_l86fef0()
        : field_0x0(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr),
          allocator(GetDefaultAllocator()), flags(0x13) {}
    ~UnkValues_l86fef0() {
        field_0x0 = g_unk_7101a46040 + 2;
        Clear();
    }

    // Frees the nodes and leaves the list empty.
    void Clear() {
        for (UnkValueNode_l86fef0* n = head; n;) {
            UnkValueNode_l86fef0* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushBack(const u32& value) {
        UnkValueNode_l86fef0* n =
            static_cast<UnkValueNode_l86fef0*>(allocator->Allocate(sizeof(UnkValueNode_l86fef0), 8, flags));
        if (!n)
            return;
        n->value = value;
        n->next = nullptr;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }

    // Replaces the values with a copy of `other`'s.
    void Assign(const UnkInputValueList_l872690& other) {
        if (static_cast<const void*>(this) == &other)
            return;
        Clear();
        for (UnkInputValueList_l872690::Node* n = other.head; n; n = n->next)
            PushBack(n->value);
    }
};

struct UnkEntry_l86fef0 {
    CStrId key;                // 0x0
    f32 timer;                 // 0x8
    UnkValues_l86fef0 values;  // 0x10
    bool field_0x40;           // 0x40
    bool field_0x41;           // 0x41

    explicit UnkEntry_l86fef0(const CStrId& k) : key(k), field_0x40(false), field_0x41(false) {}

    // Back to an entry with no timer, no values and no flags.
    void Reset() {
        timer = -1.0f;
        values.Clear();
        field_0x40 = false;
        field_0x41 = false;
    }
};

struct UnkEntryNode_l86fef0 : UnkEntry_l86fef0 {
    UnkEntryNode_l86fef0* next;  // 0x48
};

struct UnkEntryList_l86fef0 {
    u8 pad_0x0[0x10];
    UnkEntryNode_l86fef0* head;  // 0x10
    UnkEntryNode_l86fef0* tail;  // 0x18
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710086fef0(void* block, void* arg, UnkInputValueList_l872690 values, bool b, bool a, f32 dt) {
    UnkEntryList_l86fef0* self = static_cast<UnkEntryList_l86fef0*>(block);
    const CStrId& id = *static_cast<const CStrId*>(arg);
    UnkEntryNode_l86fef0* node = self->head;
    for (; node; node = node->next) {
        if (node->key == id)
            break;
    }
    if (node) {
        node->Reset();
    } else {
        {
            UnkEntry_l86fef0 entry(id);
            entry.timer = -1.0f;
            fn_710086f9e0(reinterpret_cast<UnkTimedList_b0169*>(self), reinterpret_cast<UnkTimedEntry_b0169*>(&entry));
        }
        node = self->tail;
        if (!node)
            return;
    }
    node->timer = dt;
    node->values.Assign(values);
    node->field_0x40 = a;
    node->field_0x41 = b;
}
