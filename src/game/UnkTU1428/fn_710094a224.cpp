// CMorphBallMovement's unit (hint only): asks the movement to move to a target; on success runs its follow-up and
// writes back the node translation the request changed, else remembers the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/CCharacterMovement.h"
#include "game/UnkXformNode.h"

struct UnkBallNode_l94a224 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x31c];
    u8 dirty_0x3b0;
};

struct UnkBallTarget_l94a224 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkBallMovement_l94a224 {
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
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual bool vf_0x200(base::math::Vector3* position, void* unused, u32 flags, void* shape, s32 mode);
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual void vf_0x2a8();
    virtual void vf_0x2b0(UnkBallTarget_l94a224* target);
    u8 pad_0x8[0x28];
    UnkBallNode_l94a224* node;
    u8 pad_0x38[0x390];
    u32 field_0x3c8;
    u8 pad_0x3cc[0x2234];
    UnkBallTarget_l94a224* field_0x2600;
};

void fn_710094a224(UnkBallMovement_l94a224* self, UnkBallTarget_l94a224* target) {
    if (reinterpret_cast<UnkBallTarget_l94a224*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(self))) == target)
        return;
    UnkBallNode_l94a224* node = self->node;
    base::math::Vector3 current = node->transform.GetTranslation();
    base::math::Vector3 position = current;
    UnkBallTarget_l94a224* remembered = target;
    if (self->vf_0x200(&position, nullptr, self->field_0x3c8, target->field_0x158, 3)) {
        self->vf_0x2b0(target);
        if (UNK_CHANGED(position.x, current.x) || UNK_CHANGED(position.y, current.y) ||
            UNK_CHANGED(position.z, current.z)) {
            node = self->node;
            node->transform.SetTranslation(position);
            node->dirty_0x3b0 = 1;
        }
        remembered = nullptr;
    }
    self->field_0x2600 = remembered;
}
