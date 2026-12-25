// Unit 2566 (minimap manager): refreshes the map for the shown area, or centres it on the player's
// record when no area is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMapMenuController_ovb0203;
struct UnkMinimapManager_e9336c;

struct UnkMinimapSelf_le96824;
void fn_7100e96824(UnkMinimapSelf_le96824* self, bool add, CStrId* key);
void fn_7100e9336c(UnkMinimapManager_e9336c* self);
void fn_7100e9867c(void* world, const CStrId& area);
void fn_7100b44e88(UnkMapMenuController_ovb0203* self, bool keep);
extern u8 g_unk_71729cdb08[] __attribute__((visibility("hidden")));

struct UnkMinimapKey_le9b1f8 {
    u8 pad_0x0[0x30];
    u32 hashA;  // 0x30
    u32 hashB;  // 0x34
};

// The record kept for one map.
struct UnkMinimapRecord_le9b1f8 {
    UnkMinimapKey_le9b1f8* key;
    u32 loaded;  // 0x8
    u8 part[0x10];
    UnkMinimapRect bounds;  // 0x1c
    u8 pad_0x2c[0x15f8 - 0x2c];
    UnkMinimapRecord_le9b1f8* next;  // 0x15f8
};
static_assert(__builtin_offsetof(UnkMinimapRecord_le9b1f8, next) == 0x15f8, "");

struct UnkMinimapMenuRef_le9b1f8 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkMinimapCamera_le9b1f8 {
    u8 pad_0x0[0x20];
    u8 node[0x20];  // 0x20: an UnkXformNode
};

struct UnkMinimapManager_le9b1f8 {
    u8 pad_0x0[0xbc];
    u32 zoomLevel;  // 0xbc
    u8 pad_0xc0[0xd63d30 - 0xc0];
    UnkMinimapRect view;  // 0xd63d30
    u8 pad_0xd63d40[0x10];
    CVector2D offset;  // 0xd63d50
    u8 pad_0xd63d58[0xd63e40 - 0xd63d58];
    u8 timer[0x100];                 // 0xd63e40
    UnkMinimapMenuRef_le9b1f8* menu;  // 0xd63f40
    UnkMinimapCamera_le9b1f8* camera;  // 0xd63f48
    u8 pad_0xd63f50[0xd64210 - 0xd63f50];
    u8 records[0xc];  // 0xd64210
    u32 bucketCount;  // 0xd6421c
    u8 pad_0xd64220[0xd64748 - 0xd64220];
    CVector2D areaCenter;  // 0xd64748
    u32 areaZoomLevel;     // 0xd64750
    CStrId area;           // 0xd64758
};
static_assert(__builtin_offsetof(UnkMinimapManager_le9b1f8, camera) == 0xd63f48, "");
static_assert(__builtin_offsetof(UnkMinimapManager_le9b1f8, bucketCount) == 0xd6421c, "");
static_assert(__builtin_offsetof(UnkMinimapManager_le9b1f8, area) == 0xd64758, "");

void fn_7100e9b1f8(void* target, bool value) {
    UnkMinimapManager_le9b1f8* self = static_cast<UnkMinimapManager_le9b1f8*>(target);
    UnkMinimapOwner* owner = static_cast<UnkMinimapOwner*>(target);
    fn_7100e96824(static_cast<UnkMinimapSelf_le96824*>(target), true, reinterpret_cast<CStrId*>(g_unk_71729cdb08));
    if (value) {
        fn_7100e9748c(reinterpret_cast<UnkMinimapOwner_le9748c*>(owner));
        fn_7100e9336c(static_cast<UnkMinimapManager_e9336c*>(target));
    }
    if (self->area.data != &g_string_pool->empty) {
        fn_7100e9867c(target, self->area);
        fn_7100e9405c(static_cast<UnkMinimapOwner_le9405c*>(target),&self->areaCenter);
    } else {
        UnkGameManagerIdTable& table = GameManagerIdTable();
        UnkMinimapKey_le9b1f8* key = reinterpret_cast<UnkMinimapKey_le9b1f8*>(table.field_0x1f00.data);
        u32 bucket = (key->hashA ^ key->hashB) % self->bucketCount;
        UnkMinimapRecord_le9b1f8* record = *reinterpret_cast<UnkMinimapRecord_le9b1f8**>(
            fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(self->records), bucket));
        while (record->key != reinterpret_cast<UnkMinimapKey_le9b1f8*>(table.field_0x1f00.data))
            record = record->next;
        if (record->loaded == 0) {
            fn_7100eb7680(record->part);
            record->loaded = 1;
        }
        f32 sumX = record->bounds.min_x + record->bounds.max_x;
        f32 sumY = record->bounds.min_y + record->bounds.max_y;
        f32 centerX = sumX * 0.5f;
        f32 centerY = sumY * 0.5f;
        CVector2D eye;
        {
            base::math::Vector3 position = fn_7100206154(reinterpret_cast<UnkXformNode*>(self->camera->node));
            fn_710007b430(&eye, reinterpret_cast<const CVector3D*>(&position));
        }
        f32 eyeX = eye.x - self->offset.x;
        f32 eyeY = eye.y - self->offset.y;
        {
            CVector2D scroll = {centerX - eyeX, centerY - eyeY};
            fn_7100e9405c(static_cast<UnkMinimapOwner_le9405c*>(target),&scroll);
        }
        fn_7100e90e6c(owner);
        UnkMinimapRect view = fn_7100e948b4(owner, fn_710002fb70(self->timer));
        self->view = view;
    }
    self->zoomLevel = self->areaZoomLevel;
    if (self->menu && self->menu->target) {
        fn_7100b44e88(reinterpret_cast<UnkMapMenuController_ovb0203*>(self->menu->target), value);
        fn_71011b6bbc(g_unk_717271e8f8, self->menu ? self->menu->target : nullptr, false);
    }
}
