// CGrappleBeamGun's sound plays (kind 5); two identical copies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CGun/UnkGunSound_A5_b66.h"

void fn_7100833bfc(UnkGunSoundOwner_A5_b66* self, void*, void* sound, void*, UnkGunSoundParams_A5_b66* params) {
    void* player = g_unk_71726af0b0;
    PlayGunSound_A5_b66(player, self, sound, 5, 1, params);
}

void fn_7100833c78(UnkGunSoundOwner_A5_b66* self, void*, void* sound, void*, UnkGunSoundParams_A5_b66* params) {
    void* player = g_unk_71726af0b0;
    PlayGunSound_A5_b66(player, self, sound, 5, 1, params);
}
