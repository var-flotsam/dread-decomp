// CAIAttackComponent unit: runs the base update, then, unless the owner's frost-bite component is frozen while
// the attack is active, forwards the time step to the attack object's virtual slot 0x40. Names and layouts are placeholders.
#include "game/CComponent.h"
#include "game/CFrozenComponent.h"
#include "types.h"

struct UnkAttackInner_l134084 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual bool vf_0x48();
};

struct UnkAttackObject_l134084 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(f32 dt);
    u8 pad_0x8[0x18];
    UnkAttackInner_l134084* inner;
};

struct UnkOwner_l134084 {
    u8 pad_0x0[0x2c8];
    void* frostbite;
};

struct UnkAttackAI_l134084 {
    u8 pad_0x0[0x30];
    UnkOwner_l134084* owner;
    u8 pad_0x38[0x168];
    UnkAttackObject_l134084* attack;
};

static inline bool IsActiveAndFrozen(UnkAttackObject_l134084* attack, UnkOwner_l134084* owner) {
    UnkAttackInner_l134084* inner = attack->inner;
    void* frostbite = owner->frostbite;
    bool active = inner->vf_0x48();
    return frostbite && active && fn_71007f9f20(frostbite);
}

// CLEANUP(steering): barrier: keeps the null path's test of the result, which would be folded away
void fn_7101134084(UnkAttackAI_l134084* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    bool frozen = false;
    if (UnkAttackObject_l134084* attack = self->attack)
        frozen = IsActiveAndFrozen(attack, self->owner);
    // Keeps the test of frozen on the path without an attack object.
    asm("" : "+r"(frozen));
    if (!frozen && self->attack)
        self->attack->vf_0x40(dt);
}
