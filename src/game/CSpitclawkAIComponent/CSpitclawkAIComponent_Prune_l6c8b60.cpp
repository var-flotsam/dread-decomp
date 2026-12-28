// CSpitclawkAIComponent's unit (tools/tu_map.py unit 1067): after the base update (fn_710067c888), drops
// from the handle array at +0x146f8 every handle that is empty or whose object is gone, closing the gap
// each time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

char* fn_710067c888(char* self, f32 dt);

struct UnkSpitclawkHandles_l6c8b60 {
    WeakHandle** data;
    u32 count;
};

struct UnkSpitclawkAI_l6c8b60 {
    u8 pad_0x0[0x146f8];
    UnkSpitclawkHandles_l6c8b60 handles;  // 0x146f8
};

static inline void Release(WeakHandle* handle) {
    if (handle && --handle->ref_count == 0)
        handle->vf_0x10();
}

// Removes the handle at `index`, moving the later ones down.
static inline void RemoveAt(UnkSpitclawkHandles_l6c8b60& handles, u32 index) {
    if (index < handles.count) {
        Release(handles.data[index]);
        for (u64 i = index; i < handles.count - 1; ++i) {
            WeakHandle** at = &handles.data[i];
            WeakHandle* next = at[1];
            *at = nullptr;
            AssignRef(at, next);
            Release((&handles.data[i])[1]);
        }
        --handles.count;
    }
}

// Drops every handle that is empty or whose object is gone.
static inline void RemoveDead(UnkSpitclawkHandles_l6c8b60& handles) {
    WeakHandle** it = handles.data;
    while (handles.data + handles.count != it) {
        if (*it && (*it)->target) {
            ++it;
            continue;
        }
        u32 index = static_cast<u32>(it - handles.data);
        RemoveAt(handles, index);
        it = handles.data + index;
    }
}

void fn_71006c8b60(UnkSpitclawkAI_l6c8b60* self, f32 dt) {
    fn_710067c888(reinterpret_cast<char*>(self), dt);
    RemoveDead(self->handles);
}
