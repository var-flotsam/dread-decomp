// CBillboardComponent unit (tools/tu_map.py unit 1152): moves up to the source group's pending count
// of ready billboards (from the last one back) into another group, keeping each one where it is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

struct UnkBillboardCollision_b66a4;
struct UnkBillboardKey_b66a4;
void CBillboardCollisionComponent_MoveMappedKeyCountToId(UnkBillboardCollision_b66a4* self, UnkBillboardKey_b66a4* key, u32 id);

struct UnkSwarmGroups_ovb6;
struct UnkSwarmGroup_ovb6;
struct UnkBillboardGroup_l729654;

struct UnkBillboard_l729654 {
    u8 pad_0x0[0x10];
    UnkBillboardGroup_l729654* group;  // 0x10
    u8 pad_0x18[0x8];
    u32 slot;  // 0x20
    u8 pad_0x24[0x8];
    f32 offset_x;  // 0x2c
    f32 offset_y;  // 0x30
    f32 offset_z;  // 0x34
};

struct UnkBillboardGroup_l729654 {
    u8 pad_0x0[0x20];
    u32 id;  // 0x20
    u8 pad_0x24[0x94];
    base::global::CRntVector<UnkBillboard_l729654*> billboards;  // 0xb8
    u32 pending;  // 0xe0

    // Billboard i, or null past the end.
    UnkBillboard_l729654* Get(u32 i) { return i < billboards.count ? billboards.data[i] : nullptr; }
};
static_assert(__builtin_offsetof(UnkBillboardGroup_l729654, pending) == 0xe0, "UnkBillboardGroup_l729654 layout");

struct UnkBillboardOwner_l729654 {
    u8 pad_0x0[0x2a0];
    base::reflection::ReflectedObject* collision;  // 0x2a0
};

struct UnkBillboardComponent_l729654 {
    u8 pad_0x0[0x30];
    UnkBillboardOwner_l729654* owner;  // 0x30
};

// The owner's collision component, or null.
static inline UnkBillboardCollision_b66a4* Collision(UnkBillboardComponent_l729654* self) {
    base::reflection::ReflectedObject* object = self->owner->collision;
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100723914()))
        object = nullptr;
    return reinterpret_cast<UnkBillboardCollision_b66a4*>(object);
}

s32 fn_7100729654(UnkSwarmGroups_ovb6* groups, UnkSwarmGroup_ovb6* source, UnkSwarmGroup_ovb6* target) {
    auto* self = reinterpret_cast<UnkBillboardComponent_l729654*>(groups);
    auto* from = reinterpret_cast<UnkBillboardGroup_l729654*>(source);
    auto* into = reinterpret_cast<UnkBillboardGroup_l729654*>(target);
    u32 wanted = from->pending;
    u32 count = from->billboards.count;
    if (wanted == 0 || count == 0)
        return 0;

    UnkBillboardCollision_b66a4* collision = Collision(self);
    u32 moved = 0;
    for (s32 i = count - 1; moved < wanted && i >= 0; --i) {
        UnkBillboard_l729654* billboard = from->Get(i);
        if (fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(billboard))) {
            if (collision)
                CBillboardCollisionComponent_MoveMappedKeyCountToId(
                    collision, reinterpret_cast<UnkBillboardKey_b66a4*>(billboard), into->id);
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(billboard));
            UnkVec3Result origin = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(into));
            f32 offset_x = pos.x - origin.x;
            f32 offset_y = pos.y - origin.y;
            f32 offset_z = pos.z - origin.z;
            billboard->slot = into->billboards.count;
            into->billboards.PushBack(billboard);
            from->billboards.Remove(billboard);
            billboard->offset_x = offset_x;
            billboard->offset_y = offset_y;
            billboard->offset_z = offset_z;
            billboard->group = into;
            ++moved;
        }
    }
    from->pending = wanted - moved;
    into->pending += moved;
    return moved;
}
