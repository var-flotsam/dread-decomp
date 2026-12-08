// CWeaponMovement's unit: a weapon's hit on a breakable tile. When the weapon breaks tiles, the tile it
// hits is broken (state 2) or marked hit (state 1), and true says the hit was taken.
// Names and layouts are placeholders.
#include "game/CBreakableTileGroup.h"
#include "game/CGrabComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkPlayer.h"
#include "game/UnkQueryObj.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkWeaponInfo_lac7db8 {
    u8 pad_0x0[0xe4];
    bool breaks_tiles;
};

struct UnkWeaponMovement_lac7db8 {
    u8 pad_0x0[0x2fc];
    u32 field_0x2fc;
    u8 pad_0x300[0x148];
    u32 field_0x448;  // tile kinds this weapon breaks outright, one bit each
    u8 pad_0x44c[0x2c];
    UnkWeaponInfo_lac7db8* info;
};
static_assert(__builtin_offsetof(UnkWeaponMovement_lac7db8, info) == 0x478, "layout");

struct UnkWeaponHit_lac7db8 {
    u8 pad_0x0[0x14];
    u8 at[0xc];  // 0x14
    u8 arg[0x1c];  // 0x20
    u8 flags;  // 0x3c
};
static_assert(__builtin_offsetof(UnkWeaponHit_lac7db8, flags) == 0x3c, "layout");

// The +0x1af8 object of the game manager, seen for its mode at +0xd8.
struct UnkTileMode_lac7db8 {
    u8 pad_0x0[0xd8];
    u32 mode;
    bool field_0xdc;
};

bool fn_7100ac7db8(UnkWeaponMovement_lac7db8* self, base::reflection::ReflectedObject* group, void* unused2,
                   void* unused3, UnkWeaponHit_lac7db8* hit) {
    if (!self->info->breaks_tiles)
        return false;
    if (g_unk_7101d47310->field_0x1af8->field_0xdc)
        return true;
    void* part = fn_7100dec788(g_unk_7101d47310)->field_0x260;
    if (part && fn_710113d83c(part))
        return true;

    UnkTileQuery_A3_b64* found;
    if (hit->flags & 0x20)
        found = fn_7100ca1ecc(group, hit->at, hit->arg, true);
    else
        found = fn_7100ca1ecc(group, hit->at, nullptr, true);
    UnkQueryObj* tile = reinterpret_cast<UnkQueryObj*>(found);
    if (!tile)
        return false;
    bool taken = true;
    if (tile->state != 2) {
        u32 kind = fn_7100c9e960(tile);
        bool breaks = kind < 2 || (self->field_0x448 & (1u << kind)) != 0;
        if (breaks) {
            fn_7100c9ea08(tile);
            fn_7100c9e6ac(tile, 2, false, false);
        } else {
            u32 mode = reinterpret_cast<UnkTileMode_lac7db8*>(g_unk_7101d47310->field_0x1af8)->mode;
            if (mode == 0 || (mode == 1 && !(self->field_0x2fc & 0x8207001)))
                fn_7100c9e6ac(tile, 1, false, false);
            else
                taken = false;
        }
    }
    return taken;
}
