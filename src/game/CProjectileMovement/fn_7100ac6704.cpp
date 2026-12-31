// CProjectileMovement unit (tools/tu_map.py): when the sound flag at +0x579 is set, clears it and the
// word at +0x57c, plays the record at +0x580 at `at` (or the owner's position) through the sound
// manager, then fades every group of the owner's audio component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAudioComponent.h"
#include "game/UnkAudioGroupMasks.h"
#include "game/UnkTU0.h"
#include "game/UnkVec3Result.h"
#include "game/UnkXformNode.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkProjectileOwner_lac6704 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x2b8 - 0x68];
    UnkAudioComponent_ovb0015* audio;  // 0x2b8

    UnkVec3Result Position() const { return UnkVec3Result(x, y, z); }
};

struct UnkProjectileSound_lac6704 {
    u8 pad_0x0[0x30];
    UnkProjectileOwner_lac6704* owner;  // 0x30
    u8 pad_0x38[0x579 - 0x38];
    bool playing;  // 0x579
    u8 pad_0x57a[2];
    u32 id;        // 0x57c
    u8 record[1];  // 0x580
};
static_assert(__builtin_offsetof(UnkProjectileSound_lac6704, record) == 0x580, "record");

// Plays `record` once at `pos`.
static inline void PlayAt(UnkDropTarget* manager, void* record, UnkVec3Result pos) {
    fn_7101024b28(manager, record, &pos, nullptr, 0);
}

void fn_7100ac6704(UnkProjectileSound_lac6704* self, const base::math::Vector3* at) {
    if (!self->playing)
        return;
    self->playing = false;
    self->id = 0;
    PlayAt(g_unk_7101d47318, self->record,
           at ? *reinterpret_cast<const UnkVec3Result*>(at) : self->owner->Position());
    if (UnkAudioComponent_ovb0015* audio = self->owner->audio) {
        alignas(8) u32 groups = UnkMutedAll_ldd6328().bits;
        fn_710071f634(audio, &groups, 0, 0.2f);
    }
}
