// Unit 2553 (CGameManager::CTunableGameManager): calls vf_0xe0 on every object of the list at +0x2690
// that is not named "MainCamera" and drops it from the list. Names and layouts are placeholders.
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

}  // namespace

void fn_7100debf3c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkManager_ldebf3c*>(manager);
    UnkNode_ldebf3c* node = self->list.head;
    while (node) {
        if (IsNamed_ldebf3c(node->value, "MainCamera")) {
            node = node->next;
            continue;
        }
        node->value->vf_0xe0();
        // Unlink the node, found again from the head.
        UnkNode_ldebf3c* prev = nullptr;
        UnkNode_ldebf3c* cur = self->list.head;
        UnkNode_ldebf3c* next;
        UnkNode_ldebf3c* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
        if (prev) {
            prev->next = next;
            if (self->list.tail == node)
                self->list.tail = prev;
        } else {
            self->list.head = next;
        }
        if (--self->list.count == 0) {
            self->list.head = nullptr;
            self->list.tail = nullptr;
        }
        self->list.allocator->Free(node);
        node = next;
    }
}
