// CCharClassShowTutorialMessageEvent's unit (tools/tu_map.py): its value-initialising constructor
// (the object cleared first, as `new (p) T()` does for a class without a user-provided constructor),
// on the event base (fn_7100067ea4): the vtable, a copy of the empty string id (base::global::CStrId::Empty())
// and an id set to the pool's empty entry (the pool created first when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CCharClassShowTutorialMessageEvent.h"
#include "types.h"

using base::global::CStrId;

struct UnkTimelineEvent_b42a3 {
    void* vtable;
    u8 unk_0x8[0x8];

    UnkTimelineEvent_b42a3() {
        fn_7100067ea4(this);
        vtable = g_unk_7101aa1d88 + 0x10;
    }
};

struct UnkShowTutorialMessageEvent_b42a3 : UnkTimelineEvent_b42a3 {
    CStrId id_0x10 = base::global::CStrId::Empty();
    CStrId id_0x18;
};

void fn_7100be1054(UnkShowTutorialMessageEvent_b42a3* self) {
    new (self) UnkShowTutorialMessageEvent_b42a3();
}
