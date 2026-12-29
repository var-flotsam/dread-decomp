// From unit 208 of tools/tu_map.py (0x710016b51c-0x710016e03c, no class hint): a scene object (0x58
// bytes) that keeps a matrix built from a value and an angle, and the 12-byte entries its owner's
// scene allocates for it on first use. Holds fn_710016c760 (the constructor).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "game/UnkParticleEmitter.h"
#include "game/UnkTU54.h"
#include "types.h"

// The base's vtable and the class's (reached through the GOT).
extern char unk_7101a1db18[];
extern char unk_7101a1d9f8[];

// The matrix of `value` rotated by `angle` (returned in memory).

// An entry (12 bytes, zeroed).
struct UnkSceneEntry_UnkSceneMatrixNode {
    u32 words[3] = {};
};

// The owner: its scene (whose +0x38c is the number of entries and +0x1d8 what this points at) and
// the entries, allocated on first use.
struct UnkSceneEntryOwner {
    u8 pad_0x0[0x8];
    u8* scene;
    u8 pad_0x10[0x10];
    void* entries;  // 0x20, 12 bytes each
};

struct UnkSceneMatrixNode {
    char* vtable;
    UnkSceneEntryOwner* owner;
    base::math::Matrix44 matrix;  // 0x10
    u8* field_0x50;      // the owner's scene + 0x1d8
};
static_assert(sizeof(UnkSceneMatrixNode) == 0x58, "UnkSceneMatrixNode placeholder layout");

// The entries are zeroed by constructing each one (an array new's loop, run only when n != 0).
void fn_710016c760(UnkSceneMatrixNode* self, UnkSceneEntryOwner* owner, const void* value, f32 angle) {
    self->vtable = unk_7101a1db18 + 0x10;
    self->owner = owner;
    if (!owner->entries) {
        u32 n = reinterpret_cast<const UnkParticleEmitter*>(owner->scene)->field_0x38c;
        u64 size = (u64)n * sizeof(UnkSceneEntry_UnkSceneMatrixNode);
        UnkSceneEntry_UnkSceneMatrixNode* p = static_cast<UnkSceneEntry_UnkSceneMatrixNode*>(AllocateArray(size, 0x1a));
        if (n) {
            UnkSceneEntry_UnkSceneMatrixNode* e = p;
            do {
                new (e) UnkSceneEntry_UnkSceneMatrixNode;
                ++e;
            } while (e != p + n);
        }
        owner->entries = p;
    }
    self->vtable = unk_7101a1d9f8 + 0x10;
    new (&self->matrix) base::math::Matrix44(fn_710007966c(value, angle));
    self->field_0x50 = self->owner->scene + 0x1d8;
}
