// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Stores a three-float vector at
// +0x174 of the player registered under `key` and marks it changed (+0x1a4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkRumbleTable.h"
#include "types.h"

using base::math::CVector3D;

struct UnkRumblePlayer_l070344 {
    u8 pad_0x0[0x174];
    CVector3D vec;  // 0x174
    u8 pad_0x180[0x24];
    u8 changed;  // 0x1a4
};
static_assert(__builtin_offsetof(UnkRumblePlayer_l070344, changed) == 0x1a4, "UnkRumblePlayer placeholder layout");

struct UnkRumbleTable_l070344;

void fn_7100070344(UnkRumbleTable_l070344* manager, u64 key, const CVector3D* vec) {
    auto* self = reinterpret_cast<UnkRumbleTable<UnkRumblePlayer_l070344>*>(manager);
    if (!self->Has(key))
        return;
    if (UnkRumblePlayer_l070344* player = self->At(key)) {
        player->vec.x = vec->x;
        player->vec.y = vec->y;
        player->vec.z = vec->z;
        player->changed = 1;
    }
}
