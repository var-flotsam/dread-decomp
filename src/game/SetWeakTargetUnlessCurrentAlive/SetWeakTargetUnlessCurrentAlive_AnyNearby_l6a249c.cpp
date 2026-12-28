// Unit 1038 (tools/tu_map.py): fn_71006a249c says whether any entity in the list at +0x270, other than the
// target itself, lies within twice the target's radius plus 20, optionally leaving out those that face away from it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "types.h"

struct UnkActor;

struct UnkFacing_l6a249c {
    u8 pad_0x0[0x10c];
    f32 dir_x;  // 0x10c
    f32 dir_y;  // 0x110
    f32 dir_z;  // 0x114
};

struct UnkEntity_l6a249c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    UnkFacing_l6a249c* facing;  // 0x1f0
    u8 pad_0x1f8[0x37c - 0x1f8];
    f32 radius;  // 0x37c
};

struct UnkHandle_l6a249c : base::RefCounted {
    UnkEntity_l6a249c* entity;  // 0x10
};

struct UnkNode_l6a249c {
    UnkHandle_l6a249c* handle;
    UnkNode_l6a249c* next;
};

struct UnkSelf_l6a249c {
    u8 pad_0x0[0x270];
    UnkNode_l6a249c* nodes;  // 0x270
};

// Holds a count on a handle for as long as it lives.
struct UnkHandleRef_l6a249c {
    UnkHandle_l6a249c* ptr;
    explicit UnkHandleRef_l6a249c(UnkHandle_l6a249c* p) : ptr(p) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkHandleRef_l6a249c() {
        if (ptr && --ptr->ref_count == 0)
            ptr->Delete();
    }
};

struct UnkVec3_l6a249c {
    f32 x, y, z;
};

inline UnkVec3_l6a249c operator-(const UnkVec3_l6a249c& a, const UnkVec3_l6a249c& b) {
    UnkVec3_l6a249c r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

inline UnkVec3_l6a249c Pos(const UnkEntity_l6a249c* entity) {
    UnkVec3_l6a249c p;
    p.x = entity->x;
    p.y = entity->y;
    p.z = entity->z;
    return p;
}

// Whether an entity near the target was found so far.
struct UnkNearby_l6a249c {
    bool found;
};

// Marks an entity within the range; one that faces away from the target doesn't count when in_front is set.
inline UnkNearby_l6a249c CheckNearby_l6a249c(UnkNearby_l6a249c nearby, const UnkEntity_l6a249c* entity,
                                              const UnkEntity_l6a249c* target, f32 range_sq, bool in_front) {
    UnkVec3_l6a249c d = Pos(entity) - Pos(target);
    if (d.x * d.x + d.y * d.y + d.z * d.z < range_sq)
        nearby.found = true;
    if (nearby.found && in_front) {
        if (const UnkFacing_l6a249c* facing = entity->facing) {
            bool facing_away = d.x * facing->dir_x + d.y * facing->dir_y + d.z * facing->dir_z > 0.001f;
            if (facing_away)
                nearby.found = false;
        }
    }
    return nearby;
}

bool fn_71006a249c(void* list, UnkActor* actor, bool in_front) {
    UnkSelf_l6a249c* self = static_cast<UnkSelf_l6a249c*>(list);
    UnkEntity_l6a249c* target = reinterpret_cast<UnkEntity_l6a249c*>(actor);
    if (!target)
        return false;
    UnkNearby_l6a249c nearby = {false};
    f32 range = target->radius + target->radius + 20.0f;
    f32 range_sq = range * range;
    for (UnkNode_l6a249c* node = self->nodes; node; node = node->next) {
        UnkHandleRef_l6a249c ref(node->handle);
        UnkEntity_l6a249c* entity = ref.ptr ? ref.ptr->entity : nullptr;
        if (entity && entity != target) {
            nearby = CheckNearby_l6a249c(nearby, entity, target, range_sq, in_front);
            if (nearby.found)
                break;
        }
    }
    return nearby.found;
}
