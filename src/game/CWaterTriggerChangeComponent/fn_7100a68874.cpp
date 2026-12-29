// CWaterTriggerChangeComponent unit (unit 1579 of tools/tu_map.py): the water level at the current
// time of a change, eased (fn_7100076850) between the start and end levels.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU53.h"
#include "game/UnkWaterTriggerChange_la68480.h"
#include "types.h"

f32 fn_7100a68874(char* object) {
    UnkWaterTriggerChange_la68480* change = reinterpret_cast<UnkWaterTriggerChange_la68480*>(object);
    f32 t = SmoothStepCubic(change->elapsed / change->duration);
    f32 start = change->startLevel;
    f32 end = change->endLevel;
    if (t >= 1.0f)
        return end;
    if (t < 0.0f)
        return start;
    f32 level = (1.0f - t) * start;
    level += t * end;
    return level;
}
