// Unit 324 of tools/tu_map.py: starting a media instance: state 2 for the listeners, the tracks
// sorted into one list per kind, the worker thread ("MoviePlayer Thread"), the movie texture, state 3.
// Names and layouts are placeholders.
#include <nn/os.h>
#include <string.h>

#include "base/ErasedValueVector.h"
#include "base/UnkDefaultAllocator.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU259.h"
#include "game/UnkTU324.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

struct UnkMedia324_l21eed0;

struct UnkMediaTrack_l21eed0 {
    u32 field_0x0;
    s32 kind;  // 0x4
    u8 pad_0x8[0x98];
};

struct UnkMediaTrackTable_l21eed0 {
    u32 count;
    UnkMediaTrack_l21eed0 tracks[10];  // 0x4
    u8 pad_0x644[4];

    UnkMediaTrack_l21eed0* begin() { return tracks; }
    UnkMediaTrack_l21eed0* end() { return tracks + count; }
};

struct UnkMediaTrackList_l21eed0 {
    UnkMediaTrack_l21eed0** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) {
        if (capacity < n) {
            auto* p = static_cast<UnkMediaTrack_l21eed0**>(allocator->Allocate((u64)n * 8, 8, flags));
            if (data) {
                memcpy(p, data, (u64)count * 8);
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void PushBack(UnkMediaTrack_l21eed0* track) {
        u32 n = capacity;
        if (count >= capacity && step != 0)
            n = (count / step + 1) * step;
        if ((s32)count >= (s32)n)
            for (;;) {
            }
        Reserve(n);
        data[count] = track;
        count++;
    }
};

struct UnkMediaListener_l21eed0 {
    void* context;
    void (*callback)(void* context, UnkMedia324_l21eed0* media, u32 arg);
};

struct UnkMedia324_l21eed0 {
    u8 pad_0x0[0x20];
    base::global::CStrId texture_name;  // 0x20
    u8 pad_0x28[4];
    s32 state;           // 0x2c
    s32 previous_state;  // 0x30
    u8 pad_0x34[0x54];
    UnkMediaTrackTable_l21eed0 track_table;  // 0x88
    UnkMediaTrackList_l21eed0 by_kind[2];    // 0x6d0
    UnkMediaListener_l21eed0* listeners;     // 0x720
    u32 listener_count;                      // 0x728
    u8 pad_0x72c[0x1c];
    u8 thread[0x1f8];                        // 0x748
    nn::os::MutexType listener_lock;         // 0x940
    nn::os::MutexType lock;                  // 0x960
    nn::os::LightEventType ready;            // 0x980
};
static_assert(__builtin_offsetof(UnkMedia324_l21eed0, by_kind) == 0x6d0, "layout");
static_assert(__builtin_offsetof(UnkMedia324_l21eed0, lock) == 0x960, "layout");

// The part of the movie texture owner read here.
struct UnkMovieTextureOwner_l21eed0 {
    u8 pad_0x0[0x10];
    base::core::CAsset* texture;  // 0x10
};

struct UnkMoviePlayer_l2250ac;
struct UnkMedia324Worker;
void fn_7100224d44(UnkMedia324_l21eed0* self);
void fn_71002250ac(UnkMoviePlayer_l2250ac* self, void* tracks);
void fn_7100066674(void* event, bool flag);
void fn_710021f1f8(UnkMedia324Worker* worker);

static inline void SetState(UnkMedia324_l21eed0* self, s32 state) {
    fn_710006691c(&self->listener_lock);
    self->previous_state = self->state;
    self->state = state;
    for (UnkMediaListener_l21eed0* it = self->listeners, *end = it + self->listener_count; it != end; ++it)
        it->callback(it->context, self, 0);
    fn_7100066920(&self->listener_lock);
}

bool fn_710021eed0(UnkMedia324_l21eed0* self) {
    fn_710006691c(&self->lock);
    SetState(self, 2);
    fn_7100224d44(self);
    fn_71002250ac(reinterpret_cast<UnkMoviePlayer_l2250ac*>(self), &self->track_table);
    for (UnkMediaTrack_l21eed0& track : self->track_table)
        self->by_kind[track.kind].PushBack(&track);
    fn_7100066674(&self->ready, true);
    fn_7100066744(self->thread, "MoviePlayer Thread", reinterpret_cast<void (*)(void*)>(&fn_710021f1f8), 0,
                  0x10, self);
    if (self->texture_name.data != &g_string_pool->empty)
        fn_71001cae0c(reinterpret_cast<UnkGraphicsSystem*>(g_unk_710b372a98), &self->texture_name,
                      reinterpret_cast<UnkMovieTextureOwner_l21eed0*>(g_unk_716e554378)->texture, nullptr);
    SetState(self, 3);
    fn_7100066920(&self->lock);
    return true;
}
