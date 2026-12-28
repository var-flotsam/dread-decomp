// behaviortree::CComposite unit (tools/tu_map.py): stores the behaviour tree at +0x10 (CBehavior::tree) and
// passes it on to every child (virtual slot 0x48), the children array (+0x30, count +0x38) re-read after each
// call. fn_710039672c does the same for the entity at +0x18 (CBehavior::entity) and slot 0x50. The views'
// other names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

class CEntity;
namespace behaviortree {
class CBehaviorTree;
}

struct UnkBtNode {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(behaviortree::CBehaviorTree* tree);
    virtual void vf_0x50(CEntity* entity);
};

struct UnkBtComposite {
    u8 pad_0x0[0x10];
    behaviortree::CBehaviorTree* tree;  // 0x10
    CEntity* entity;                     // 0x18
    u8 pad_0x20[0x10];
    UnkBtNode** children;   // 0x30
    u32 count;              // 0x38
};

void fn_71003966cc(UnkBtComposite* self, behaviortree::CBehaviorTree* tree) {
    self->tree = tree;
    for (UnkBtNode** it = self->children; it != self->children + self->count; ++it)
        (*it)->vf_0x48(tree);
}

void fn_710039672c(UnkBtComposite* self, CEntity* entity) {
    self->entity = entity;
    for (UnkBtNode** it = self->children; it != self->children + self->count; ++it)
        (*it)->vf_0x50(entity);
}
