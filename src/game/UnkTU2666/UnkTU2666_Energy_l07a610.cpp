// Unit 2666 Lua binding: returns a table of the player's life: its current energy, the energy in the
// current tank, and its current and maximum energy tanks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

// The player's life component, as this function reads it.
struct UnkLife_l07a610 {
    u8 pad_0x0[0x54];
    f32 energy;  // 0x54
    u8 pad_0x58[0x2b4];
    f32 tank_energy;  // 0x30c
    u32 max_tanks;    // 0x310
    s32 tanks;        // 0x314
};
static_assert(__builtin_offsetof(UnkLife_l07a610, tank_energy) == 0x30c, "UnkLife_l07a610::tank_energy");

int fn_710107a610(lua_State* L) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return 0;

    PropertyBag bag;
    if (auto* life = reinterpret_cast<UnkLife_l07a610*>(player->field_0x1c0)) {
        fn_710033187c(&bag, CStrId("CurrentEnergy", true), life->energy);
        fn_710033187c(&bag, CStrId("CurrentTankEnergy", true),
                      life->energy - life->tank_energy * (f32)life->tanks);
        fn_7100aa3b9c(&bag, CStrId("CurrentTanks", true), life->tanks);
        fn_7100aa3b9c(&bag, CStrId("MaxTanks", true), life->max_tanks);
    }
    return fn_71010c0b40(L, "t", &bag);
}
