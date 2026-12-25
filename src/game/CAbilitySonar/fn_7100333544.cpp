// Destructors of a pair of a string id (default pool) at 0 and a file-path id at 8 (as in
// fn_710008d8e8, src/game_s1/fn_710001cbd8.cpp): fn_7100333544. The same pair at 0x18 is the sound
// description's (include/game/sound/UnkSoundDesc.h), whose destructor is fn_710034e0b8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "game/sound/UnkVoiceDesc.h"
#include "types.h"

struct UnkIdPathPair_7100333544 {
    base::UnkStrIdMember id;
    base::UnkStrIdMemberOf<g_file_path_pool> path;
};

void fn_7100333544(UnkIdPathPair_7100333544* self) { self->~UnkIdPathPair_7100333544(); }

// The pair the other way round (the path id first), at 8 in the description of a voice.
struct UnkPathIdPairAt8_7100d8ef0c {
    u8 field_0x0[0x8];
    base::UnkStrIdMemberOf<g_file_path_pool> path;
    base::UnkStrIdMember id;
};

// Clang 9, the matching compiler, ignores the asm label on the destructor and emits its mangled
// symbol, so this alias gives the definition the address's name; a newer Clang (the port's) names
// the definition by its label.
#if defined(__clang__) && __clang_major__ <= 9
void fn_7100d8ef0c(UnkVoiceDesc_lfcdf00*) __attribute__((alias("_ZN20UnkVoiceDesc_lfcdf00D2Ev")));
#endif

UnkVoiceDesc_lfcdf00::~UnkVoiceDesc_lfcdf00() {
    reinterpret_cast<UnkPathIdPairAt8_7100d8ef0c*>(this)->~UnkPathIdPairAt8_7100d8ef0c();
}
