// The CMinimapData unit (unit 2563): the default constructor of a moving magnet surface
// (include/game/CMinimapData.h): an empty id, an empty path line, zeroed words and two records of
// empty arrays and an empty box.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMinimapData.h"
#include "types.h"

CMinimapData::SMovingMagnetSurfaceData::SMovingMagnetSurfaceData()
    : iEntityType(0), field_0x64(0), field_0x68(0), field_0x6c(0), field_0x70(0) {}
