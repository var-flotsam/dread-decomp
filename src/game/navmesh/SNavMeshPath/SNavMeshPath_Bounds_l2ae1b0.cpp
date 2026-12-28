// Unit navmesh::SNavMeshPath: the bounds of the path's inline elements (0x120-byte polymorphic, slot 3 answers a
// position), recomputed when the dirty flag is set; answers the box.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAabb.h"
#include "game/UnkVec3.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkNavElement_l2ae1b0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const UnkVec3* vf_0x18();
    u8 pad_0x8[0x118];
};

struct UnkNavMeshPath_l2ae1b0 {
    u8 pad_0x0[0x8];
    u32 count;                                // 0x8
    UnkNavElement_l2ae1b0 elements[250];      // 0xc
    bool dirty;                               // 0x1194c
    UnkAabb bounds;                           // 0x11950

    UnkNavElement_l2ae1b0* End() {
        return reinterpret_cast<UnkNavElement_l2ae1b0*>(reinterpret_cast<u64>(elements) +
                                                        count * sizeof(UnkNavElement_l2ae1b0));
    }
};
#pragma pack(pop)

static_assert(sizeof(UnkNavElement_l2ae1b0) == 0x120);
static_assert(__builtin_offsetof(UnkNavMeshPath_l2ae1b0, dirty) == 0x1194c);
static_assert(__builtin_offsetof(UnkNavMeshPath_l2ae1b0, bounds) == 0x11950);

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

UnkAabb* fn_71002ae1b0(UnkNavMeshPath_l2ae1b0* self) {
    if (self->dirty) {
        self->bounds.min = UnkVec3{3.4028235e38f, 3.4028235e38f, 3.4028235e38f};
        self->bounds.max = UnkVec3{-3.4028235e38f, -3.4028235e38f, -3.4028235e38f};
        for (UnkNavElement_l2ae1b0* p = self->elements; p != self->End(); ++p) {
            const UnkVec3* v = p->vf_0x18();
            self->bounds.min = UnkVec3{Min(self->bounds.min.x, v->x), Min(self->bounds.min.y, v->y),
                                       Min(self->bounds.min.z, v->z)};
            self->bounds.max = UnkVec3{Max(self->bounds.max.x, v->x), Max(self->bounds.max.y, v->y),
                                       Max(self->bounds.max.z, v->z)};
        }
        self->dirty = false;
    }
    return &self->bounds;
}
