// UnkTU1376 (CDoorLifeComponent's unit): the door's open countdown, held at its full length while the player
// touches the door's box and otherwise run down by the frame time; at zero the door opens.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharacterMovement.h"
#include "game/UnkContactPointA5_b61.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2553.h"
#include "game/malloc.h"
#include "types.h"

struct UnkPlayer;
struct UnkFlagged;
struct UnkShape;
struct UnkBox2D;
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPointA5_b61 points[N];
};

extern const u64 g_unk_710164b0d8;
extern const u64 g_unk_710164b0e0;
extern const u64 g_unk_710164b0e8;

struct UnkDoorShape_l8da140 {
    virtual void vf_0x0();
    u8 pad_0x8[0x40 - 0x8];
    u8 geometry[0x20];  // 0x40
    bool dirty;         // 0x60
    void Update() {
        typedef void (*Fn)(UnkDoorShape_l8da140*);
        (*reinterpret_cast<Fn**>(this))[0x98 / 8](this);
    }
};

struct UnkDoorPlayer_l8da140 {
    u8 pad_0x0[0x200];
    UnkFlagged* movement;  // 0x200
};

struct UnkDoorConfig_l8da140 {
    u8 pad_0x0[0x120];
    f32 open_delay;  // 0x120
    u8 pad_0x124[0x4];
    bool countdown;  // 0x128
};

struct UnkDoorTimer_l8da140 {
    f32 time;       // 0x0
    bool released;  // 0x4
    bool free;      // 0x5
    bool touched;   // 0x6
};

inline bool Touches_l8da140(const u8* box, UnkDoorShape_l8da140* shape, UnkContactBuffer<4>& contacts) {
    if (!shape) {
        contacts.count = 0;
        return false;
    }
    if (shape->dirty)
        shape->Update();
    return fn_710012b330(reinterpret_cast<const UnkBox2D*>(box), shape->geometry, &contacts, true);
}

struct UnkDoorCountdown_l8da140 {
    u8 pad_0x0[0x41b];
    bool active;  // 0x41b
    u8 pad_0x41c[0x62c - 0x41c];
    UnkDoorTimer_l8da140 timer;  // 0x62c
    u8 pad_0x634[0x7b4 - 0x634];
    u8 box[0x10];  // 0x7b4
    u8 pad_0x7c4[0x9f8 - 0x7c4];
    UnkDoorConfig_l8da140* config;  // 0x9f8

    void Notify(const u64* key) { fn_71008d2c28(reinterpret_cast<UnkTimelineUserA5_b61*>(this), key); }

    bool PlayerTouches() {
        UnkDoorPlayer_l8da140* player =
            reinterpret_cast<UnkDoorPlayer_l8da140*>(fn_7100dec788(g_unk_7101d47310));
        if (!player)
            return false;
        UnkDoorShape_l8da140* shape =
            player->movement ? reinterpret_cast<UnkDoorShape_l8da140*>(fn_7100976588(player->movement)) : nullptr;
        UnkContactBuffer<4> contacts;
        contacts.count = 0;
        return Touches_l8da140(box, shape, contacts);
    }
};
static_assert(__builtin_offsetof(UnkDoorCountdown_l8da140, box) == 0x7b4, "layout");
static_assert(__builtin_offsetof(UnkDoorCountdown_l8da140, config) == 0x9f8, "layout");

void fn_71008da140(UnkDoorCountdown_l8da140* self, f32 dt) {
    if (!self->config->countdown)
        return;
    if (!self->active)
        return;
    const bool paused = fn_7100df5740(g_unk_7101d47310);
    const bool running = !paused;
    bool& released = self->timer.released;
    bool touched;
    if (self->PlayerTouches()) {
        if (!paused) {
            if (!self->timer.touched)
                self->Notify(&g_unk_710164b0d8);
            self->timer.time = self->config->open_delay;
            touched = true;
        } else {
            if (self->timer.touched)
                self->Notify(&g_unk_710164b0e0);
            self->timer.time -= dt;
            touched = false;
        }
        released = true;
    } else {
        UnkDoorTimer_l8da140& timer = self->timer;
        if (released) {
            const f32 time = timer.time;
            timer.time = time < 0.5f ? time : 0.5f;
            if (timer.free)
                self->Notify(&g_unk_710164b0e0);
        }
        timer.time -= dt;
        touched = false;
        released = false;
    }
    self->timer.free = running;
    self->timer.touched = touched;
    if (self->timer.time <= 0.0f) {
        self->Notify(&g_unk_710164b0e8);
        OpenDoorUnlessOpen(self);
    }
}
