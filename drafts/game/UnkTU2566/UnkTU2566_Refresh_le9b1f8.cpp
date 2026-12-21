// Unit 2566 (minimap manager): refreshes the map for the shown area, or centres it on the player's
// record when no area is set. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU39.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

#define HIDDEN __attribute__((visibility("hidden")))

struct UnkMapMenuController_ovb0203;
struct UnkMapData;

void fn_7100e96824(UnkMinimapOwner* self, u32 a, void* b);
void fn_7100e9405c(UnkMinimapOwner* self, const void* v);
void fn_7100e9748c(UnkMinimapOwner* self);
void fn_7100e9336c(UnkMapData* self);
void fn_7100e9867c(void* world, const CStrId& area);
void fn_7100e90e6c(UnkMinimapOwner* self);
void fn_7100b44e88(UnkMapMenuController_ovb0203* self, bool keep);
extern u8 g_unk_71729cdb08[] HIDDEN;

struct UnkMmKey_e9b1f8 {
    u8 unk_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};

struct UnkMmNode_e9b1f8 {
    UnkMmKey_e9b1f8* key;
    u32 field_0x8;
    u8 part[0x10];
    f32 rect[4];  // 0x1c: min x, min y, max x, max y
    u8 unk_0x2c[0x15f8 - 0x2c];
    UnkMmNode_e9b1f8* next;
};
static_assert(__builtin_offsetof(UnkMmNode_e9b1f8, next) == 0x15f8, "node layout");

struct UnkMmRef_e9b1f8 {
    u8 unk_0x0[0x10];
    UnkGuiDisplayObject* target;
};

struct UnkMmOwner_e9b1f8 {
    u8 unk_0x0[0xbc];
    u32 field_0xbc;
    u8 unk_0xc0[0xd63d30 - 0xc0];
    UnkMinimapRect view;  // 0xd63d30
    u8 unk_0xd63d40[0x10];
    f32 offset[2];  // 0xd63d50
    u8 unk_0xd63d58[0xd63e40 - 0xd63d58];
    u8 timer[0x100];  // 0xd63e40
    u8 unk_0xd63f40[0xd63f40 - 0xd63f40];
    UnkMmRef_e9b1f8* ref;  // 0xd63f40
    u8 unk_0xd63f48[0x8];
    UnkXformNode* camera;  // 0xd63f50
};

struct UnkMmOwnerB_e9b1f8 {
    u8 unk_0x0[0xd63f40];
    UnkMmRef_e9b1f8* ref;      // 0xd63f40
    UnkXformNode* camera;      // 0xd63f48
    u8 unk_0xd63f50[0xd64210 - 0xd63f50];
    u8 set[0x4];               // 0xd64210
    u8 unk_0xd64214[0x8];
    u32 bucket_count;          // 0xd6421c
    u8 unk_0xd64220[0xd64748 - 0xd64220];
    f32 center_in[2];          // 0xd64748
    u32 field_0xd64750;
    u32 unk_0xd64754;
    CStrId area;               // 0xd64758
};
static_assert(__builtin_offsetof(UnkMmOwnerB_e9b1f8, area) == 0xd64758, "owner layout");
static_assert(__builtin_offsetof(UnkMmOwnerB_e9b1f8, bucket_count) == 0xd6421c, "owner layout");

void fn_7100e9b1f8(void* self_, bool flag) {
    UnkMmOwnerB_e9b1f8* self = static_cast<UnkMmOwnerB_e9b1f8*>(self_);
    UnkMinimapOwner* owner = static_cast<UnkMinimapOwner*>(self_);
    fn_7100e96824(owner, 1, g_unk_71729cdb08);
    if (flag) {
        fn_7100e9748c(owner);
        fn_7100e9336c(static_cast<UnkMapData*>(self_));
    }
    if (self->area.data != &g_string_pool->empty) {
        fn_7100e9867c(self_, self->area);
        fn_7100e9405c(owner, &self->center_in);
    } else {
        UnkGameManagerIdTable& table = GameManagerIdTable();
        UnkMmKey_e9b1f8* key = reinterpret_cast<UnkMmKey_e9b1f8*>(table.field_0x1f00.data);
        u32 bucket = (key->hash_a ^ key->hash_b) % self->bucket_count;
        UnkMmNode_e9b1f8* node =
            *reinterpret_cast<UnkMmNode_e9b1f8**>(fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(self->set), bucket));
        while (node->key != reinterpret_cast<UnkMmKey_e9b1f8*>(table.field_0x1f00.data))
            node = node->next;
        if (node->field_0x8 == 0) {
            fn_7100eb7680(node->part);
            node->field_0x8 = 1;
        }
        f32 cy = (node->rect[1] + node->rect[3]) * 0.5f;
        f32 cx = (node->rect[0] + node->rect[2]) * 0.5f;
        base::math::CVector2D v;
        {
            base::math::Vector3 eye = fn_7100206154(reinterpret_cast<UnkXformNode*>(reinterpret_cast<u8*>(self->camera) + 0x20));
            fn_710007b430(&v, reinterpret_cast<const base::math::CVector3D*>(&eye));
        }
        UnkMmOwner_e9b1f8* o = reinterpret_cast<UnkMmOwner_e9b1f8*>(self_);
        f32 dx = v.x - o->offset[0];
        f32 dy = v.y - o->offset[1];
        {
            base::math::CVector2D out = {cx - dx, cy - dy};
            fn_7100e9405c(owner, &out);
        }
        fn_7100e90e6c(owner);
        UnkMinimapRect rect = fn_7100e948b4(owner, fn_710002fb70(o->timer));
        o->view = rect;
    }
    reinterpret_cast<UnkMmOwner_e9b1f8*>(self_)->field_0xbc = self->field_0xd64750;
    if (self->ref && self->ref->target) {
        fn_7100b44e88(reinterpret_cast<UnkMapMenuController_ovb0203*>(self->ref->target), flag);
        fn_71011b6bbc(g_unk_717271e8f8, self->ref ? self->ref->target : nullptr, false);
    }
}
