// Unit 32: refreshes a transform node's record (from its parent, or for a root from its owner with
// the scale reset) and then its children's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU32.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTransformNode;
bool fn_7100025bd0(UnkTransformNode* node);

// What a root node belongs to: hands out the record of the child in a slot.
struct UnkXformOwner_l025d10 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual bool GetChildRecord(Transform* out, s32 slot);
};

struct UnkXformNode_l025d10 {
    UnkXformNode_l025d10* parent;  // 0x0
    UnkXformNode_l025d10* first;   // 0x8
    UnkXformNode_l025d10* prev;    // 0x10
    UnkXformNode_l025d10* next;    // 0x18
    UnkXformOwner_l025d10* owner;  // 0x20
    Transform record;              // 0x28
    u32 local[16];                 // 0x84
    s32 slot;                      // 0xc4
    s32 count;                     // 0xc8
};
static_assert(__builtin_offsetof(UnkXformNode_l025d10, count) == 0xc8, "UnkXformNode_l025d10 layout");

// Refreshes the children of a node, unless the node itself could not be refreshed.
static inline void RefreshChildren(UnkXformNode_l025d10* self, bool failed) {
    UnkXformNode_l025d10* child = self->first;
    while (child && !failed) {
        fn_7100025d10(reinterpret_cast<UnkUnit32Object_b65a1*>(child));
        child = child->next;
    }
}

void fn_7100025d10(UnkUnit32Object_b65a1* object) {
    UnkXformNode_l025d10* self = reinterpret_cast<UnkXformNode_l025d10*>(object);
    bool failed = false;
    if (!self->parent) {
        if (self->count > 0) {
            self->owner->GetChildRecord(&self->record, self->slot);
            self->record.SetScale(base::math::Vector3(1.0f, 1.0f, 1.0f));
        }
    } else if (!fn_7100025bd0(reinterpret_cast<UnkTransformNode*>(self))) {
        failed = true;
    }
    RefreshChildren(self, failed);
}
