// CDrop's unit: places a drop at an actor (its position, a model node's or an offset's shift, the drop
// component's offset) and hands it to the dropped-item manager. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDrop.h"
#include "game/CDropLayout.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkDropEntity_b0105;
void* fn_71007c01a0(void*, UnkDropEntity_b0105* entity);
f32 CDrop_GetEasyModeScaledAmount(CDrop* self);

// The drop's owner and callback, handed over together.
struct UnkDropCallback_l7bfc24 {
    void* owner;
    void (*callback)(UnkDroppedItemManager* owner, UnkDroppedItem_e2f9a4* item, void* arg, bool flag);
};

void fn_7100e2dad4(void* manager, const CStrId* item, const Vector3* pos, void* arg,
                   const UnkDropCallback_l7bfc24& callback, UnkDropTable* table, f32 g, f32 h, f32 a, f32 b, f32 amount,
                   f32 c, void* linked,
                   const Vector3* velocity, bool e, bool f, bool k,
                   u8 mode, bool flag_0x4e8, u32 field_0x498, void* i, void* j, bool l,
                   base::core::CAssetLink* model_a, base::core::CAssetLink* model_b,
                   base::core::CAssetLink* model_c);

struct UnkDropRecord_l7bfc24 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkDropComponentView_l7bfc24 {
    u8 pad_0x0[0x5c];
    Vector3 offset;  // 0x5c
};

static inline void* DroppedItemManager() {
    void* instance = g_unk_71726eb3e8;
    if (!instance) {
        instance = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(instance);
        g_unk_71726eb3e8 = instance;
    }
    return instance;
}

void fn_71007bfc24(CDrop* self, UnkActor* actor, void* arg, const CStrId* node_name, const Vector3* offset,
                   const Vector3* velocity, bool e, bool f, f32 g, f32 h, void* i, void* j, bool k, bool l) {
    UnkDropCallback_l7bfc24 callback;
    Vector3 pos = *reinterpret_cast<const Vector3*>(fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(actor)));
    Vector3 angle = reinterpret_cast<Transform*>(actor->field_0x38)->GetAngle();
    if (UnkActor* target = fn_7100d7c990(actor))
        pos.z = target->field_0x64;

    if (node_name->data != &g_string_pool->empty) {
        UnkEntity* shape = static_cast<UnkEntity*>(actor->field_0x228);
        if (shape) {
            base::math::Matrix44 m = {};
            m.m[15] = 1.0f;
            m.m[10] = 1.0f;
            m.m[5] = 1.0f;
            m.m[0] = 1.0f;
            bool found;
            {
                u64 key = node_name->data->Key();
                found = fn_71011735e8(shape, &key, &m, 0);
            }
            if (found) {
                pos = TransformPointByMatrixWithPerspectiveDivide(
                    reinterpret_cast<const UnkMat4f*>(&m), reinterpret_cast<const Vector3*>(&self->field_0x478));
                angle = fn_7100076acc(reinterpret_cast<const Transform*>(&m));
                Vector3 moved = fn_710007a450(const_cast<Vector3*>(offset), &angle);
                pos.x = moved.x + pos.x;
                pos.y = moved.y + pos.y;
                pos.z = moved.z + pos.z;
            }
        }
    } else {
        pos.x = offset->x + pos.x;
        pos.y = offset->y + pos.y;
        pos.z = offset->z + pos.z;
    }
    pos.x = velocity->x + pos.x;
    pos.y = velocity->y + pos.y;
    pos.z = velocity->z + pos.z;

    if (auto* record = reinterpret_cast<UnkDropRecord_l7bfc24*>(fn_71004dad10(actor))) {
        ReflectedObject* component = record->component;
        bool is_drop = fn_710009d50c(component->refl_GetDynamicClass(), fn_71007be344());
        Vector3 shift = reinterpret_cast<UnkDropComponentView_l7bfc24*>(is_drop ? component : nullptr)->offset;
        Vector3 moved = fn_710007a450(&shift, &angle);
        pos.x = pos.x + moved.x;
        pos.y = pos.y + moved.y;
        pos.z = pos.z + moved.z;
    }

    void* manager = DroppedItemManager();
    callback.owner = self->owner;
    callback.callback = self->callback;
    fn_7100e2dad4(manager, &self->item, &pos, arg,
                  callback, &self->table,
                  g, h, __builtin_bit_cast(f32, self->field_0x490), __builtin_bit_cast(f32, self->field_0x494),
                  CDrop_GetEasyModeScaledAmount(self), __builtin_bit_cast(f32, self->field_0x48c),
                  fn_71007c01a0(self, reinterpret_cast<UnkDropEntity_b0105*>(actor)), velocity, e, f, k,
                  self->mode | (self->field_0x49c_2 << 2), self->field_0x4e8, self->field_0x498, i, j, l,
                  &self->field_0x4a0, &self->field_0x4b8, &self->field_0x4d0);
    reinterpret_cast<void (*)(CDrop*, UnkActor*, void*)>(self->vtable[0x30 / 8])(self, actor, nullptr);
}
