// Unit 1629: whether an entity can be interacted with in a mode. Mode 2 takes any link of its model, mode 1 a
// link to a door for which fn_71008d0db4 answers yes; failing that, both take the model's query object in state
// 1 or 7. Any other mode asks for an object in state 2 in that object's group. Names and layouts are placeholders.
#include "base/reflection.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTileGroup;

// One tile of a group.
struct UnkQueryObj {
    u32 field_0x0;  // index
    u32 field_0x4;  // type
    u32 field_0x8;  // cell x
    u32 field_0xc;  // cell y
    u8 pad_0x10[0x18];
    f32 field_0x28;  // x
    f32 field_0x2c;  // y
    UnkTileGroup* field_0x30;
    s32 state;  // 0x38
    bool field_0x3c;
    u8 pad_0x3d[0xb];
    u64 field_0x48;
    u8 pad_0x50[0x58];
};
static_assert(sizeof(UnkQueryObj) == 0xa8, "UnkQueryObj placeholder layout");

struct UnkTileCollider;

struct UnkTileGroup {
    u8 pad_0x0[0x14];
    bool field_0x14;
    u8 pad_0x15[0x3];
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    s32 field_0x24;
    s32 field_0x28;
    u8 pad_0x2c[0x14];
    u32 field_0x40;
    UnkQueryObj* field_0x48;
    u8 pad_0x50[0x8];
    u32* field_0x58;
    u8 pad_0x60[0x68];
    u32 field_0xc8;
    UnkTileCollider* field_0xd0;
};

// A link of the model to another object (a door), held through a weak handle.
struct UnkModelLink_ad00ac {
    void* key;
    WeakHandle* handle;  // 0x8
    u32 kind;            // 0x10

    // The door it leads to, or null.
    UnkDoorLock* Door() const {
        if (!handle || !handle->target)
            return nullptr;
        return fn_71002af860(handle->target);
    }
};

struct UnkModel_ad00ac {
    u8 pad_0x0[0x124];
    u32 link_count;         // 0x124
    u8 link_storage[0xc4];  // 0x128: room for the links, built in place as they are added

    const UnkModelLink_ad00ac* begin() const { return reinterpret_cast<const UnkModelLink_ad00ac*>(link_storage); }
    const UnkModelLink_ad00ac* end() const { return begin() + link_count; }
};
static_assert(__builtin_offsetof(UnkModel_ad00ac, link_storage) == 0x128, "layout");

struct UnkEntityObj_ad00ac {
    u8 pad_0x0[0x60];
    bool field_0x60;
    u8 pad_0x61[0x7];
    UnkModel_ad00ac* model;  // 0x68
};

struct UnkEntity_ad00ac {
    u8 pad_0x0[0x10];
    bool enabled;  // 0x10
    u8 pad_0x11[0x7];
    UnkEntityObj_ad00ac* obj;  // 0x18
};

bool fn_7100ad00ac(UnkEntity_ad0294* self, u32 mode) {
    UnkEntity_ad00ac* entity = reinterpret_cast<UnkEntity_ad00ac*>(self);
    if (!entity->enabled)
        return false;
    UnkEntityObj_ad00ac* obj = entity->obj;
    if (!obj || obj->field_0x60)
        return true;
    const bool by_doors = mode == 1 || mode == 2;
    UnkModel_ad00ac* model = obj->model;
    if (by_doors) {
        if (!model)
            return false;
        bool linked = false;
        u32 found = 0;  // bit 0
        for (const UnkModelLink_ad00ac& link : *model) {
            UnkDoorLock* door = link.Door();
            if (mode == 2)
                linked = true;
            else if (door && fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(door)))
                found = 1;
        }
        if (linked)
            return true;
        if (!(found & 1)) {
            UnkQueryObj* tile = fn_71002b37d8(entity->obj->model);
            if (tile && (fn_7100c9e960(tile) == 1 || fn_7100c9e960(tile) == 7))
                found = 1;
        }
        return found & 1;
    }
    UnkQueryObj* tile = fn_71002b37d8(model);
    if (!tile)
        return false;
    UnkTileGroup* group = tile->field_0x30;
    if (!group)
        return false;
    for (u32 i = 0; i < group->field_0x40; ++i) {
        UnkQueryObj* other = reinterpret_cast<UnkQueryObj*>(fn_7100ca1ea8(group, i));
        if (other && other->state == 2)
            return true;
    }
    return false;
}
