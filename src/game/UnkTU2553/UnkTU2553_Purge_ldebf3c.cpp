// Unit 2553 (CGameManager::CTunableGameManager): calls vf_0xe0 on every object of the list at +0x2690
// that is not named "MainCamera" and drops it from the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkGameManager;

namespace {

struct UnkNameInfo_ldebf3c {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
    u8 pad_0x38[0xc];
    s32 ref_count;  // 0x44
};

struct UnkListed_ldebf3c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();

    UnkNameInfo_ldebf3c* AcquireInfo() {
        info->ref_count++;
        return info;
    }

    u8 pad_0x8[0x28];
    UnkNameInfo_ldebf3c* info;  // 0x30
};

struct UnkNode_ldebf3c {
    UnkListed_ldebf3c* value;
    UnkNode_ldebf3c* next;
};

struct UnkManager_ldebf3c {
    u8 pad_0x0[0x2690];
    base::UnkLinkedList<UnkNode_ldebf3c> list;  // 0x2690
};

inline bool IsNamed_ldebf3c(UnkListed_ldebf3c* object, const char* text) {
    base::global::CRntString name(text);
    object->AcquireInfo();
    return object->AcquireInfo()->id == static_cast<u64>(name.key);
}

struct UnkListIterator_ldebf3c {
    UnkNode_ldebf3c* node;

    bool operator!=(const UnkListIterator_ldebf3c& other) const { return node != other.node; }
    UnkListIterator_ldebf3c& operator++() {
        node = node->next;
        return *this;
    }
    UnkListed_ldebf3c* operator*() const { return node->value; }
};

inline UnkListIterator_ldebf3c End_ldebf3c() { return UnkListIterator_ldebf3c{nullptr}; }

// Unlinks and frees the entry; returns the one after it, the end when it is not in the list.
inline UnkListIterator_ldebf3c Erase_ldebf3c(base::UnkLinkedList<UnkNode_ldebf3c>& list, UnkListIterator_ldebf3c entry) {
    UnkNode_ldebf3c* prev = nullptr;
    UnkNode_ldebf3c* cur = list.head;
    UnkNode_ldebf3c* next;
    UnkNode_ldebf3c* last = nullptr;
    for (;;) {
        if (!cur)
            return End_ldebf3c();
        prev = last;
        next = cur->next;
        if (cur == entry.node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (list.tail == entry.node)
            list.tail = prev;
    } else {
        list.head = next;
    }
    if (--list.count == 0) {
        list.head = nullptr;
        list.tail = nullptr;
    }
    list.allocator->Free(entry.node);
    return UnkListIterator_ldebf3c{next};
}

}  // namespace

void fn_7100debf3c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkManager_ldebf3c*>(manager);
    UnkListIterator_ldebf3c it = {self->list.head};
    while (it != End_ldebf3c()) {
        if (IsNamed_ldebf3c(*it, "MainCamera")) {
            ++it;
        } else {
            (*it)->vf_0xe0();
            it = Erase_ldebf3c(self->list, it);
        }
    }
}
