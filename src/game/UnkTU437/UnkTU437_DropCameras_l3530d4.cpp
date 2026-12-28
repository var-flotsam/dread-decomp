// In unit 437 (CAimComponent's neighbourhood): takes every CMeleeCameraCtrl out of the camera list at
// +0x58 (count, head, tail, allocator), stopping the front one and starting the next as the other camera
// owners do.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCameraCtrl.h"
#include "game/UnkGameManagerIdTable.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkCam_l3530d4 {
    virtual const base::reflection::CClass* vf_0x0();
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

    u8 pad_0x8[0x10];
    void* field_0x18;
    CStrId id;  // 0x20
};

// The id table's slot at +0x1d30 (UnkGameManagerIdTable does not name it yet).
struct UnkIdTableSlot1d30_l3530d4 {
    u8 pad_0x0[0x1d30];
    CStrId field_0x1d30;
};

// Declared with this type in game/CCameraCtrl.h.
struct UnkCam_l450950;

// Whether the camera is a CMeleeCameraCtrl.
static inline bool IsMeleeCamera(UnkCam_l3530d4* camera) {
    return camera->vf_0x0() == fn_7100927674();
}

using CtrlList = base::LinkedList<CCameraCtrl*>;

static inline UnkCam_l3530d4* Camera(const CtrlList::Node* node) {
    return reinterpret_cast<UnkCam_l3530d4*>(node->value);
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

void fn_71003530d4(CCameraComponent* self) {
    CtrlList& list = self->ctrls_by_priority;
    CtrlList::Node* node = list.first;
    while (node) {
        UnkCam_l3530d4* camera = Camera(node);
        if (!camera || !IsMeleeCamera(camera)) {
            node = node->next;
            continue;
        }
        if (list.first != node) {
            node = Erase(&list, node);
            continue;
        }
        Camera(node)->vf_0x38();
        UnkCam_l3530d4* stopped = Camera(node);
        const UnkIdTableSlot1d30_l3530d4& table =
            reinterpret_cast<const UnkIdTableSlot1d30_l3530d4&>(GameManagerIdTable());
        bool was_default = stopped->id.data == table.field_0x1d30.data;
        node = Erase(&list, node);
        while (node && Camera(node)->vf_0x60())
            node = Erase(&list, node);
        if (node && !Camera(node)->vf_0x60()) {
            UnkCam_l3530d4* next = Camera(node);
            if (!was_default || !next->field_0x18)
                fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(next), self->camera, true);
        }
    }
}
