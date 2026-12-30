// The neighbouring unit's switch (unit 133 of tools/tu_map.py; fn_7100146e60 next door is unit
// 134's): UnkSwitchSet in game/UnkSwitchObject.h, with unit 116's copies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkSwitchObject_7100140e4c.h"
#include "game/UnkTU275.h"
#include "game/UnkTU284.h"
#include "types.h"

void fn_7100145e94(UnkSwitchObject* self, bool enable) { UnkSwitchSet<fn_7100208004>(self, enable); }
void fn_71001464f0(UnkSwitchObject* self, bool enable) { UnkSwitchSet<fn_7100208004>(self, enable); }
// Unit 116's copies, on the layout of UnkSwitchObject_7100140e4c.
struct UnkSwitchObject116;

void fn_7100140e4c(UnkSwitchObject116* self, bool enable) {
    UnkSwitchSet<fn_71001f7388>(reinterpret_cast<UnkSwitchObject_7100140e4c*>(self), enable);
}
void fn_71001414ac(UnkSwitchObject116* self, bool enable) {
    UnkSwitchSet<fn_71001f7388>(reinterpret_cast<UnkSwitchObject_7100140e4c*>(self), enable);
}
