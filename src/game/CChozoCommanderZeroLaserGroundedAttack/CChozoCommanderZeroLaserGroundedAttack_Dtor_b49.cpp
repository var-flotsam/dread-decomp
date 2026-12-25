// CChozoCommanderZeroLaserGroundedAttack (tools/tu_map.py): the destructors. The vtable, the listener at
// +0xa0 (game_5821e4/CAttackDtor.h), the array at +0x78 (base::global::CRntVector, freed), then CAttack's
// destructor; fn_7100448964 also frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "../../game_5821e4/CAttackDtor.h"
#include "game/CChozoCommanderZeroLaserGroundedAttack.h"

struct UnkZeroLaserGroundedAttack_b49 {
    void** vtable;
    u8 pad_0x8[0x70];
    base::global::CRntVector<u64> field_0x78;
    UnkAttackListenerRaw listener;

    void Destroy() {
        vtable = g_unk_7101a36718 + 2;
        listener.Destroy();
        field_0x78.Free();
        fn_71003606c0(this);
    }
};
static_assert(__builtin_offsetof(UnkZeroLaserGroundedAttack_b49, listener) == 0xa0, "layout");

void CChozoCommanderZeroLaserGroundedAttack_Destroy(UnkZeroLaserGroundedAttack_b49* self) {
    self->Destroy();
}

void CChozoCommanderZeroLaserGroundedAttack_DestroyAndDelete(UnkZeroLaserGroundedAttack_b49* self) {
    self->Destroy();
    operator delete(self);
}
