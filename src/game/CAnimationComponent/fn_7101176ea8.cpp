// Forwards a request record (unless its id is -1) with the entry found by key and the mask of all timeline layers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "types.h"
#include "game/UnkFlags_7101176ea8.h"

struct UnkEntry_7101176ea8 {
    char pad[0x70];
    void* field_0x70;
};

struct UnkMap_7101176ea8 {
    char pad[0xc8];
    UnkEntry_7101176ea8** values;
    u64* keys;
    u32 count;

    UnkEntry_7101176ea8** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};

struct UnkStruct_7101176ea8 {
    char pad[0x40];
    UnkMap_7101176ea8* field_0x40;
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
    UnkMap_7101176ea8* m = self->field_0x40;
    UnkEntry_7101176ea8** it = m->Find(key);
    UnkEntry_7101176ea8** end = m->values + m->count;
    void* data = (it != end && *it) ? (*it)->field_0x70 : nullptr;
    return fn_7101177044(self, r, -1, data, flags, time, start, mask);
}

bool CAnimationComponent_SendActionRequestRecordToTrack(UnkStruct_7101176ea8* self, const UnkRequest_7101176ea8* req, u64 key) {
    if (req->id == reinterpret_cast<void*>(-1))
        return false;
    return Send_7101176ea8(self, req->id, key, req->flags, req->time, req->start, base::global::timeline::AllLayers().bits);
}
