// Passes the pair on to fn_71002c46d4 unless the first object's target has a tracked entry (id
// words not -1 and not 0xff) whose value at 0x4 lies more than 20 away from the first
// object's value at 0x44; then the answer is 0. The entry is returned by vf_0x2d8 and destroyed
// afterwards.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMovementView.h"
#include "types.h"

u32 fn_71002c46d4(void* self, UnkActor* first, void* second);

u32 fn_7100478548(void* self, UnkActor* first, void* second) {
    UnkActor* owner = fn_7100d7c990(first);
    if (owner && owner->field_0x1f8) {
        f32 x = first->field_0x44;
        UnkNavMeshHit entry = static_cast<UnkNavMovementView*>(owner->field_0x1f8)->vf_0x2d8();
        if (entry.IsValid()) {
            f32 value = entry.point.x;
            if (!(value + -20.0f <= x) || !(value + 20.0f >= x))
                return 0;
        }
    }
    return fn_71002c46d4(self, first, second);
}
