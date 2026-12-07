// Unit 47 (tools/tu_map.py): the rumble manager's per-frame update. Updates every player in its table,
// gathers those that finished into a static list, then removes each of them from the table.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRumblePlayer;
void fn_7100070a28(UnkRumblePlayer* self, void* arg, f32 dt, f32 scale);

struct UnkRumbleTable_l06f914;
struct UnkRumblePlayer_l06f914;
void fn_710006f914(UnkRumbleTable_l06f914* self, UnkRumblePlayer_l06f914* player);

struct UnkRumblePlayer_l06f680 {
    u8 pad_0x0[0x1a2];
    bool finished;  // 0x1a2
};

struct UnkRumbleTable_l06f680 {
    u8 pad_0x0[0x20a0];
    UnkRumblePlayer_l06f680** players;  // 0x20a0
    void** keys;                        // 0x20a8
    u32 count;                          // 0x20b0
    u8 pad_0x20b4[0x14];
    f32 scale;  // 0x20c8
};
static_assert(__builtin_offsetof(UnkRumbleTable_l06f680, scale) == 0x20c8, "layout");

// The list of players that finished this frame, kept between frames.
struct UnkFinishedPlayers_l06f680 : base::global::CRntVector<UnkRumblePlayer_l06f680*> {
    UnkFinishedPlayers_l06f680() : CRntVector(0xf) {}
    ~UnkFinishedPlayers_l06f680() asm("fn_710006f8d8");
};

void fn_710006f680(UnkRumbleTable_l06f680* self, void* arg, f32 dt) {
    static UnkFinishedPlayers_l06f680 finished;
    finished.count = 0;

    UnkRumblePlayer_l06f680** end = &self->players[self->count];
    for (UnkRumblePlayer_l06f680** it = self->players; it != end; ++it) {
        fn_7100070a28(reinterpret_cast<UnkRumblePlayer*>(*it), arg, dt, self->scale);
        if ((*it)->finished)
            finished.PushBack(*it);
    }

    if (finished.count == 0)
        return;
    UnkRumblePlayer_l06f680** done_end = &finished.data[finished.count];
    for (UnkRumblePlayer_l06f680** p = finished.data; p != done_end; ++p) {
        u64 i;
        for (i = 0; i < self->count; ++i)
            if (self->players[i] == *p)
                break;
        fn_710006f914(reinterpret_cast<UnkRumbleTable_l06f914*>(self),
                      static_cast<UnkRumblePlayer_l06f914*>(self->keys[i]));
    }
}
