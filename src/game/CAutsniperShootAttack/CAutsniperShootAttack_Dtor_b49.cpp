// CAutsniperShootAttack (tools/tu_map.py): the destructor. The vtable, the path member at +0xd0
// (fn_71002ad0dc), the listener at +0x30 (its own vtable and unregister function fn_71010cb2fc;
// game_5821e4/CAttackDtor.h), then CAttack's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/CAttackDtor.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CEnemyMovement.h"
#include "game/navmesh/SNavMeshPath.h"

struct UnkObject_71002ad0dc;

struct UnkAutsniperShootAttack_b49 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkAttackListenerRaw listener;
    u8 pad_0x50[0x80];
    u8 field_0xd0[8];
};

void fn_71003d37d8(UnkAutsniperShootAttack_b49* self) {
    self->vtable = g_unk_7101a2e5d0 + 2;
    fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(self->field_0xd0));
    self->listener.Destroy(g_unk_7101a2aef8, fn_71010cb2fc);
    fn_71003606c0(self);
}
