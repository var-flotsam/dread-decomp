// Unit 1038 (tools/tu_map.py): fn_71006a249c says whether any entity in the list at +0x270, other than the
// target itself, lies within twice the target's radius plus 20, optionally only in front of its facing.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "types.h"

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

// Calls visit on the entity of every handle in the list, holding a count on the handle meanwhile, until
// visit returns false.
template <class Visit>
static inline void ForEachEntity(UnkSelf_l6a249c* self, Visit visit) {
    for (UnkNode_l6a249c* node = self->nodes; node; node = node->next) {
        if (!node->handle)
            continue;
        UnkHandleRef_l6a249c ref(node->handle);
        if (!visit(ref.ptr->entity))
            break;
    }
}

bool fn_71006a249c(UnkSelf_l6a249c* self, UnkEntity_l6a249c* target, bool in_front) {
    if (!target)
        return false;
    bool found = false;
    f32 range = target->radius + target->radius + 20.0f;
    f32 range_sq = range * range;
    ForEachEntity(self, [&](UnkEntity_l6a249c* entity) {
        if (!entity || entity == target)
            return true;
        UnkVec3_l6a249c d = Pos(entity) - Pos(target);
        if (d.x * d.x + d.y * d.y + d.z * d.z < range_sq)
            found = true;
        if (!found)
            return true;
        if (!in_front)
            return false;
        UnkFacing_l6a249c* facing = entity->facing;
        if (!facing)
            return false;
        if (d.x * facing->dir_x + d.y * facing->dir_y + d.z * facing->dir_z > 0.001f)
            found = false;
        return !found;
    });
    return found;
}
