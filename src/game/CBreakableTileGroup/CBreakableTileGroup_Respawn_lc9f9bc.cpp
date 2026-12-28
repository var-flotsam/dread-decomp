// CBreakableTileGroup unit: a broken tile's per-frame update, counting down its respawn time and
// bringing it back (state 1) when it runs out, then refreshing its render layer and render object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "game/UnkTileGroup.h"
#include "types.h"

namespace base {
template <class Arg>
struct DeferredCallback;
}

struct UnkQueryObj;

// One tile of a group (the layout of UnkQueryObj, with the time it was broken at +0x14).
struct UnkRespawnTile {
    u32 field_0x0;  // the tile's index in its group
    u32 field_0x4;  // its type
    u32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;  // the respawn time left
    f32 field_0x14;  // the game time of the last update, 0 when none
    u32 field_0x18;
    u32 field_0x1c;
    base::global::CStrId field_0x20;  // a render layer
    f32 field_0x28;
    f32 field_0x2c;
    UnkTileGroup* field_0x30;
    s32 state;  // 0x38: 0 intact, 1 hit, 2 broken
    bool field_0x3c;  // set when the tile has no respawn time of its type
    u8 pad_0x3d[0xb];
    u64 field_0x48;  // a render object, 0xffffffff when there is none
    u8 pad_0x50[0x58];
};
static_assert(sizeof(UnkRespawnTile) == 0xa8, "UnkRespawnTile placeholder layout");

static const u64 kNoRenderObject = 0xffffffff;

using UnkTileEventSet = base::DeferredSet<base::DeferredCallback<const void*>>;
extern UnkTileEventSet g_unk_7172795e08;

struct UnkTileStateEvent {
    u32 group;
    u32 tile;
    s32 old_state;
    s32 new_state;

    UnkTileStateEvent(u32 group_, u32 tile_, s32 old_state_, s32 new_state_)
        : group(group_), tile(tile_), old_state(old_state_), new_state(new_state_) {}
};

bool fn_7100c9e2a8(UnkQueryObj* self);
void fn_7100c9ea2c(UnkQueryObj* self);
f32 fn_7100ca6af8(u32 type);

static inline bool Both(bool a, bool b) {
    return a && b;
}

void fn_7100c9f9bc(UnkQueryObj* tile) {
    UnkRespawnTile* self = reinterpret_cast<UnkRespawnTile*>(tile);
    const f32 respawn_time = self->field_0x3c ? 0.0f : fn_7100ca6af8(self->field_0x4);
    const bool has_time = !(respawn_time <= 0.0f);
    const bool timed = !self->field_0x3c;
    const bool may_respawn = self->field_0x4 != 4 && self->field_0x4 != 5;
    const bool respawns = Both(has_time, Both(timed, may_respawn));
    if (self->state == 2 && self->field_0x14 != 0.0f &&
        Both(respawns, fn_7100c9e2a8(tile))) {
        f32 elapsed = self->field_0x14 != 0.0f ? g_unk_7101d47310->field_0x2444 - self->field_0x14 : 0.0f;
        if (elapsed >= self->field_0x10) {
            self->field_0x10 = 0.0f;
            s32 old_state = self->state;
            self->field_0x1c = 0;
            self->state = 1;
            fn_7100ca1180(self->field_0x30);
            if (old_state != self->state) {
                UnkTileStateEvent event(self->field_0x30->field_0x10, self->field_0x0, old_state,
                                        self->state);
                fn_7100ca0118(&g_unk_7172795e08, &event);
            }
        } else {
            self->field_0x10 -= elapsed;
        }
    }
    self->field_0x14 = 0.0f;

    if (self->field_0x20.data != &g_string_pool->empty) {
        auto show = reinterpret_cast<u32 (*)(UnkRenderManager*, bool, u64, u32, bool)>(fn_7100219c6c);
        s32 state = self->state;
        while (show(g_unk_7101d47300, state == 0, self->field_0x20.data->Key(), 0, false) == 2) {
        }
    }

    if (self->state == 1 || fn_7100deabe4(g_unk_7101d47310)) {
        if (self->field_0x48 == kNoRenderObject) {
            self->field_0x1c = 0;
            fn_7100c9ea2c(tile);
            if (self->field_0x48 != kNoRenderObject) {
                base::math::Vector3 pos(0.0f, 0.0f, 0.0f);
                base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
                fn_7100ca0c40(self->field_0x30, self->field_0x0, &pos);
                fn_7100ca0c78(self->field_0x30, self->field_0x0, &pos, &scale);
                base::math::Matrix44 m = fn_71000791a8(pos, g_unk_710164ba64, scale);
                fn_7100219e64(g_unk_7101d47300, self->field_0x48, &m);
            }
        }
    }
}
