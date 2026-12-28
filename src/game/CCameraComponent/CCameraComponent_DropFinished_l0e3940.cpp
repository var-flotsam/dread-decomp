// CCameraComponent (unit 2691): drops the finished cameras at the front of the list at +0x58 (count, head,
// tail, allocator), stopping the first one, and starts the first unfinished one behind them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamListed_l0e3940 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();  // stops the camera
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual bool vf_0x60();  // whether it has finished
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
};

using CtrlList = base::LinkedList<CCameraCtrl*>;

static inline UnkCamListed_l0e3940* Listed(const CtrlList::Node* node) {
    return reinterpret_cast<UnkCamListed_l0e3940*>(node->value);
}

// Unlinks `node` and frees it; the node after it, or null when it is not in the list.
static inline CtrlList::Node* Erase(CtrlList* list, CtrlList::Node* node) {
    CtrlList::Node* prev = nullptr;
    CtrlList::Node* cur = list->first;
    CtrlList::Node* next;
    CtrlList::Node* last = nullptr;
    for (;;) {
        if (!cur)
            return nullptr;
        prev = last;
        next = cur->next;
        if (cur == node)
            break;
        last = cur;
        cur = next;
    }
    if (prev) {
        prev->next = next;
        if (list->last == node)
            list->last = prev;
    } else {
        list->first = next;
    }
    if (--list->count == 0) {
        list->first = nullptr;
        list->last = nullptr;
    }
    list->allocator->Free(node);
    return next;
}

void fn_71010e3940(CCameraComponent* self) {
    CtrlList& list = self->ctrls_by_priority;
    bool removed = false;
    CtrlList::Node* node = list.first;
    while (node) {
        UnkCamListed_l0e3940* camera = Listed(node);
        if (!camera) {
            node = Erase(&list, node);
            continue;
        }
        if (!camera->vf_0x60()) {
            if (removed)
                fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(camera), self->camera, true);
            return;
        }
        if (!removed)
            camera->vf_0x38();
        Listed(node)->vf_0x78();
        node = Erase(&list, node);
        removed = true;
    }
}
