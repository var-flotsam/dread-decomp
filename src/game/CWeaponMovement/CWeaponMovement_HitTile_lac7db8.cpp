// CWeaponMovement's unit: a weapon's hit on a breakable tile. When the weapon breaks tiles, the tile it hits is
// broken (state 2) or marked hit (state 1), and true says the hit was taken.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "game/CGrabComponent.h"
#include "game/CWeaponMovement.h"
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
    u32 breakable_tile_types;  // 0x448, one bit for each kind this weapon breaks outright
    u8 pad_0x44c[0x2c];
    UnkWeaponInfo_lac7db8* info;  // 0x478
};
static_assert(__builtin_offsetof(UnkWeaponMovement_lac7db8, info) == 0x478, "layout");

struct UnkWeaponHit_lac7db8 {
    u8 pad_0x0[0x14];
    f32 point[3];   // 0x14
    f32 normal[3];  // 0x20
    u8 pad_0x2c[0x10];
    u8 flags;  // 0x3c
};
static_assert(__builtin_offsetof(UnkWeaponHit_lac7db8, flags) == 0x3c, "layout");

// The +0x1af8 object of the game manager, seen for its mode at +0xd8.
struct UnkTileMode_lac7db8 {
    u8 pad_0x0[0xd8];
    u32 mode;
    bool field_0xdc;
};

static inline UnkTileMode_lac7db8* TileMode(UnkGameManager* manager) {
    return reinterpret_cast<UnkTileMode_lac7db8*>(manager->field_0x1af8);
}

bool fn_7100ac7db8(UnkGrappleBeamHit_ovb0047* movement, base::reflection::ReflectedObject* tiles, void*, void*,
                   UnkGrappleHitData_ovb0047* data) {
    auto* self = reinterpret_cast<UnkWeaponMovement_lac7db8*>(movement);
    auto* hit = reinterpret_cast<UnkWeaponHit_lac7db8*>(data);
    if (!self->info->breaks_tiles)
        return false;
    UnkGameManager* manager = g_unk_7101d47310;
    if (TileMode(manager)->field_0xdc)
        return true;
    void* part = fn_7100dec788(manager)->field_0x260;
    if (part && fn_710113d83c(part))
        return true;

    UnkQueryObj* tile;
    if (hit->flags & 0x20)
        tile = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(tiles, hit->point, hit->normal, true));
    else
        tile = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(tiles, hit->point, nullptr, true));
    if (!tile)
        return false;
    if (tile->state == 2)
        return true;

    u32 kind = fn_7100c9e960(tile);
    bool breaks_kind = (self->breakable_tile_types & (1u << kind)) != 0;
    if ((kind < 2) | breaks_kind) {
        fn_7100c9ea08(tile);
        fn_7100c9e6ac(tile, 2, false, false);
        return true;
    }
    switch (TileMode(g_unk_7101d47310)->mode) {
    case 0:
        fn_7100c9e6ac(tile, 1, false, false);
        return true;
    case 1:
        if (!(self->field_0x2fc & 0x8207001)) {
            fn_7100c9e6ac(tile, 1, false, false);
            return true;
        }
        break;
    }
    return false;
}
