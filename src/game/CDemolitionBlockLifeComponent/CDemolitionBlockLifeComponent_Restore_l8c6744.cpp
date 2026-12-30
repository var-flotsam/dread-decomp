// CDemolitionBlockLifeComponent unit (tools/tu_map.py unit 1374): restores the intact block: hides the model
// parts and turns off the colliders whose names contain "_DEBRIS" (shows and turns on the rest), finds the
// model's tracked node and resets it, then notifies the blackboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkBoneConstantSlots.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelUpdater_ovb0032.h"
#include "game/UnkSlotRecord252.h"
#include "game/UnkTU218.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::math::CVector4D;

struct UnkPowerBombCollider_ovb0127;
struct UnkPowerBombColliders_ovb0127;

struct UnkDemolitionPart {
    StringPoolEntry* name;
};

struct UnkPowerBombPartList_ovb0127;
struct UnkPowerBombPart_ovb0127;

// The model's named parts (fn_71001c1440 counts them, fn_71001c1450 returns one).
static inline u32 PartCount(UnkModelSlots_ovb0032* slots) {
    return fn_71001c1440(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(slots));
}
static inline UnkDemolitionPart* PartAt(UnkModelSlots_ovb0032* slots, u32 index) {
    return reinterpret_cast<UnkDemolitionPart*>(
        fn_71001c1450(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(slots), index));
}

struct UnkDemolitionCollider {
    u8 pad_0x0[0x20];
    StringPoolEntry* name;  // 0x20
};

struct UnkDemolitionOwner {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* colliders;  // 0x2a0
};

struct UnkDemolitionBlockLife {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkDemolitionOwner* owner;  // 0x30
    u8 pad_0x38[0x360 - 0x38];
    UnkSlotRecord252* node;  // 0x360

    void vf_0x140(CBlackboard* blackboard) {
        reinterpret_cast<void (*)(UnkDemolitionBlockLife*, CBlackboard*)>(vtable[0x140 / 8])(this, blackboard);
    }
};

static inline UnkSlotRecord252* NodeAt(UnkModel_ovb0032* data, u32 index) {
    auto* slots = reinterpret_cast<UnkBoneConstantSlots*>(data->slots->parts);
    return reinterpret_cast<UnkSlotRecord252*>(slots->nodes[index]);
}

static inline UnkModelUpdater_ovb0032* ModelOf(UnkDemolitionOwner* owner) {
    return reinterpret_cast<UnkModelUpdater_ovb0032*>(fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(owner)));
}

// Whether the name contains `str` (an empty name doesn't); reading it counts a use of the string.
static inline bool NameHas(StringPoolEntry* const& name, const char* str) {
    ++name->reads;
    if (name == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name->String(), str);
}

void CDemolitionBlockLifeComponent_SetupDebrisPartsAndColliders(UnkDemolitionBlockLife* self) {
    if (UnkModelUpdater_ovb0032* model = ModelOf(self->owner)) {
        if (UnkModel_ovb0032* data = model->model) {
            for (u32 i = 0; i < PartCount(data->slots); ++i) {
                UnkDemolitionPart* part = PartAt(data->slots, i);
                if (NameHas(part->name, "_DEBRIS")) {
                    u64 key = part->name->Key();
                    fn_7101172780(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                } else {
                    u64 key = part->name->Key();
                    fn_7101172764(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                }
            }
        }
    }
    if (UnkCollisionContainer* colliders = self->owner->colliders) {
        for (u32 i = 0; i < colliders->records.count; ++i) {
            auto* collider = reinterpret_cast<UnkDemolitionCollider*>(fn_710086420c(reinterpret_cast<UnkPowerBombColliders_ovb0127*>(colliders), i));
            StringPoolEntry* const& name = collider->name;
            ++name->reads;
            bool enabled;
            if (name != &g_string_pool->empty && CRntString_Contains(&name->String(), "_DEBRIS"))
                enabled = false;
            else
                enabled = true;
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), enabled);
        }
    }
    UnkModel_ovb0032* data = nullptr;
    if (UnkDemolitionOwner* owner = self->owner) {
        if (UnkModelUpdater_ovb0032* model = ModelOf(owner))
            data = model->model;
    }
    u32 index = 0;
    u64 key = 0x8bbd1bb96cba5b00;
    if (fn_7100199d88(data->slots->parts, &key, &index)) {
        UnkSlotRecord252* node = data ? NodeAt(data, index) : nullptr;
        self->node = node;
        if (node) {
            f32 x = node->field_0x240[0].x;
            f32 z = node->field_0x240[0].z;
            f32 w = node->field_0x240[0].w;
            CVector4D value = {x, 0.0f, z, w};
            Assign(node->field_0x240[0], value);
            if (UnkColorTarget252* target = node->field_0x2e0[0])
                *target->color = value;
        }
    }
    self->vf_0x140(&g_unk_7101d47310->field_0x968);
}
