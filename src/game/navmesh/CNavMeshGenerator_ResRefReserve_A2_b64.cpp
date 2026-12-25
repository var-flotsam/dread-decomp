// navmesh::CNavMeshGenerator's unit: a copy of the resource-reference array Reserve in
// src/game/CAnimationComponent/CAnimationComponent_b52.cpp (fn_710117c2e4): grows the array to
// `capacity` elements, moving each counted reference and releasing the old one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/navmesh/UnkNavResRef_b64a2.h"
#include "types.h"

void fn_71002a790c(base::global::CRntVector<UnkNavResRef_b64a2>* self, u32 capacity) {
    if (self->capacity < capacity) {
        auto* p = static_cast<UnkNavResRef_b64a2*>(
            self->allocator->Allocate((u64)capacity * sizeof(UnkNavResRef_b64a2), 8, self->flags));
        if (self->data) {
            UnkNavResRef_b64a2* src = self->data;
            UnkNavResRef_b64a2* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                new (dst) UnkNavResRef_b64a2(static_cast<UnkNavResRef_b64a2&&>(*src));
                src->~UnkNavResRef_b64a2();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = capacity;
    }
}
