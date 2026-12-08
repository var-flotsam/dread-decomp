// Unit 32 (tools/tu_map.py): updates a transform-hierarchy node from its parent's matrix, when its
// listener at +0x20 accepts, then resets its angles (flag at +0xce) and notifies the listener.
// Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTransformNode;

struct UnkTransformListener;

struct UnkTransformListenerVtbl {
    u8 pad_0x0[0x10];
    void (*vf_0x10)(UnkTransformListener* self, Transform* xform);
    u8 pad_0x18[0x18];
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

void fn_7100025df8(UnkTransformNode* node, const Transform* xform);

bool fn_7100025bd0(UnkTransformNode* node) {
    UnkTransformListener* listener = node->listener;
    if (!listener->vtbl->vf_0x30(listener))
        return false;
    {
        Transform world;
        *reinterpret_cast<base::math::Matrix44*>(world.m) = node->parent->xform.GetMatrix();
        world.flags = 8;
        world.scale = base::math::Vector3(0.0f, 0.0f, 0.0f);
        world.angle = base::math::Vector3(0.0f, 0.0f, 0.0f);
        fn_7100025df8(node, &world);
    }
    if (node->field_0xce)
        node->xform.SetAngle(reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c));
    listener = node->listener;
    listener->vtbl->vf_0x10(listener, &node->xform);
    return true;
}
