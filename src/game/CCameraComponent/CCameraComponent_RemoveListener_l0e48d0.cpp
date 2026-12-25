// CCameraComponent (unit 2691): removes an object from the component's list at +0xb0 and then calls
// the object's virtual function 0x48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamListed_l0e48d0 {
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
};

void fn_71010e48d0(CCameraComponent* self, UnkCamListed_l0e48d0* object) {
    using List = base::LinkedList<CCameraFX*>;
    if (!object)
        return;
    List& list = self->effects;
    List::Node* node = list.first;
    for (; node; node = node->next) {
        if (reinterpret_cast<UnkCamListed_l0e48d0*>(node->value) == object)
            break;
    }
    if (node) {
        List::Node* prev = nullptr;
        List::Node* cur = list.first;
        List::Node* next;
        List::Node* last = nullptr;
        for (;;) {
            if (!cur)
                goto done;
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
    }
done:
    object->vf_0x48();
}
