// GUI::CMissionLog's unit (tools/tu_map.py): moves a mission-log record (a value, a string id and an array
// of ids) in at an index of the array of 0x38-byte records, moving the later records up one place;
// appending grows like PushBack, including its hang.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/GUI/UnkMissionLogElement_7100b5ba48.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "types.h"

struct UnkMissionLogRecord_b5c910;

static inline UnkMissionLogElement_7100b5ba48* Records_b5c910(UnkElem38Array* self) {
    return reinterpret_cast<UnkMissionLogElement_7100b5ba48*>(self->data);
}

void fn_7100b5c910(UnkElem38Array* self, UnkMissionLogRecord_b5c910* value_, u32 index) {
    auto* value = reinterpret_cast<UnkMissionLogElement_7100b5ba48*>(value_);
    if (index == self->count) {
        u32 n = self->count;
        u32 new_capacity = self->capacity;
        if (new_capacity <= n && self->step != 0)
            new_capacity = (n / self->step + 1) * self->step;
        if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
            for (;;) {
            }
        fn_7100b5c28c(self, new_capacity);
        new (&Records_b5c910(self)[self->count])
            UnkMissionLogElement_7100b5ba48(static_cast<UnkMissionLogElement_7100b5ba48&&>(*value));
    } else {
        u32 n = self->count;
        u32 new_capacity = self->capacity;
        if (new_capacity <= n && self->step != 0)
            new_capacity = (n / self->step + 1) * self->step;
        fn_7100b5c28c(self, new_capacity);
        for (u32 i = self->count - 1; i >= index;) {
            UnkMissionLogElement_7100b5ba48* e = &Records_b5c910(self)[i];
            new (&e[1]) UnkMissionLogElement_7100b5ba48(static_cast<UnkMissionLogElement_7100b5ba48&&>(*e));
            Records_b5c910(self)[i].~UnkMissionLogElement_7100b5ba48();
            if (i-- == 0)
                break;
        }
        new (&Records_b5c910(self)[index])
            UnkMissionLogElement_7100b5ba48(static_cast<UnkMissionLogElement_7100b5ba48&&>(*value));
    }
    ++self->count;
}
