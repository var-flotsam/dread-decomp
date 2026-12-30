// Looks up an entry by key in a parallel key/value array, then forwards the request with the entry's field_0x70.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkStruct_7101176690 {
    char pad[0x40];
    UnkTrackSet* field_0x40;
};

// A set of flags with a copy constructor: passed by value, it travels as the address of the caller's copy.
struct alignas(8) UnkFlags_7101176ea8 {
    u32 value;
    UnkFlags_7101176ea8(u32 v) : value(v) {}
    UnkFlags_7101176ea8(const UnkFlags_7101176ea8& o) : value(o.value) {}
};

struct UnkStruct_7101176ea8;

bool CAnimationComponent_SendActionToTrack(UnkStruct_7101176690* self, void* arg, u64 key, const u32& flags, const ActionBlendTime& time,
                   const AnimTimeRef& start, const u32& c) {
    void* r = fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(self), arg);
    UnkTrackSet* m = self->field_0x40;
    UnkTrackEntry** it = m->field_0xc8.Find(key);
    UnkTrackEntry** end = m->field_0xc8.End();
    void* data = (it != end && *it) ? (*it)->field_0x70 : nullptr;
    return fn_7101177044(reinterpret_cast<UnkStruct_7101176ea8*>(self), r, -1, data, UnkFlags_7101176ea8{flags}, time, start, UnkFlags_7101176ea8{c});
}
