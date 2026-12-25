// Unit 2544: begins a level of the survival rush: clears its counters, or in a run already going takes the
// time settings of the current round, moving to the next one on the last level; then sets the game mode up and
// starts the screen's flow.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU2544.h"
#include "types.h"

// The time settings of a round.
struct UnkRound_ldca508 {
    u8 pad_0x0[8];
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
};

// The unit's tunable (g_unk_71727bd078), as read here.
struct UnkRushTunable_ldca508 {
    u8 pad_0x0[0x98];
    UnkRound_ldca508 later_rounds;  // 0x98
};

// The settings of the first three rounds.
extern const UnkRound_ldca508* const g_unk_7101aa96a0[3] __attribute__((visibility("hidden")));

struct UnkFlow_ldd8540;

struct UnkRush_ldca508 {
    u8 pad_0x0[0xbb];
    bool started;  // 0xbb
    u8 pad_0xbc[4];
    s32 round;  // 0xc0
    f32 field_0xc4;
    f32 field_0xc8;
    f32 field_0xcc;
    s32 levels_begun;  // 0xd0
    u8 pad_0xd4[0x100 - 0xd4];
    u32 level;  // 0x100
    u8 pad_0x104[0xa38 - 0x104];
    f64 time;  // 0xa38
    u8 pad_0xa40[6];
    bool field_0xa46;
    u8 pad_0xa47[0xdf0 - 0xa47];
    f32 screen_time;  // 0xdf0
    u8 pad_0xdf4[4];
    u8 flow[1];  // 0xdf8
};
static_assert(__builtin_offsetof(UnkRush_ldca508, flow) == 0xdf8, "layout");

// The object behind the game manager's +0x498.
struct UnkGameMode_ldca508 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual bool IsSetUp();  // 0x68
    virtual void SetUp();    // 0x70
};

void fn_7100dca630(UnkRush_b0195* self, bool from_start);
void fn_7100dd3520(UnkFlow_ldd8540* self);

static inline UnkGameMode_ldca508* GameMode() {
    return static_cast<UnkGameMode_ldca508*>(g_unk_7101d47310->field_0x498);
}

static inline const UnkRound_ldca508* RoundSettings(s32 round) {
    if (static_cast<u32>(round) <= 2)
        return g_unk_7101aa96a0[round];
    return &reinterpret_cast<const UnkRushTunable_ldca508&>(g_unk_71727bd078).later_rounds;
}

// Whether a time is within a dead zone around zero.
static inline bool IsZero(f32 time) {
    return time - 0.001f <= 0.0f && time + 0.001f >= 0.0f;
}

void fn_7100dca508(UnkRush_b0195* rush) {
    UnkRush_ldca508* self = reinterpret_cast<UnkRush_ldca508*>(rush);
    self->screen_time = 0.0f;
    self->field_0xc4 = 0.0f;
    self->field_0xc8 = 0.0f;
    self->field_0xcc = 0.0f;
    if (self->started && self->level != 0) {
        ++self->levels_begun;
        const UnkRound_ldca508* settings = RoundSettings(self->round);
        self->field_0xc4 = settings->field_0x8;
        if (!self->field_0xa46)
            self->field_0xc8 = settings->field_0xc;
        if (self->level == 12) {
            self->field_0xcc = settings->field_0x10;
            ++self->round;
        }
    }
    if (!GameMode()->IsSetUp())
        GameMode()->SetUp();
    fn_7100dca630(rush, IsZero(static_cast<f32>(self->time)));
    fn_7100dd3520(reinterpret_cast<UnkFlow_ldd8540*>(self->flow));
}
