// CBillboardComponent unit (tools/tu_map.py unit 1152): moves up to the source group's pending count
// of ready billboards (from the last one back) into another group, keeping each one where it is.
// Names and layouts are placeholders.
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

struct UnkBillboardGroup_l729654;

struct UnkBillboard_l729654 {
    u8 pad_0x0[0x10];
    UnkBillboardGroup_l729654* group;  // 0x10
    u8 pad_0x18[0x8];
    u32 group_id;  // 0x20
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

u32 fn_7100729654(UnkBillboardComponent_l729654* self, UnkBillboardGroup_l729654* from,
                  UnkBillboardGroup_l729654* to) {
    u32 wanted = from->pending;
    u32 count = from->billboards.count;
    if (wanted == 0 || count == 0)
        return 0;

    base::reflection::ReflectedObject* collision = self->owner->collision;
    if (collision)
        collision = fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914()) ? collision : nullptr;

    u32 moved = 0;
    for (s32 i = count - 1; i >= 0 && moved < wanted; --i) {
        UnkBillboard_l729654* billboard =
            (u32)i < from->billboards.count ? from->billboards.data[i] : nullptr;
        if (fn_7100744e1c(reinterpret_cast<UnkSwarmMember_ovb6*>(billboard))) {
            if (collision)
                CBillboardCollisionComponent_MoveMappedKeyCountToId(
                    reinterpret_cast<UnkBillboardCollision_b66a4*>(collision),
                    reinterpret_cast<UnkBillboardKey_b66a4*>(billboard), to->id);
            UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(billboard));
            UnkVec3Result origin = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(to));
            f32 offset_x = pos.x - origin.x;
            f32 offset_y = pos.y - origin.y;
            f32 offset_z = pos.z - origin.z;
            billboard->group_id = to->billboards.count;
            to->billboards.PushBack(billboard);
            from->billboards.Remove(billboard);
            ++moved;
            billboard->offset_x = offset_x;
            billboard->offset_y = offset_y;
            billboard->offset_z = offset_z;
            billboard->group = to;
        }
    }
    from->pending = wanted - moved;
    to->pending += moved;
    return moved;
}
