// CAbilityGhostAura's unit (tools/tu_map.py unit 430): picks the timeline ids the player's timeline component
// (+0x2e8) gets for a ghost aura event: one cleared (fn_7100a2b7b8) and one set to the mask of all timeline
// layers (fn_7100a2cb7c), by the event and the aura's state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

extern const u64 g_unk_7101648d88;  // reached through the GOT
extern const u64 g_unk_7101648d90;  // reached through the GOT
extern const u64 g_unk_7101648d98;  // reached through the GOT

struct UnkGhostAuraPlayer_l313234 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkGhostAuraSource_l313234 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGhostAuraComponent_l313234 {
    u8 pad_0x0[0xe8];
    UnkGhostAuraSource_l313234* field_0xe8;
};

struct UnkGhostAura_l313234 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraComponent_l313234* component;  // 0xc0
    u8 pad_0xc8[0x438 - 0xc8];
    u32 field_0x438;
    u8 pad_0x43c[0x448 - 0x43c];
    s32 state;  // 0x448
    u8 pad_0x44c[0x46c - 0x44c];
    f32 field_0x46c;
    u8 pad_0x470[0x494 - 0x470];
    bool field_0x494;
    u8 pad_0x495[0x499 - 0x495];
    bool field_0x499;
    u8 pad_0x49a[0x49c - 0x49a];
    bool field_0x49c;
    bool field_0x49d;
};
static_assert(__builtin_offsetof(UnkGhostAura_l313234, field_0x49d) == 0x49d, "layout");

// A timeline id, by its name's hash; the default one names no timeline.
struct UnkTimelineId_l313234 {
    u64 hash = ~0ull;

    UnkTimelineId_l313234() = default;
    UnkTimelineId_l313234(u64 hash) : hash(hash) {}
    bool IsSet() const { return hash != ~0ull; }
};

void fn_7100313234(UnkGhostAura_l313234* self, u32 event) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return;
    UnkTimelineComponent* timeline = reinterpret_cast<UnkGhostAuraPlayer_l313234*>(player)->timeline;
    if (!timeline)
        return;

    base::reflection::UnkReflTypeIdArg mask;
    UnkTimelineId_l313234 started;
    UnkTimelineId_l313234 stopped;
    s32 state = self->state;
    if (state == 2) {
        if (fn_7100a2be94(timeline, &g_unk_7101648d88))
            fn_7100a2b7b8(timeline, &g_unk_7101648d88);
        fn_7100a2b7b8(timeline, &g_unk_7101648d90);
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_7101648d98, &mask.id, false, -1.0f);
    }

    switch (event) {
    case 5:
        if (self->field_0x499)
            started = self->field_0x438 == 1 ? 0xd8cff15d7d213d80 : 0x701078232111f711;
        break;
    case 0:
        switch (state) {
        case 3:
        case 4:
        case 5:
        case 6:
            if (self->field_0x49c || self->field_0x49d) {
                started = 0xafb3551591348009;
                stopped = 0x9c876200f4b05abd;
            } else if (self->field_0x494) {
                started = self->field_0x438 == 2 ? 0x701078232111f711 : 0xd8cff15d7d213d80;
                stopped = self->field_0x438 == 2 ? 0x1662e71c6c2da5e5 : 0x111382869762a34b;
            } else {
                started = self->field_0x438 == 2 ? 0x38f7abcb2b41deea : 0xcc54376ffbc95028;
                stopped = self->field_0x438 == 2 ? 0x8d5762381fcf94a6 : 0xd4fd8bac2f1b3490;
            }
            break;
        case 2:
            started = 0x377f6cd70eeb04bd;
            break;
        }
        break;
    case 4:
        if (!self->field_0x499)
            break;
        // fall through
    case 3:
        if (self->field_0x46c <= 0.1f)
            started = 0x159359190eb2b588;
        else if (self->field_0x49c || self->field_0x49d)
            started = 0x9c876200f4b05abd;
        else if (self->field_0x494)
            started = self->field_0x438 == 1 ? 0x111382869762a34b : 0x1662e71c6c2da5e5;
        else
            started = self->field_0x438 == 1 ? 0xd4fd8bac2f1b3490 : 0x8d5762381fcf94a6;
        break;
    case 2:
        if (self->component->field_0xe8 && self->component->field_0xe8->field_0x10) {
            started = 0xa80fd960ed727e93;
            stopped = 0x7063960bf5e7f4bc;
        }
        break;
    case 1:
        started = 0xd1d9e97e21c73cad;
        break;
    }

    if (stopped.IsSet())
        fn_7100a2b7b8(timeline, &stopped.hash);
    if (started.IsSet()) {
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &started.hash, &mask.id, false, -1.0f);
    }
}
