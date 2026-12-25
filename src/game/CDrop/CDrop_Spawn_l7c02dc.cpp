// CDrop (tools/tu_map.py unit 1222): spawns a drop through the dropped-item manager, first moving the
// position by the velocity turned by the actor's drop component, then tells the drop it was spawned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CCoreXAIComponent.h"
#include "game/UnkDropSpawn_l7c02dc.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Vector3;

// Copied member by member (the original loads and stores each component).
struct UnkDropVec3_b44a2 {
    f32 x, y, z;
    UnkDropVec3_b44a2(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkDropVec3_b44a2(const UnkDropVec3_b44a2& o) : x(o.x), y(o.y), z(o.z) {}
};

__attribute__((visibility("hidden"))) extern const char g_unk_710164aaec[];

void fn_71007c02dc(void* a, void* b, const UnkDropVec3_b44a2* pos, const UnkDropVec3_b44a2* velocity, void* d,
                   f32 g, bool e, bool f, f32 h) {
    CDrop* self = static_cast<CDrop*>(a);
    UnkActor* actor = static_cast<UnkActor*>(b);
    UnkDropVec3_b44a2* position = const_cast<UnkDropVec3_b44a2*>(pos);
    if (auto* record = reinterpret_cast<UnkDropRecord_7c02dc*>(fn_71004dad10(actor))) {
        base::reflection::ReflectedObject* object = record->component;
        UnkDropComponent_7c02dc* component = nullptr;
        if (object && fn_710009d50c(object->refl_GetDynamicClass(), fn_71007be344()))
            component = static_cast<UnkDropComponent_7c02dc*>(object);
        Vector3 turn = component->field_0x5c;
        const Vector3 offset = fn_710007a450(&turn, reinterpret_cast<const Vector3*>(velocity));
        // The offset is copied whole, then added axis by axis.
        const Vector3 step = offset;
        for (u32 axis = 0; axis < 3; ++axis)
            (&position->x)[axis] = (&position->x)[axis] + (&step.x)[axis];
    }

    void* manager = DroppedItemManager_l7c02dc();
    const f32 low = AsFloat_l7c02dc(self->field_0x490);
    const f32 high = AsFloat_l7c02dc(self->field_0x494);
    fn_7100e2dad4(manager, &self->item, reinterpret_cast<Vector3*>(position), d, UnkDropOwner_7c02dc(*self), g, h,
                  low, high, CDrop_GetEasyModeScaledAmount(self),
                  AsFloat_l7c02dc(self->field_0x48c), &self->table,
                  fn_71007c01a0(UnkNoArg(), reinterpret_cast<UnkDropEntity_b0105*>(actor)), g_unk_710164aaec,
                  false, false, e, u8(self->mode | self->field_0x49c_2 << 2), self->field_0x4e8,
                  self->field_0x498, nullptr, &g_empty_str_id, f, &self->field_0x4a0,
                  &self->field_0x4b8, &self->field_0x4d0);

    reinterpret_cast<void (*)(CDrop*, UnkActor*, void*)>(self->vtable[0x30 / 8])(self, actor, nullptr);
}
