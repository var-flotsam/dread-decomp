// Unit 99 (base::snd::CSoundSystemATK): takes over the tunable volumes that changed since the last call, the
// main one and the channels' (music, speech and so on; channels 6 and 7 test the sound effects' and the environment
// streams' again, which channels 0 and 5 have taken over by then), and marks the volumes dirty (+0x347). Returns
// whether any changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemATK.h"
#include "base/snd/UnkSoundSystemMembers.h"
#include "game/UnkTU99.h"
#include "reflected/base/snd/CSoundSystemATK/CTunableSoundSystemATK.h"
#include "types.h"

using base::snd::UnkSoundSystemATK;

// The volumes taken over last.
extern f32 g_unk_7101a1bd10 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd14 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd18 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd1c __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd20 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd24 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a1bd28 __attribute__((visibility("hidden")));

// A channel's volume, addressed through an integer: the original reads the volumes taken over last again after
// a store to one, which it could leave out for a member of `self`.
static inline f32& ChannelVolume(UnkSoundSystemMembers* self, u32 channel) {
    return *reinterpret_cast<f32*>(reinterpret_cast<u64>(self->field_0x194) + channel * sizeof(f32));
}

bool fn_71000f9450(UnkSoundSystemATK* object) {
    UnkSoundSystemMembers* self = reinterpret_cast<UnkSoundSystemMembers*>(object);
    const auto& tunable =
        reinterpret_cast<const base::snd::CSoundSystemATK::CTunableSoundSystemATK&>(g_tunable_sound_system_atk);
    bool changed = false;
    if (g_unk_7101a1bd10 != tunable.fMainVolume) {
        changed = true;
        g_unk_7101a1bd10 = tunable.fMainVolume;
        self->field_0xe0 = tunable.fMainVolume;
        self->field_0x347 = true;
    }
    if (g_unk_7101a1bd14 != tunable.fSfxVolume) {
        changed = true;
        g_unk_7101a1bd14 = tunable.fSfxVolume;
        ChannelVolume(self, 0) = tunable.fSfxVolume;
    }
    if (g_unk_7101a1bd18 != tunable.fMusicVolume) {
        changed = true;
        g_unk_7101a1bd18 = tunable.fMusicVolume;
        ChannelVolume(self, 1) = tunable.fMusicVolume;
    }
    if (g_unk_7101a1bd1c != tunable.fSpeechVolume) {
        changed = true;
        g_unk_7101a1bd1c = tunable.fSpeechVolume;
        ChannelVolume(self, 2) = tunable.fSpeechVolume;
    }
    if (g_unk_7101a1bd20 != tunable.fGruntVolume) {
        changed = true;
        g_unk_7101a1bd20 = tunable.fGruntVolume;
        ChannelVolume(self, 3) = tunable.fGruntVolume;
    }
    if (g_unk_7101a1bd24 != tunable.fGUIVolume) {
        changed = true;
        g_unk_7101a1bd24 = tunable.fGUIVolume;
        ChannelVolume(self, 4) = tunable.fGUIVolume;
    }
    if (g_unk_7101a1bd28 != tunable.fEnvironmentStreamsVolume) {
        changed = true;
        g_unk_7101a1bd28 = tunable.fEnvironmentStreamsVolume;
        ChannelVolume(self, 5) = tunable.fEnvironmentStreamsVolume;
    }
    if (g_unk_7101a1bd14 != tunable.fSfxVolume) {
        changed = true;
        g_unk_7101a1bd14 = tunable.fSfxVolume;
        ChannelVolume(self, 6) = tunable.fSfxVolume;
    }
    if (!(g_unk_7101a1bd28 != tunable.fEnvironmentStreamsVolume)) {
        if (!changed)
            return false;
    } else {
        g_unk_7101a1bd28 = tunable.fEnvironmentStreamsVolume;
        ChannelVolume(self, 7) = tunable.fEnvironmentStreamsVolume;
    }
    self->field_0x347 = true;
    return true;
}
