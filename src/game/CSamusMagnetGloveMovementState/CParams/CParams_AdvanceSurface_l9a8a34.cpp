// In the CSamusMagnetGloveMovementState::CParams unit: moves the pending magnet surface (+0x208) into the current
// one (+0x1c0) and clears the pending one by assigning it a fresh surface.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU365.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

// A UnkSegment2D without its last word.
struct UnkSurfaceSegment_l9a8a34 {
    f32 start_x = 0.0f;
    f32 start_y = 0.0f;
    f32 direction_x = 0.0f;
    f32 direction_y = 0.0f;
    f32 length = -1.0f;

    void Assign(const UnkSurfaceSegment_l9a8a34* other) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(other));
    }
};

// Drops a counted reference.
static inline void Drop(UnkRefObject* object) {
    if (object) {
        if (--object->ref_count == 0)
            object->vf_0x10();
    }
}

// The two counted references of a surface, each assigned by its own function.
struct UnkSurfaceEntity_l9a8a34 {
    UnkRefObject* ptr;

    UnkSurfaceEntity_l9a8a34() : ptr(nullptr) {}
    ~UnkSurfaceEntity_l9a8a34() { Drop(ptr); }
    void Assign(const UnkSurfaceEntity_l9a8a34* other) {
        fn_710031d208(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(other));
    }
};

struct UnkSurfaceCollider_l9a8a34 {
    UnkRefObject* ptr;

    UnkSurfaceCollider_l9a8a34() : ptr(nullptr) {}
    ~UnkSurfaceCollider_l9a8a34() { Drop(ptr); }
    void Assign(const UnkSurfaceCollider_l9a8a34* other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(other));
    }
};

// A magnet surface: the edge, and what it belongs to.
struct UnkSurface_l9a8a34 {
    s32 kind = 0;
    Vector3 normal = Vector3(0.0f, 0.0f, 0.0f);           // 0x4
    UnkSurfaceSegment_l9a8a34 segment;                    // 0x10
    u32 edge = 0;                                         // 0x24
    UnkSurfaceEntity_l9a8a34 entity;                      // 0x28
    UnkSurfaceCollider_l9a8a34 collider;                  // 0x30
    Vector3 entity_position = Vector3(0.0f, 0.0f, 0.0f);  // 0x38

    UnkSurface_l9a8a34& operator=(const UnkSurface_l9a8a34& other) {
        kind = other.kind;
        normal = other.normal;
        segment.Assign(&other.segment);
        edge = other.edge;
        entity.Assign(&other.entity);
        collider.Assign(&other.collider);
        entity_position = other.entity_position;
        return *this;
    }
};
static_assert(sizeof(UnkSurface_l9a8a34) == 0x48, "layout");

struct UnkGloveState_l9a8a34 {
    u8 pad_0x0[0x1c0];
    UnkSurface_l9a8a34 current;  // 0x1c0
    UnkSurface_l9a8a34 pending;  // 0x208
};
static_assert(__builtin_offsetof(UnkGloveState_l9a8a34, pending) == 0x208, "layout");

void fn_71009a8a34(UnkGloveState_l9a8a34* self) {
    self->current = self->pending;
    self->pending = UnkSurface_l9a8a34{};
}
