// Unit 32 (tools/tu_map.py): refreshes a transform-hierarchy node and then its children. A node with
// a parent updates through fn_7100025bd0 (stopping when that fails); a root with negative-slot
// children asks its listener for its transform and resets its scale.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU32.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTransformNode;

struct UnkTransformListener;

struct UnkTransformListenerVtbl {
    u8 pad_0x0[0x10];
    void (*vf_0x10)(UnkTransformListener* self, Transform* xform);
    void (*vf_0x18)(UnkTransformListener* self, Transform* xform, s32 slot);
    u8 pad_0x20[0x10];
    bool (*vf_0x30)(UnkTransformListener* self);
};

struct UnkTransformListener {
    UnkTransformListenerVtbl* vtbl;
};

struct UnkTransformNode {
    UnkTransformNode* parent;      // +0x0
    UnkTransformNode* first;       // +0x8
    UnkTransformNode* prev;        // +0x10
    UnkTransformNode* next;        // +0x18
    UnkTransformListener* listener;  // +0x20
    Transform xform;               // +0x28
    u32 local[16];                 // +0x84
    s32 slot;                      // +0xc4
    s32 count;                     // +0xc8
    bool attached;                 // +0xcc
    bool field_0xcd;
    bool field_0xce;
};
static_assert(__builtin_offsetof(UnkTransformNode, field_0xce) == 0xce, "layout");

bool fn_7100025bd0(UnkTransformNode* node);

// A root node with children in negative slots takes its transform from its listener.
inline bool UpdateRoot(UnkTransformNode* self) {
    if (self->count > 0) {
        UnkTransformListener* listener = self->listener;
        listener->vtbl->vf_0x18(listener, &self->xform, self->slot);
        self->xform.SetScale(base::math::Vector3(1.0f, 1.0f, 1.0f));
    }
    return true;
}

void fn_7100025d10(UnkUnit32Object_b65a1* object) {
    UnkTransformNode* self = reinterpret_cast<UnkTransformNode*>(object);
    bool updated = self->parent ? fn_7100025bd0(self) : UpdateRoot(self);
    for (UnkTransformNode* child = self->first; updated && child; child = child->next)
        fn_7100025d10(reinterpret_cast<UnkUnit32Object_b65a1*>(child));
}
