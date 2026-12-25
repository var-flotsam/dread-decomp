// base::snd::CSoundSystem's unit (tools/tu_map.py): sets the sound system up. The mutex at
// +0x400920 is initialised (fn_71000668f8), the ATK system at +8 is set up (fn_71000f7800), then
// the system package "packs/system/system.pkg" is loaded into it (fn_7100100804).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/StrIdInline.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU99.h"

using base::global::CFilePathStrId;
using base::global::StrIdInline;
using base::snd::UnkSoundSystemATK;

bool fn_71000f7800(UnkSoundSystemATK* self);

void fn_7100107a04(u8* self) {
    fn_71000668f8(reinterpret_cast<nn::os::MutexType*>(self + 0x400920));
    UnkSoundSystemATK* atk = reinterpret_cast<UnkSoundSystemATK*>(self + 8);
    fn_71000f7800(atk);
    CFilePathStrId package(StrIdInline(), "packs/system/system.pkg", true);
    fn_7100100804(atk, package);
}
