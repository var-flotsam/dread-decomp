// CCameraComponent (tools/tu_map.py unit 2691): walks the component's object list, calling each object's virtual
// 0x48 and moving on while virtual 0x60 is true, then flags the one it settles on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamObject_l0e46cc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(f32 value, bool flag);
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual bool vf_0x60();
    u8 pad_0x8[0x90];
    bool field_0x98;
};

static inline UnkCamObject_l0e46cc* Object(const base::LinkedList<CCameraCtrl*>::Node* node) {
    return reinterpret_cast<UnkCamObject_l0e46cc*>(node->value);
}

// The first object after the head of the list for which vf_0x60 is false, if any.
static inline UnkCamObject_l0e46cc* Next(const base::LinkedList<CCameraCtrl*>& list) {
    if (list.count < 2)
        return nullptr;
    auto* node = list.first->next;
    if (!node)
        return nullptr;
    do {
        if (!Object(node)->vf_0x60())
            return Object(node);
        node = node->next;
    } while (node);
    return nullptr;
}

void fn_71010e46cc(CCameraComponent* self, bool flag) {
    auto* first = self->ctrls_by_priority.first;
    if (!first)
        return;
    UnkCamObject_l0e46cc* object = Object(first);
    if (!object)
        return;
    UnkCamObject_l0e46cc* previous = nullptr;
    for (;;) {
        if (previous == object) {
            previous->field_0x98 = !flag;
            return;
        }
        previous = object;
        object->vf_0x48(0.0f, flag);
        if (object->vf_0x60()) {
            object = Next(self->ctrls_by_priority);
            if (!object)
                return;
        }
    }
}
