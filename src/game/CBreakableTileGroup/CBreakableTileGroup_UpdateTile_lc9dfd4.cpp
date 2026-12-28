// CBreakableTileGroup unit: advances one tile by dt (respawn and break timers, finished effects).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU285.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "types.h"

void* AllocateObject(u64 size, u32 tag);

struct UnkTileGroupTile;

struct UnkTileEffect_c9dfd4 {
    u8 pad_0x0[0x138];
    f32 field_0x138;  // the time left
};

struct UnkTileSound_c9dfd4 {
    u8 pad_0x0[0x28];
    u8 field_0x28;
};

struct UnkBreakableTile_c9dfd4 {
    u32 field_0x0;  // the tile's index in its group
    u32 field_0x4;  // its type
    u8 pad_0x8[0x8];
    f32 field_0x10;  // the respawn timer
    f32 field_0x14;  // the game time when it broke
    u8 pad_0x18[0x4];
    f32 field_0x1c;
    u8 pad_0x20[0x10];
    UnkTileGroup* field_0x30;
    s32 state;  // 0x38
    bool field_0x3c;
    f32 field_0x40;
    u64 field_0x48;  // a render object, 0xffffffff when there is none
    UnkTileEffect_c9dfd4* field_0x50;
    UnkTileSound_c9dfd4* field_0x58;
};

bool fn_7100c9e2a8(UnkQueryObj* self);
f32 fn_7100ca6af8(u32 type);

static inline UnkManager* SubAreaManager() {
    UnkManager* m = g_unk_7101d47360;
    if (!m) {
        m = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(m);
        g_unk_7101d47360 = m;
    }
    return m;
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

void fn_7100c9dfd4(UnkTileGroupTile* tile, f32 dt) {
    UnkBreakableTile_c9dfd4* self = reinterpret_cast<UnkBreakableTile_c9dfd4*>(tile);
    UnkQueryObj* obj = reinterpret_cast<UnkQueryObj*>(tile);
    if (self->state == 2) {
        if (!self->field_0x3c && fn_7100ca6af8(self->field_0x4) > 0.0f && self->field_0x10 > 0.0f) {
            self->field_0x10 -= dt;
            if (self->field_0x10 <= 0.0f) {
                if (fn_7100c9e2a8(obj)) {
                    self->field_0x10 = 0.0f;
                    fn_7100c9e6ac(obj, 1, false, false);
                    fn_7100ca1180(self->field_0x30);
                } else if (self->field_0x4 == 7) {
                    self->field_0x10 = 1e-5f;
                } else {
                    self->field_0x10 = 0.3f;
                }
            }
        }
    } else {
        if ((self->state == 1) & (self->field_0x1c > 0.0f)) {
            const f32 left = self->field_0x1c - dt;
            self->field_0x1c = !(left < 0.0f) ? left : 0.0f;
            if (self->field_0x48 != 0xffffffff) {
                base::math::Vector3 pos(0.0f, 0.0f, 0.0f);
                base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
                fn_7100ca0c40(self->field_0x30, self->field_0x0, &pos);
                fn_7100ca0c78(self->field_0x30, self->field_0x0, &pos, &scale);
                base::math::Matrix44 m = fn_71000791a8(pos, g_unk_710164ba64, scale);
                fn_7100219e64(g_unk_7101d47300, self->field_0x48, &m);
            }
        }
        if (self->field_0x40 >= 0.0f && !fn_7100eef674(SubAreaManager())) {
            self->field_0x40 -= dt;
            if (self->field_0x40 < 0.0f) {
                if (self->field_0x14 > 0.0f)
                    self->field_0x14 = g_unk_7101d47310->field_0x2444;
                self->field_0x40 = -1.0f;
                fn_7100c9e6ac(obj, 2, false, false);
            }
        }
    }
    if (self->field_0x50 && self->field_0x50->field_0x138 <= 0.0f) {
        fn_71011a91c4(ModelManager(), self->field_0x50, 0);
        self->field_0x50 = nullptr;
    }
    if (self->field_0x58 &&
        !fn_71002084b4(reinterpret_cast<UnkUnit285_b46a1*>(&self->field_0x58->field_0x28))) {
        fn_71011a91c4(ModelManager(), self->field_0x58, 0);
        self->field_0x58 = nullptr;
    }
}
