// Destructor (fn_710069f1a0) and deleting destructor (fn_710069f244) of an object that embeds a
// CScourgeTongueSlashAttack at +0x146c8: the attack's destructor (its listener at +0x40, then CAttack's),
// then the base's (fn_7100369380).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "game/CBehaviorTreeAIComponent.h"

extern void* g_unk_7101a61f08[];  // the object's vtable
extern void* g_unk_7101a61c20[];  // CScourgeTongueSlashAttack's vtable

struct UnkAttack_710069f1a0 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkAttackListenerRaw field_0x40;

    void Destroy() {
        vtable = g_unk_7101a61c20 + 2;
        field_0x40.Destroy();
        fn_71003606c0(this);
    }
};

struct UnkOwner_710069f1a0 {
    void** vtable;
    u8 pad_0x8[0x146c0];
    UnkAttack_710069f1a0 field_0x146c8;

    void Destroy() {
        vtable = g_unk_7101a61f08 + 2;
        field_0x146c8.Destroy();
        fn_7100369380(this);
    }
};

void CScourgeAIComponent_Destroy(UnkOwner_710069f1a0* self) {
    self->Destroy();
}

void CScourgeAIComponent_DestroyAndDelete(UnkOwner_710069f1a0* self) {
    self->Destroy();
    operator delete(self);
}
