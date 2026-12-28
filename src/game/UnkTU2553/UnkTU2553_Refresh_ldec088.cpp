// UnkTU2553 (CGameManager area): runs fn_7100de9f78 on every entry of the owner's list, then empties
// that list and re-initialises the entries whose flag at +0x1b2 is clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkEntity_ldec088 {
    u8 pad_0x0[0x1b2];
    bool field_0x1b2;
};

// A singly linked list of entity pointers with its nodes from an allocator.
struct UnkEntityList_ldec088 {
    struct Node {
        UnkEntity_ldec088* value;
        Node* next;
    };

    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkEntityList_ldec088() : count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()), flags(0x13) {}
    ~UnkEntityList_ldec088() { Clear(); }

    void Clear() {
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    void PushBack(UnkEntity_ldec088* value) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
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
};

struct UnkOwner_ldec088 {
    u8 pad_0x0[0x2690];
    UnkEntityList_ldec088 entities;
};
static_assert(__builtin_offsetof(UnkOwner_ldec088, entities) == 0x2690, "UnkOwner_ldec088 layout");

void fn_7100de9f78(UnkGameManager* self, UnkEntity_ldec088* entity);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100dec088(UnkGameManager* manager) {
    // The manager as far as this function reads it.
    UnkOwner_ldec088* self = reinterpret_cast<UnkOwner_ldec088*>(manager);
    UnkEntityList_ldec088 pending;
    for (UnkEntityList_ldec088::Node* n = self->entities.head; n; n = n->next) {
        UnkEntity_ldec088* entity = n->value;
        fn_7100de9f78(manager, entity);
        if (!entity->field_0x1b2)
            pending.PushBack(entity);
    }
    self->entities.Clear();
    for (UnkEntityList_ldec088::Node* n = pending.head; n; n = n->next) {
        UnkTreeNode* node = reinterpret_cast<UnkTreeNode*>(n->value);
        fn_7100232938(node);
        fn_710023298c(node);
    }
}
