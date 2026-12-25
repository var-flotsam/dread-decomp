// CCameraComponent (unit 2691): shuts down and removes every object of the component's list at
// +0x58 (count, head, tail, allocator), freeing each node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamListed_l0e3704 {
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
};

using CtrlList = base::LinkedList<CCameraCtrl*>;

static inline UnkCamListed_l0e3704* Listed(const CtrlList::Node* node) {
    return reinterpret_cast<UnkCamListed_l0e3704*>(node->value);
}

void CCameraComponent_RemoveAllQueuedCameras(CCameraComponent* self) {
    CtrlList& list = self->ctrls_by_priority;
    CtrlList::Node* node = list.first;
    while (node) {
        if (node->value)
            Listed(node)->vf_0x38();
        if (node->value)
            Listed(node)->vf_0x78();
        CtrlList::Node* prev = nullptr;
        CtrlList::Node* cur = list.first;
        CtrlList::Node* next;
        CtrlList::Node* last = nullptr;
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
            if (list.last == node)
                list.last = prev;
        } else {
            list.first = next;
        }
        if (--list.count == 0) {
            list.first = nullptr;
            list.last = nullptr;
        }
        list.allocator->Free(node);
        node = next;
    }
}
