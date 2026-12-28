// CGrabComponent unit: sends the grabbed actor's grab event with the unit direction from the
// owner to the other side of the grab.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec.h"
#include "types.h"

// A weak reference to an object, which the shared block it points to holds at +0x10.
template <class T>
struct UnkGrabHandle {
    struct Block {
        u8 pad_0x0[0x10];
        T* object;
    };
    Block* block;

    T* Get() const { return block ? block->object : nullptr; }
};

// Whether a reference's block still points at an object.
template <class Block>
static inline bool IsLive(const Block* block) {
    return block && block->object;
}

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
    UnkGrabHandle<UnkGrabTarget> grab_target;  // 0x260

    base::math::CVector3D Position() const { return {pos_x, pos_y, pos_z}; }
};
static_assert(__builtin_offsetof(UnkGrabEntity, grab_target) == 0x260, "");

struct UnkGrabComponent {
    u8 pad_0x0[0x30];
    UnkGrabEntity* owner;  // 0x30
    u8 pad_0x38[0x90];
    UnkGrabHandle<UnkGrabEntity> first;   // 0xc8
    UnkGrabHandle<UnkGrabEntity> second;  // 0xd0

    // The side of the grab that is not the given entity.
    UnkGrabHandle<UnkGrabEntity>& OtherThan(UnkGrabEntity* entity) {
        return second.Get() == entity ? first : second;
    }
};
static_assert(__builtin_offsetof(UnkGrabComponent, first) == 0xc8, "");

void fn_710113f01c(UnkGrabComponent* self, s32 state) {
    if (state == 2)
        return;
    if (!IsLive(self->first.block) && !IsLive(self->second.block))
        return;
    if (!IsLive(self->OtherThan(self->owner).block))
        return;
    UnkGrabTarget* target = self->OtherThan(self->owner).block->object->grab_target.Get();
    if (!target)
        return;
    if (!fn_710009d50c(target->refl_GetDynamicClass(), fn_7100790104()))
        return;
    if (target->event_id.data == &g_string_pool->empty)
        return;

    UnkGrabEntity* owner = self->owner;
    UnkGrabEntity* other = self->OtherThan(owner).block->object;
    base::math::CVector3D direction = other->Position() - owner->Position();
    f32 inverse = InvLengthEps(direction);
    direction.x = direction.x * inverse;
    direction.y = inverse * direction.y;
    direction.z = inverse * direction.z;
    fn_7100e038b0(g_unk_7101d47310, &target->event_id, reinterpret_cast<UnkVec*>(&direction), 0);
}
