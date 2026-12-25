// CDrop's unit: places a drop at an actor (its position, a model node's or an offset's shift, the drop
// component's offset) and hands it to the dropped-item manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDrop.h"
#include "game/CDropLayout.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkDropSpawn_l7c02dc.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71007bfc24(CDrop* self, UnkActor* actor, void* arg, f32 g, const CStrId* node_name, f32 h,
                   const Vector3* offset, const Vector3* velocity, bool e, bool f, void* i, const CStrId* j, bool k,
                   bool l) {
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
        pos.x += offset->x;
        pos.y += offset->y;
        pos.z += offset->z;
    }
    pos.x += velocity->x;
    pos.y += velocity->y;
    pos.z += velocity->z;

    if (auto* record = reinterpret_cast<UnkDropRecord_7c02dc*>(fn_71004dad10(actor))) {
        ReflectedObject* object = record->component;
        bool isDrop = fn_710009d50c(object->refl_GetDynamicClass(), fn_71007be344());
        Vector3 turn = (isDrop ? static_cast<UnkDropComponent_7c02dc*>(object) : nullptr)->field_0x5c;
        const Vector3 moved = fn_710007a450(&turn, &angle);
        const Vector3 step = moved;
        for (u32 axis = 0; axis < 3; ++axis)
            (&pos.x)[axis] = (&pos.x)[axis] + (&step.x)[axis];
    }

    void* manager = DroppedItemManager_l7c02dc();
    const f32 low = AsFloat_l7c02dc(self->field_0x490);
    const f32 high = AsFloat_l7c02dc(self->field_0x494);
    fn_7100e2dad4(manager, &self->item, &pos, arg, UnkDropOwner_7c02dc(*self), g, h, low, high,
                  CDrop_GetEasyModeScaledAmount(self), AsFloat_l7c02dc(self->field_0x48c), &self->table,
                  fn_71007c01a0(UnkNoArg(), reinterpret_cast<UnkDropEntity_b0105*>(actor)), velocity, e, f, k,
                  u8(self->mode | self->field_0x49c_2 << 2), self->field_0x4e8, self->field_0x498, i, j, l,
                  &self->field_0x4a0, &self->field_0x4b8, &self->field_0x4d0);

    reinterpret_cast<void (*)(CDrop*, UnkActor*, void*)>(self->vtable[0x30 / 8])(self, actor, nullptr);
}
