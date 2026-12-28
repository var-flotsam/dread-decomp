// Unit 2510: whether the tracker has a record for the given collision object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkIter.h"
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkTrackedRecord_ld5a930 {
    u8 pad_0x0[0x10];
    UnkCollisionObject* object;  // 0x10
};

struct UnkTracker_7100863a8c {
    u8 pad_0x0[8];
    UnkTrackedRecord_ld5a930** data;  // 0x8
    u32 count;                        // 0x10

    UnkIter<UnkTrackedRecord_ld5a930*> begin() { return {data}; }
    UnkIter<UnkTrackedRecord_ld5a930*> end() { return {data + count}; }
    UnkIter<UnkTrackedRecord_ld5a930*> Find(const UnkCollisionObject* obj) {
        for (UnkIter<UnkTrackedRecord_ld5a930*> it = begin(); it != end(); ++it)
            if (*it && (*it)->object == obj)
                return it;
        return end();
    }
};

bool fn_7100d5a930(UnkTracker_7100863a8c* self, UnkCollisionObject* obj) {
    return self->Find(obj) != self->end();
}
