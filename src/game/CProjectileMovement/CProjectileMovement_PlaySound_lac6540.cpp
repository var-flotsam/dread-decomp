// CProjectileMovement unit (tools/tu_map.py): starts the projectile's sound. Unless it plays already (+0x579),
// marks it, keeps `id` at +0x57c, plays the record at +0x580 at `at` (or at the owner's position) when the
// projectile moves, and sets every group of the owner's audio component to `level`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAudioComponent.h"
#include "game/UnkAudioGroupMasks.h"
#include "game/UnkTU0.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

// A point, copied member by member.
struct UnkSoundPoint_lac6540 {
    f32 x, y, z;
    UnkSoundPoint_lac6540(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkSoundPoint_lac6540(const UnkSoundPoint_lac6540& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkProjectileOwner_lac6540 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x2b8 - 0x68];
    UnkAudioComponent_ovb0015* audio;  // 0x2b8

    UnkSoundPoint_lac6540 Position() const { return UnkSoundPoint_lac6540(x, y, z); }
};

struct UnkProjectileSound_lac6540 {
    u8 pad_0x0[0x30];
    UnkProjectileOwner_lac6540* owner;  // 0x30
    u8 pad_0x38[0x10c - 0x38];
    base::math::Vector3 velocity;  // 0x10c
    u8 pad_0x118[0x579 - 0x118];
    bool playing;  // 0x579
    u8 pad_0x57a[2];
    u32 id;        // 0x57c
    u8 record[1];  // 0x580
};
static_assert(__builtin_offsetof(UnkProjectileSound_lac6540, record) == 0x580, "record");

// Plays `record` once at `pos`.
static inline void PlayAt(UnkDropTarget* manager, void* record, UnkSoundPoint_lac6540 pos) {
    fn_7101024b28(manager, record, &pos, nullptr, 0);
}

void fn_7100ac6540(UnkProjectileSound_lac6540* self, const UnkSoundPoint_lac6540* at, u32 id, s32 level) {
    if (self->playing)
        return;
    self->playing = true;
    self->id = id;
    f32 speed_sq = LengthSq(self->velocity);
    // Only a moving projectile makes the sound.
    if (!(speed_sq + 0.001f >= 0.0f && speed_sq - 0.001f <= 0.0f))
        PlayAt(g_unk_7101d47318, self->record, at ? *at : self->owner->Position());
    if (UnkAudioComponent_ovb0015* audio = self->owner->audio) {
        alignas(8) u32 groups = UnkMutedAll_ldd6328().bits;
        fn_710071f634(audio, &groups, level, 0.2f);
    }
}
