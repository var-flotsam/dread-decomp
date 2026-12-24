// CCameraComponent (tools/tu_map.py unit 2691): walks the component's object list, calling each object's virtual
// 0x48 and moving on while virtual 0x60 is true, then flags the one it settles on.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CCameraComponent.h"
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

struct UnkCamNode_l0e46cc {
    UnkCamObject_l0e46cc* value;
    UnkCamNode_l0e46cc* next;
};

struct UnkCamComponent_l0e46cc {
    u8 pad_0x0[0x58];
    u32 count;
    UnkCamNode_l0e46cc* nodes;

    // The first object after the head of the list for which vf_0x60 is false, if any.
    UnkCamObject_l0e46cc* Next() {
        if (count < 2)
            return nullptr;
        UnkCamNode_l0e46cc* node = nodes->next;
        if (!node)
            return nullptr;
        do {
            if (!node->value->vf_0x60())
                return node->value;
            node = node->next;
        } while (node);
        return nullptr;
    }
};

void fn_71010e46cc(void* component, bool flag) {
    auto* self = static_cast<UnkCamComponent_l0e46cc*>(component);
    UnkCamNode_l0e46cc* first = self->nodes;
    if (!first)
        return;
    UnkCamObject_l0e46cc* object = first->value;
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
            object = self->Next();
            if (!object)
                return;
        }
    }
}
