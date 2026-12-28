// A handler taking reflected values and returning a status record {0, 0, 2, 1}: as
// fn_710105d328 (src/game/SLogicPathNode/fn_710105d328.cpp), it calls fn_7100122b2c with a value and an
// optional pointer and marks the owner dirty (another owner layout): fn_710011e1e8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSetStatus.h"
#include "game/UnkTU108.h"
#include "game/UnkValueArg.h"
#include "game/UnkValueHolder.h"
#include "game/UnkValueType.h"
#include "types.h"

static inline UnkSetStatus Done() {
    UnkSetStatus status;
    status.field_0x0 = 0;
    status.field_0x8 = 0;
    status.field_0x10 = 2;
    status.field_0x14 = 1;
    return status;
}

struct UnkArgObj;

struct UnkInsertTarget;

// The owner of fn_710105d328 with the target object at 0 and the flag at 0x2d.
struct UnkInsertOwner_11e1e8 {
    u8 target[0x2d];  // the object itself
    bool dirty;
};

UnkSetStatus fn_710011e1e8(void* self, UnkValueHolder* holder, UnkValueArg* const* arg) {
    UnkInsertOwner_11e1e8* owner = reinterpret_cast<UnkInsertOwner_11e1e8*>(holder->owner);
    const UnkValueArg* args = *arg;
    u32 value = args[0].Get<u32>();
    const UnkArgObj* obj = args[1].GetPtr<UnkArgObj>();
    fn_7100122b2c(reinterpret_cast<UnkInsertTarget*>(owner->target), obj, value);
    owner->dirty = true;
    return Done();
}
