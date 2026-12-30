// Forwards a request record (unless its id is -1) with the entry found by key and the mask of all timeline layers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"
#include "game/UnkFlags_7101176ea8.h"

struct UnkStruct_7101176ea8 {
    char pad[0x40];
    UnkTrackSet* field_0x40;
};

struct UnkRequest_7101176ea8 {
    void* id;
    ActionBlendTime time;
    AnimTimeRef start;
    UnkFlags_7101176ea8 flags;
};

static inline bool Send_7101176ea8(UnkStruct_7101176ea8* self, void* id, u64 key, UnkFlags_7101176ea8 flags,
                                   const ActionBlendTime& time, const AnimTimeRef& start, UnkFlags_7101176ea8 mask) {
    void* r = fn_7101176d34(self, id);
    UnkTrackSet* m = self->field_0x40;
    UnkTrackEntry** it = m->field_0xc8.Find(key);
    UnkTrackEntry** end = m->field_0xc8.End();
    void* data = (it != end && *it) ? (*it)->field_0x70 : nullptr;
    return fn_7101177044(self, r, -1, data, flags, time, start, mask);
}

bool CAnimationComponent_SendActionRequestRecordToTrack(UnkStruct_7101176ea8* self, const UnkRequest_7101176ea8* req, u64 key) {
    if (req->id == reinterpret_cast<void*>(-1))
        return false;
    return Send_7101176ea8(self, req->id, key, req->flags, req->time, req->start, base::global::timeline::AllLayers().bits);
}
