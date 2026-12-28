// CProjectileMovement unit (tools/tu_map.py): when the sound flag at +0x579 is set, clears it and the
// word at +0x57c, plays the record at +0x580 at `at` (or the owner's position) through the sound
// manager, then fades every group of the owner's audio component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkXformNode.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkAudioComponent_ovb0015;

struct UnkProjectileOwner_lac6704 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x2b8 - 0x68];
    UnkAudioComponent_ovb0015* audio;

    base::math::Vector3 Position() const { return base::math::Vector3(x, y, z); }
};

struct UnkProjectileSound_lac6704 {
    u8 pad_0x0[0x30];
    UnkProjectileOwner_lac6704* owner;
    u8 pad_0x38[0x579 - 0x38];
    bool playing;
    u8 pad_0x57a[2];
    u32 field_0x57c;
    u8 record[1];
};
static_assert(__builtin_offsetof(UnkProjectileSound_lac6704, record) == 0x580, "record");

// Plays `record` once at `pos`.
inline void PlayAt_lac6704(UnkDropTarget* manager, void* record, const base::math::Vector3& pos) {
    fn_7101024b28(manager, record, const_cast<base::math::Vector3*>(&pos), nullptr, 0);
}

// The audio component's "every group" mask: a pair of guarded statics shaped like the timeline layers' (zero, then
// its low byte inverted) but a different object (the original's sit near 0x7108b6ab50, not
// base::global::timeline::AllLayers()).
struct UnkAudioGroups_lac6704 {
    u32 value;
    UnkAudioGroups_lac6704() { value = 0; }
    explicit UnkAudioGroups_lac6704(u32 v) { value = v; }
};

inline const UnkAudioGroups_lac6704& NoAudioGroups_lac6704() {
    static UnkAudioGroups_lac6704 s_value;
    return s_value;
}

inline const UnkAudioGroups_lac6704& AllAudioGroups_lac6704() {
    static UnkAudioGroups_lac6704 s_value(u8(~NoAudioGroups_lac6704().value));
    return s_value;
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100ac6704(UnkProjectileSound_lac6704* self, const base::math::Vector3* at) {
    if (!self->playing)
        return;
    self->playing = false;
    self->field_0x57c = 0;
    PlayAt_lac6704(g_unk_7101d47318, self->record, at ? *at : self->owner->Position());
    if (UnkAudioComponent_ovb0015* audio = self->owner->audio) {
        u32 groups = AllAudioGroups_lac6704().value;
        fn_710071f634(audio, &groups, 0, 0.2f);
    }
}
