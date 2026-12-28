// Unit 221 (the billboard's drawable): copies every entry's source matrices into its 3x4 slots, moved by
// the drawable's offset when flag bit 2 is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkBillboardDrawable.h"
#include "game/UnkTU221.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

// CLEANUP(steering): fixed-store: each 3x4 matrix copied as one 48-byte block
void fn_710019b304(UnkBillboardDrawable* self) {
    if (self->count == 0)
        return;
    if (!(self->flags & 4)) {
        for (u64 i = 0; i < self->count; ++i) {
            UnkBillboardDrawableEntry& entry = self->entries[i];
            u64 part = 0;
            for (u32 slot = 0; part < entry.count; ++part, slot += 12)
                __builtin_memcpy(&entry.matrices[slot], entry.sources[part], 12 * sizeof(f32));
        }
    } else {
        for (u64 i = 0; i < self->count; ++i) {
            UnkBillboardDrawableEntry& entry = self->entries[i];
            u32 slot = 0;
            for (u64 part = 0; part < entry.count; ++part, slot += 12) {
                base::math::Matrix44 local;
                base::math::CopyMatrix(&local, *entry.sources[part]);
                base::math::Vector3 d = TransformDirectionByMatrix3x3(local, self->offset);
                f32 dx = d.x, dy = d.y, dz = d.z;
                local.m[3] = dx + local.m[3];
                local.m[7] = dy + local.m[7];
                local.m[11] = dz + local.m[11];
                __builtin_memcpy(&entry.matrices[slot], &local, 12 * sizeof(f32));
            }
        }
    }
}
