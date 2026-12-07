// CGrabComponent unit: sends the grabbed actor's grab event with the unit direction from the
// owner to the other side of the grab. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec.h"
#include "types.h"

// A weak reference: the object sits at +0x10.
template <class T>
struct UnkGrabRef {
    u8 pad_0x0[0x10];
    T* object;
};

struct UnkGrabTarget : base::reflection::ReflectedObject {
    u8 pad_0x8[0x80];
    base::global::CStrId event_id;  // 0x88
};
static_assert(__builtin_offsetof(UnkGrabTarget, event_id) == 0x88, "");

struct UnkGrabEntity {
    u8 pad_0x0[0x44];
    f32 pos_x;  // 0x44
    u8 pad_0x48[0xc];
    f32 pos_y;  // 0x54
    u8 pad_0x58[0xc];
    f32 pos_z;  // 0x64
    u8 pad_0x68[0x1f8];
    UnkGrabRef<UnkGrabTarget>* grab_target;  // 0x260
};
static_assert(__builtin_offsetof(UnkGrabEntity, grab_target) == 0x260, "");

struct UnkGrabDir {
    f32 x, y, z;
};

struct UnkGrabComponent {
    u8 pad_0x0[0x30];
    UnkGrabEntity* owner;  // 0x30
    u8 pad_0x38[0x90];
    UnkGrabRef<UnkGrabEntity>* first;   // 0xc8
    UnkGrabRef<UnkGrabEntity>* second;  // 0xd0

    // The side of the grab that is not the owner.
    UnkGrabRef<UnkGrabEntity>** Other() {
        UnkGrabEntity* entity = second ? second->object : nullptr;
        return entity == owner ? &first : &second;
    }
};
static_assert(__builtin_offsetof(UnkGrabComponent, first) == 0xc8, "");

template <class T>
static inline bool IsSet(UnkGrabRef<T>* ref) {
    return ref && ref->object;
}

void fn_710113f01c(UnkGrabComponent* self, s32 state) {
    if (state == 2)
        return;
    if (!IsSet(self->first) && !IsSet(self->second))
        return;
    if (!IsSet(*self->Other()))
        return;
    UnkGrabRef<UnkGrabTarget>* ref = (*self->Other())->object->grab_target;
    if (!ref)
        return;
    UnkGrabTarget* target = ref->object;
    if (!target)
        return;
    if (!fn_710009d50c(target->refl_GetDynamicClass(), fn_7100790104()))
        return;
    if (target->event_id.data == &g_string_pool->empty)
        return;

    UnkGrabEntity* owner = self->owner;
    UnkGrabEntity* other = (*self->Other())->object;
    f32 dx = other->pos_x - owner->pos_x;
    f32 dy = other->pos_y - owner->pos_y;
    f32 dz = other->pos_z - owner->pos_z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    UnkGrabDir dir;
    dir.x = dx * inv;
    dir.y = inv * dy;
    dir.z = inv * dz;
    fn_7100e038b0(g_unk_7101d47310, &target->event_id, reinterpret_cast<UnkVec*>(&dir), 0);
}
