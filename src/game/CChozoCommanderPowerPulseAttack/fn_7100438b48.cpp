// Constructor tail: runs the base constructor, clears the state at 0x58..0x75 and, when the owner
// has an object at +0x298, sends it a query record whose direction is the third column of the
// owner's matrix (fn_710002614c). Finishes with fn_7100426b54 on a fixed key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTurnQuery.h"
#include "game/UnkTurnQueryClear.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkSelf_7100438b48 {
    u8 pad_0x0[8];
    UnkActor* field_0x8;
    u8 pad_0x10[0x48];
    u8 field_0x58;
    u8 pad_0x59[3];
    u8 field_0x5c[0x20];
};

void fn_7100438b48(UnkSelf_7100438b48* self) {
    fn_710042bb3c(self);
    UnkActor* owner = self->field_0x8;
    self->field_0x58 = 0;
    __builtin_memset(self->field_0x5c, 0, 13);
    __builtin_memset(self->field_0x5c + 0x10, 0, 10);
    if (owner->field_0x298) {
        UnkTurnQuery query;
        ClearTurnQuery(&query);
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
        query.field_0x8 = base::math::CVector3D{m.m[2], m.m[6], m.m[10]};  // the third column (the facing)
        query.field_0x14 = 1;
        fn_71006f4b0c(self->field_0x8->field_0x298, &query, 1);
    }
    fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x8f4e8a524ebacc1bull, false);
}
