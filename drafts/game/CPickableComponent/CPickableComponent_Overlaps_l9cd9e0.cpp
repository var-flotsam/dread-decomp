// Unit 1492 (CPickableComponent): whether an actor can pick this up: the filter and the virtual check pass,
// the two boxes touch and one of the actor's colliders of a given id overlaps ours in 2D.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/CCollisionComponent.h"
#include "game/UnkEntityBox.h"
#include "game/UnkStruct_71008651c8_Entry.h"
#include "game/UnkTU2523.h"
#include "types.h"

struct UnkPickerActor_l9cd9e0 {
    u8 pad_0x0[0x2a0];
    UnkStruct_71008651c8* colliders;
};

struct UnkPickable_l9cd9e0;
using UnkPickFilter_l9cd9e0 = bool (*)(void* context, UnkPickerActor_l9cd9e0* actor);

struct UnkPickable_l9cd9e0 {
    void** vtable;
    u8 pad_0x8[0x28];
    const UnkEntityBounds* owner;
    u8 pad_0x38[0x38];
    void* filter_context;
    UnkPickFilter_l9cd9e0 filter;

    bool CanBePickedBy(UnkPickerActor_l9cd9e0* actor) {
        return reinterpret_cast<bool (*)(UnkPickable_l9cd9e0*, UnkPickerActor_l9cd9e0*)>(vtable[0x178 / 8])(
            this, actor);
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

static inline bool BoxesTouch(const UnkEntityBox& a, const UnkEntityBox& b) {
    if (a.max.x < b.min.x || a.min.x > b.max.x || a.max.y < b.min.y || a.min.y > b.max.y ||
        a.max.z < b.min.z || a.min.z > b.max.z)
        return false;
    return true;
}

// Whether one of the colliders, its bounds brought up to date first, overlaps `box` in 2D.
static inline bool AnyColliderOverlaps(const UnkOut_71008651c8& colliders, const UnkEntityBox& box) {
    for (UnkStruct_71008651c8_Entry **it = colliders.data, **end = colliders.data + colliders.count; it != end;
         ++it) {
        UnkColliderShape_l9cd9e0* shape = static_cast<UnkColliderShape_l9cd9e0*>((*it)->field_0x28);
        if (shape->dirty)
            shape->Update();
        if (box.max.x >= shape->min_x && box.min.x <= shape->max_x && box.max.y >= shape->min_y &&
            box.min.y <= shape->max_y)
            return true;
    }
    return false;
}

bool fn_71009cd9e0(UnkPickable_l9cd9e0* self, UnkPickerActor_l9cd9e0* actor) {
    if (UnkPickFilter_l9cd9e0 filter = self->filter) {
        if (!filter(self->filter_context, actor))
            return false;
    }
    if (!self->CanBePickedBy(actor))
        return false;

    s32 overlaps = 0;
    UnkEntityBox mine = fn_7100d7bc70(self->owner);
    if (BoxesTouch(mine, fn_7100d7bc70(reinterpret_cast<const UnkEntityBounds*>(actor)))) {
        UnkOut_71008651c8 found(0xf);
        CCollisionComponent_CollectRecordsBySecondaryId(
            actor->colliders,
            reinterpret_cast<void* const*>(&GameManagerIdTable().field_0x978),
            &found);
        overlaps = AnyColliderOverlaps(found, mine);
        found.Free();
    }
    return overlaps;
}
