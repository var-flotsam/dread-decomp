// Destructor (fn_71006d40e4) and deleting destructor (fn_71006d4188) of an object that embeds a
// CTakumakuDashAttack at +0x146d0: the attack's destructor (its listener at +0x40, then CAttack's),
// then the base's (fn_7100369380).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "game/CBehaviorTreeAIComponent.h"

extern void* g_unk_7101a67e00[];  // the object's vtable
extern void* g_unk_7101a67a90[];  // CTakumakuDashAttack's vtable

struct UnkAttack_71006d40e4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkAttackListenerRaw field_0x40;

    void Destroy() {
        vtable = g_unk_7101a67a90 + 2;
        field_0x40.Destroy();
        fn_71003606c0(this);
    }
};

struct UnkOwner_71006d40e4 {
    void** vtable;
    u8 pad_0x8[0x146c8];
    UnkAttack_71006d40e4 field_0x146d0;

    void Destroy() {
        vtable = g_unk_7101a67e00 + 2;
        field_0x146d0.Destroy();
        fn_7100369380(this);
    }
};

void CTakumakuAIComponent_Destroy(UnkOwner_71006d40e4* self) {
    self->Destroy();
}

void CTakumakuAIComponent_DeletingDestroy(UnkOwner_71006d40e4* self) {
    self->Destroy();
    operator delete(self);
}
