// base::snd::CSoundSystem's unit (tools/tu_map.py): forwards a request on the object at +8, by id
// (fn_71000feff8, with the value) or, for id 0, by the handle with the value as the fade time
// (fn_71000f9d20, src/base/snd/CSoundSystemATK.cpp; s0 travels on untouched); nothing for the
// invalid id 0x7fffffff. The handle is passed by value as a non-trivially copyable word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundSystemPlayView_ovb0074.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "types.h"

void SetSoundChannelLevelsByMask(void* player, u32 id, UnkSoundHandle_b46a1 handle, f32 value);
void fn_71000f9d20(void* player, UnkSoundHandle_b46a1 handle, f32 time);

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value) {
    if (id == 0x7fffffff)
        return;
    UnkSoundSystemPlayView_ovb0074* system = reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(self);
    if (id == 0)
        fn_71000f9d20(&system->member, handle, value);
    else
        SetSoundChannelLevelsByMask(&system->member, id, handle, value);
}
