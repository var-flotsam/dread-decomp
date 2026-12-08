// CBreakableTileGroupComponent's unit: (re)builds the component's tile group from its entries, adding
// one tile per entry at the owner's position plus the entry's grid offset, then enables the group.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "types.h"

struct UnkObserverById_ovb0055;
struct UnkTileGroupB;

u32 fn_7100ca6f00(UnkObserverById_ovb0055* self, u32 id);
void* fn_7100ca719c(void* manager, u32 id);
void fn_7100ca2554(char* p0, u32 p1);
void fn_7100ca0b44(UnkTileGroup* self, bool enable);
void CBreakableTileGroup_AllocTileArrays(UnkTileGroupB* self, u32 capacity);
UnkQueryObj* CBreakableTileGroup_AddTileAtGridPos(UnkTileGroupB* self, void* unused, const f32* pos);
void fn_7100ca0ef4(UnkTileGroup* self);
bool fn_7100219c84(UnkRenderManager* self, s64 key, bool flag);

extern const f32 g_unk_710164ba70;

// The group as this function sees it.
struct UnkBreakableGroup_l7588dc {
    u8 pad_0x0[0x15];
    bool field_0x15;
};

// A tile as returned by the group: its kind flag and its name.
struct UnkBreakableTile_l7588dc {
    u8 pad_0x0[0x20];
    base::global::CStrId field_0x20;  // name
    u8 pad_0x28[0x14];
    bool field_0x3c;
};

// One tile description of the component (0x48 bytes).
struct UnkTileEntry_l7588dc {
    u32 field_0x0;  // tile kind, 0 for none
    f32 field_0x4;  // grid x
    f32 field_0x8;  // grid y
    u8 pad_0xc[0x4];
    base::global::CStrId field_0x10;  // name
    u8 pad_0x18[0x28];
    bool field_0x40;
    u8 pad_0x41[0x7];
};
static_assert(sizeof(UnkTileEntry_l7588dc) == 0x48, "entry size");

struct UnkTileOwner_l7588dc {
    u8 pad_0x0[0x44];
    f32 field_0x44;  // x
    u8 pad_0x48[0xc];
    f32 field_0x54;  // y
};

struct UnkBreakableTileGroupComponent_l7588dc {
    u8 pad_0x0[0x18];
    UnkTileOwner_l7588dc* field_0x18;
    u8 pad_0x20[0x28];
    u32 field_0x48;  // group id
    u8 pad_0x4c[0x4];
    UnkTileEntry_l7588dc* field_0x50;
    u32 field_0x58;  // entry count
    u8 pad_0x5c[0x44];
    UnkBreakableGroup_l7588dc* field_0xa0;
    u8 pad_0xa8[0x50];
    u32 field_0xf8;
};
static_assert(__builtin_offsetof(UnkBreakableTileGroupComponent_l7588dc, field_0xf8) == 0xf8, "layout");

void fn_71007588dc(UnkBreakableTileGroupComponent_l7588dc* self) {
    UnkGameManagerSub_0x1af8* manager = g_unk_7101d47310->field_0x1af8;
    UnkRenderManager* render = g_unk_7101d47300;

    u32 id = fn_7100ca6f00(reinterpret_cast<UnkObserverById_ovb0055*>(manager), self->field_0x48);
    self->field_0x48 = id;
    UnkBreakableGroup_l7588dc* group = static_cast<UnkBreakableGroup_l7588dc*>(fn_7100ca719c(manager, id));
    self->field_0xa0 = group;
    fn_7100ca2554(reinterpret_cast<char*>(group), self->field_0xf8);
    fn_7100ca0b44(reinterpret_cast<UnkTileGroup*>(self->field_0xa0), false);
    self->field_0xa0->field_0x15 = true;

    u32 count = 0;
    for (UnkTileEntry_l7588dc* entry = self->field_0x50, *end = entry + self->field_0x58; entry != end; ++entry) {
        if (entry->field_0x0 != 0)
            count++;
    }
    if (count == 0)
        return;

    CBreakableTileGroup_AllocTileArrays(reinterpret_cast<UnkTileGroupB*>(self->field_0xa0), count);
    f32 scale = g_unk_710164ba70;
    for (UnkTileEntry_l7588dc* entry = self->field_0x50, *end = entry + self->field_0x58; entry != end; ++entry) {
        if (entry->field_0x0 == 0)
            continue;
        f32 grid_x = entry->field_0x4;
        f32 grid_y = entry->field_0x8;
        UnkTileOwner_l7588dc* owner = self->field_0x18;
        f32 x = owner->field_0x44;
        x += grid_x * scale;
        f32 y = owner->field_0x54;
        y += scale * grid_y;
        base::math::Vector3 pos(x, y, 0.0f);
        UnkBreakableTile_l7588dc* tile = reinterpret_cast<UnkBreakableTile_l7588dc*>(
            CBreakableTileGroup_AddTileAtGridPos(reinterpret_cast<UnkTileGroupB*>(self->field_0xa0),
                                                 reinterpret_cast<void*>(static_cast<u64>(entry->field_0x0)), &pos.x));
        tile->field_0x3c = entry->field_0x40;
        tile->field_0x20 = entry->field_0x10;
        bool hidden = false;
        if (entry->field_0x10.data != &g_string_pool->empty)
            hidden = fn_7100219c84(render, tile->field_0x20.data->string.key, false);
        fn_7100c9e6ac(reinterpret_cast<UnkQueryObj*>(tile), !hidden, true, false);
    }
    fn_7100ca0ef4(reinterpret_cast<UnkTileGroup*>(self->field_0xa0));
    UnkTileGroup* enabled = reinterpret_cast<UnkTileGroup*>(self->field_0xa0);
    fn_7100ca0b44(enabled, fn_710024fbc8(self));
}
