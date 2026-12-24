// sound::CMusicManager::CTunableMusicManager unit: the copy constructor of the music entries' file-path list
// (game/sound/UnkMusicPathVec.h). Inferred names, layouts and comments are unchecked unless marked.
#include "game/sound/UnkMusicPathVec.h"
#include "types.h"

UnkMusicPathList::UnkMusicPathList(const UnkMusicPathList& other) { CopyFrom(other); }
