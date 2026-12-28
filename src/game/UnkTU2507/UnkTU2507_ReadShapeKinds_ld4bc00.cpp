// Unit 2507: the mask of collision shape kinds that a text names, one bit for each name between its "|"
// signs; "ALL" names every kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntString.h"
#include "game/UnkStrIdSplit.h"
#include "game/UnkTU2507.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;

struct UnkShapeNames_ld4bc00 : UnkStrPieceList {
    UnkShapeNames_ld4bc00() {
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
        vtable = g_unk_7101a74458 + 0x10;
        pool_vtable = g_block_pool_vtable + 0x10;
        pool_parent = nullptr;
        BlockFreeList_Construct(&blocks);
        field_0x68 = 0;
        field_0x6c = false;
    }
    ~UnkShapeNames_ld4bc00() { fn_71007fd1dc(this); }
};

static inline bool IsEqual(const CRntString* a, const CRntString* b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(a), reinterpret_cast<const UnkCompared_0x30*>(b));
}

u32 fn_7100d4bc00(const CRntString* text) {
    if (!text->data || !*text->data)
        return 0;

    UnkShapeNames_ld4bc00 names;
    fn_71007fcdf4(text->data, "|", &names);
    u32 kinds = 0;
    for (UnkStrPiece* piece = names.head; piece; piece = piece->next) {
        const CRntString* name = reinterpret_cast<const CRntString*>(piece);
        static const CRntString s_all("ALL");
        if (IsEqual(name, &s_all)) {
            kinds |= 0x7fffffff;
            continue;
        }
        if (CRntString_EqualsCString(name, "GENERIC"))
            kinds |= 1 << 0;
        if (CRntString_EqualsCString(name, "AI"))
            kinds |= 1 << 1;
        if (CRntString_EqualsCString(name, "CAMERA_RED"))
            kinds |= 1 << 2;
        if (CRntString_EqualsCString(name, "PLAYER_COLLISIONS"))
            kinds |= 1 << 3;
        if (CRntString_EqualsCString(name, "CHARACTER_PLAYER"))
            kinds |= 1 << 4;
        if (CRntString_EqualsCString(name, "HITTABLE_PLAYER"))
            kinds |= 1 << 5;
        if (CRntString_EqualsCString(name, "CHARACTER_ENEMY"))
            kinds |= 1 << 6;
        if (CRntString_EqualsCString(name, "HITTABLE_ENEMY"))
            kinds |= 1 << 7;
        if (CRntString_EqualsCString(name, "DAMAGE"))
            kinds |= 1 << 8;
        if (CRntString_EqualsCString(name, "CHARACTER_FROZEN"))
            kinds |= 1 << 9;
        if (CRntString_EqualsCString(name, "HITTABLE_PROP"))
            kinds |= 1 << 10;
        if (CRntString_EqualsCString(name, "GRAPPLE_HELPER"))
            kinds |= 1 << 11;
        if (CRntString_EqualsCString(name, "HITTABLE_ENEMY_NO_AUTOAIM"))
            kinds |= 1 << 12;
        if (CRntString_EqualsCString(name, "BREAKABLE_TILE_BLOCKER"))
            kinds |= 1 << 13;
        if (CRntString_EqualsCString(name, "LISTENER"))
            kinds |= 1 << 14;
        if (CRntString_EqualsCString(name, "ROTATING"))
            kinds |= 1 << 15;
        if (CRntString_EqualsCString(name, "PLAYER_TRIGGER"))
            kinds |= 1 << 16;
        if (CRntString_EqualsCString(name, "MAGNET_SURFACE"))
            kinds |= 1 << 17;
        if (CRntString_EqualsCString(name, "BREAKABLE_TILE_DESTROYER"))
            kinds |= 1 << 18;
        if (CRntString_EqualsCString(name, "HITTABLE_BREAKABLE_TILE"))
            kinds |= 1 << 19;
        if (CRntString_EqualsCString(name, "FLOOR_SLIDE_TUNNEL"))
            kinds |= 1 << 20;
        if (CRntString_EqualsCString(name, "NO_RUN_NEAR_WALL"))
            kinds |= 1 << 21;
        if (CRntString_EqualsCString(name, "DAMAGE_ENEMY_TO_ENEMY"))
            kinds |= 1 << 22;
        if (CRntString_EqualsCString(name, "MULTILOCKON"))
            kinds |= 1 << 23;
        if (CRntString_EqualsCString(name, "WIDEBEAM"))
            kinds |= 1 << 24;
        if (CRntString_EqualsCString(name, "MISSILE"))
            kinds |= 1 << 25;
        if (CRntString_EqualsCString(name, "AVOID_SCREW_AND_SPIN"))
            kinds |= 1 << 26;
        if (CRntString_EqualsCString(name, "FLOOR_SLIDE_TUNNEL_ALT"))
            kinds |= 1 << 27;
        if (CRntString_EqualsCString(name, "DOOR_BLOCKER"))
            kinds |= 1 << 28;
        if (CRntString_EqualsCString(name, "IGNORE_GHOST_AURA"))
            kinds |= 1 << 29;
        if (CRntString_EqualsCString(name, "MELEE_REACTION"))
            kinds |= 1 << 30;
    }
    return kinds;
}
