// sound::CMusicManager::CTunableMusicManager unit: the copy constructor of the music entries' file-path list
// (game/sound/UnkMusicPathVec.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

UnkMusicPathList::UnkMusicPathList(const UnkMusicPathList& other) { CopyFrom(other); }
