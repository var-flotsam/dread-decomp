// Node routine that calls fn_71004c1894, fn_7100d62b04, sets its vtable and initialises or clears fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkNode_71004c3590.h"
#include "game/UnkPacked.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CStrId;

void CCooldownXBossLavaCarpetAttack_Construct(UnkNode_71004c3590* self) {
    fn_71004c1894(self);
    self->vtable = &g_unk_7101a3e5b8[2];
    self->field_0x70 = &g_unk_7101a22d48[2];
    self->field_0x68 = 0;
    self->field_0x78 = 0;
    self->field_0x80 = 0;
    self->field_0x88 = 0;
    fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(self->field_0xa0));
    self->field_0x1c0 = 0xffffffff00000000ull;
    self->field_0x1d0 = 0;
    self->field_0x1d8 = 0;
    self->field_0x77c.v = 0;
    self->field_0x784 = 1;
    self->field_0x786 = 0;
}
