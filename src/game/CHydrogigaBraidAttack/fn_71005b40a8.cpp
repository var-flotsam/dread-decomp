// CHydrogigaBraidAttack's deleting destructor: its listener (+0x70), then CHydrogigaAttack's
// part (vtable store, the string-id array at +0x28), CAttack's, and the delete.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/CHydrogigaAttack.h"


struct UnkAttack_71005b40a8 {
    void** vtable;
    u8 pad_0x8[0x20];
    base::global::CRntVector<base::UnkStrIdMember> field_0x28;
    u8 pad_0x50[0x20];
    UnkAttackListenerRaw field_0x70;
};

void CHydrogigaBraidAttack_DestroyAndDelete(UnkAttack_71005b40a8* self) {
    self->vtable = g_unk_7101a505c8 + 2;
    self->field_0x70.Destroy();
    self->vtable = g_unk_7101a504d0 + 2;
    self->field_0x28.Free();
    fn_71003606c0(self);
    operator delete(self);
}
