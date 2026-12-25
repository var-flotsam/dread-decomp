// CPickableComponent's unit: whether the player can pick this up: the filter and the virtual check pass, the two
// entity boxes touch and one of the player's colliders of a given id overlaps ours in 2D.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCollisionComponent.h"
#include "game/UnkEntityBox.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStruct_71008651c8_Entry.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkPickableComponent2_ovb0023;
struct UnkPickablePlayer_ovb0023;

struct UnkPickerActor_l9cd9e0 {
    u8 pad_0x0[0x2a0];
    UnkStruct_71008651c8* colliders;
};

struct UnkPickable_l9cd9e0;
using UnkPickFilter_l9cd9e0 = bool (*)(void* context, UnkPickablePlayer_ovb0023* player);

struct UnkPickable_l9cd9e0 {
    void** vtable;
    u8 pad_0x8[0x28];
    const UnkEntityBounds* owner;
    u8 pad_0x38[0x38];
    void* filter_context;
    UnkPickFilter_l9cd9e0 filter;

    bool CanBePickedBy(UnkPickablePlayer_ovb0023* player) {
        return reinterpret_cast<bool (*)(UnkPickable_l9cd9e0*, UnkPickablePlayer_ovb0023*)>(vtable[0x178 / 8])(
            this, player);
    }
};

struct UnkColliderShape_l9cd9e0 {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    u8 pad_0x50[0x10];
    bool dirty;

    void Update() { reinterpret_cast<void (*)(UnkColliderShape_l9cd9e0*)>(vtable[0x98 / 8])(this); }
};

inline bool BoxesTouch_l9cd9e0(const UnkEntityBox& a, const UnkEntityBox& b) {
    if (a.max.x < b.min.x || a.min.x > b.max.x || a.max.y < b.min.y || a.min.y > b.max.y ||
        a.max.z < b.min.z || a.min.z > b.max.z)
        return false;
    return true;
}

struct UnkFoundColliders_l9cd9e0 : UnkOut_71008651c8 {
    UnkFoundColliders_l9cd9e0() : UnkOut_71008651c8(0xf) {}
    ~UnkFoundColliders_l9cd9e0() { Free(); }
};

// Whether one of the colliders, its bounds brought up to date first, overlaps `box` in 2D.
inline bool AnyColliderOverlaps_l9cd9e0(const UnkOut_71008651c8& colliders, const UnkEntityBox& box) {
    for (UnkStruct_71008651c8_Entry* entry : colliders) {
        UnkColliderShape_l9cd9e0* shape = static_cast<UnkColliderShape_l9cd9e0*>(entry->field_0x28);
        if (shape->dirty)
            shape->Update();
        if (box.max.x >= shape->min_x && box.min.x <= shape->max_x && box.max.y >= shape->min_y &&
            box.min.y <= shape->max_y)
            return true;
    }
    return false;
}

// Whether the two boxes touch and one of the player's colliders of the id table's id overlaps ours.
static inline u32 TouchesCollider_l9cd9e0(UnkPickable_l9cd9e0* self, UnkPickablePlayer_ovb0023* player) {
    UnkEntityBox mine = fn_7100d7bc70(self->owner);
    if (!BoxesTouch_l9cd9e0(mine, fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(player))))
        return 0;
    UnkFoundColliders_l9cd9e0 found;
    CCollisionComponent_CollectRecordsBySecondaryId(
        reinterpret_cast<UnkPickerActor_l9cd9e0*>(player)->colliders,
        reinterpret_cast<void* const*>(&GameManagerIdTable().field_0x978), &found);
    return AnyColliderOverlaps_l9cd9e0(found, mine);
}

bool fn_71009cd9e0(UnkPickableComponent2_ovb0023* component, UnkPickablePlayer_ovb0023* player) {
    UnkPickable_l9cd9e0* self = reinterpret_cast<UnkPickable_l9cd9e0*>(component);
    if (self->filter && !self->filter(self->filter_context, player))
        return false;
    if (!self->CanBePickedBy(player))
        return false;
    const u32 touches = TouchesCollider_l9cd9e0(self, player);
    return touches != 0;
}
