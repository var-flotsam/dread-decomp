// CShotManager::CTunableShotManager unit: the destructor of an array of eight file-path ids, which
// releases them last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkPathIdArray8_led977c {
    CFilePathStrId ids[8];

    ~UnkPathIdArray8_led977c();  // fn_7100ed977c
};

UnkPathIdArray8_led977c::~UnkPathIdArray8_led977c() {}
