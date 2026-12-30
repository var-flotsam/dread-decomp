// CBoneToConstantComponent unit (tools/tu_map.py unit 1264): reads the named bone's transform from the owner's
// model and writes its translation into one constant slot of the selected node (or of every node).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkBoneConstantModel.h"
#include "game/UnkBoneConstantModelData.h"
#include "game/UnkBoneConstantOwner.h"
#include "game/UnkBoneConstantSlots.h"
#include "game/UnkSlotRecord252.h"
#include "game/UnkTU218.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::math::CVector4D;

struct UnkBoneToConstant {
    u8 pad_0x0[0x30];
    UnkBoneConstantOwner* owner;  // 0x30
    u8 pad_0x38[0x10];
    u64 bone;      // 0x48
    u64 nodeKey;   // 0x50, ~0 for every node
    u32 slot;      // 0x58
    u32 useA;      // 0x5c
};

static inline void SetConstant(UnkSlotRecord252* node, const UnkBoneToConstant* self, const CVector4D& value) {
    u32 slot = self->slot;
    if (self->useA == 1) {
        Assign(node->field_0x14c[slot], value);
        if (UnkColorTarget252* target = node->field_0x1f0[slot])
            *target->color = value;
    } else {
        Assign(node->field_0x240[slot], value);
        if (UnkColorTarget252* target = node->field_0x2e0[slot])
            *target->color = value;
    }
}

void CBoneToConstantComponent_ApplyBoneTranslationToMaterialConstant(UnkBoneToConstant* self) {
    UnkBoneConstantModel* model = self->owner->model;
    if (!model)
        return;
    UnkBoneConstantModelData* data = model->data;
    if (!data)
        return;
    const u64* bone = &self->bone;
    f32 m[16] = {};
    m[0] = m[5] = m[10] = m[15] = 1;
    if (!fn_71001c1694(reinterpret_cast<char*>(data->field_0x138), bone, m))
        return;
    base::math::UnkVector4D translation(m[3], m[7], m[11], 1.0f);
    if (self->nodeKey == ~0ull) {
        UnkBoneConstantSlots* slots = data->field_0x138->slots;
        u32 count = slots->count;
        for (u32 i = 0; i < count; ++i)
            SetConstant(data->Element(i), self, translation);
    } else {
        u32 index = 0;
        if (!fn_7100199d88(data->field_0x138->slots, &self->nodeKey, &index))
            return;
        SetConstant(data->Element(index), self, translation);
    }
}
