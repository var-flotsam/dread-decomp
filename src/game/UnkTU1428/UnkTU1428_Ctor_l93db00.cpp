// UnkTU1428: CMorphBallMovement's constructor: the player movement's, then the vtables, the speeds, the input
// listener, the sounds and effects, the held hit, the timers and the buttons the ball listens to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAssetLink.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/UnkInputValueList_l872690.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;
using base::snd::SoundHandle;

struct UnkPlayerMovement_l0d76d8;

extern void* g_unk_7101a841a8[];  // The movement's vtables.

void fn_71010d76d8(UnkPlayerMovement_l0d76d8* self);
void fn_7100950044();

// What the ball hit: the object, the collider, its index and the hit's values.
struct UnkBallHit_l93db00 {
    void* object;
    void* field_0x8;
    s32 id;  // 0x10
    f32 values[12];

    UnkBallHit_l93db00() : object(nullptr), field_0x8(nullptr), id(-1), values() {}
};
static_assert(sizeof(UnkBallHit_l93db00) == 0x48, "");

// A segment between two points and its length, -1 until it is computed.
struct UnkBallSegment_l93db00 {
    f32 from[2];
    f32 to[2];
    f32 length;

    UnkBallSegment_l93db00() : from(), to(), length(-1.0f) {}
};

struct UnkBallCallback_l93db00 {
    void* owner;
    void (*fn)();
};

struct UnkBallMovement_l93db00 {
    void** vtable;
    u8 pad_0x8[0x40 - 0x8];
    Vector3 field_0x40;
    u8 pad_0x4c[0x3c8 - 0x4c];
    u32 layers[3];  // 0x3c8
    u8 pad_0x3d4[0x2278 - 0x3d4];
    void** vtable2;  // 0x2278
    void* config;    // 0x2280
    s32 mode;        // 0x2288
    f32 running_speed_x;
    f32 spider_running_speed_x;
    f32 spider_impulse_speed_x;
    f32 air_running_speed_x;
    f32 speed_y;
    f32 high_jump_boot_speed_y;
    f32 min_speed_y;
    f32 max_speed_y;
    f32 time_on_air_allowing_jump;
    f32 no_jumping_gravity_factor;
    f32 impact_ignore_input_time;
    f32 impact_ignore_friction_time;  // 0x22b8

    UnkAbilityInputListener listener;  // 0x22c0
    void* listener_owner;              // 0x2308

    f32 input[4];         // 0x2310
    SoundHandle sounds[5];  // 0x2320
    CStrId preset;           // 0x2370
    CFilePathStrId path;     // 0x2378
    void* resource;          // 0x2380
    u8 pad_0x2388[8];
    SoundHandle fall_sounds[2];  // 0x2390

    bool field_0x23b0;
    bool field_0x23b1;
    bool field_0x23b2;
    f32 field_0x23b4[6];
    f32 field_0x23cc;
    f32 field_0x23d0;
    bool field_0x23d4;
    bool field_0x23d5;
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    UnkInputValueList_l872690 buttons;  // 0x23e0
    bool field_0x2410;
    f32 field_0x2414[5];
    void* platform;        // 0x2428
    void* platform_entry;  // 0x2430
    s32 platform_index;    // 0x2438
    s32 field_0x243c;
    UnkBallSegment_l93db00 floor_edge;  // 0x2440
    UnkBallSegment_l93db00 wall_edge;   // 0x2454
    f32 field_0x2468[8];
    bool field_0x2488;
    bool field_0x2489;
    bool field_0x248a;
    f32 field_0x248c[3];
    bool field_0x2498;
    bool field_0x2499;
    f32 field_0x249c[9];
    bool field_0x24c0;
    f32 field_0x24c4[3];
    UnkBallHit_l93db00 floor_hit;  // 0x24d0
    bool field_0x2518;
    f32 field_0x251c;
    f32 field_0x2520;
    f32 time_ignoring_go_to_spider;  // 0x2524
    f32 field_0x2528;
    bool field_0x252c;
    f32 field_0x2530;
    f32 field_0x2534;
    bool landed;  // 0x2538
    bool field_0x2539;
    bool field_0x253a;
    bool field_0x253b;
    f32 field_0x253c;
    bool field_0x2540;
    bool field_0x2541;
    bool field_0x2542;
    f32 field_0x2544;
    f32 min_time_in_oil_state;  // 0x2548
    bool field_0x254c;
    f32 field_0x2550[3];
    bool field_0x255c;

    CStrId moving_fx;                          // 0x2560
    CStrId moving_oil_fx;                      // 0x2568
    CStrId moving_oil_sliding_fx;              // 0x2570
    CStrId transformation_custom_material_fx;  // 0x2578
    CStrId transformation_particles_fx;        // 0x2580
    CStrId impulse_fx;                         // 0x2588
    CFilePathStrId fall_dust_fx;               // 0x2590
    CFilePathStrId fall_oil_fx;                // 0x2598
    void* fx;                                  // 0x25a0
    bool fx_showing;                           // 0x25a8
    void* field_0x25b0;
    void* field_0x25b8;
    bool field_0x25c0;
    CStrId spider_impulse_end_shake;  // 0x25c8

    UnkBallCallback_l93db00 callback;  // 0x25d0
    void* field_0x25e0;
    f32 field_0x25e8;
    bool field_0x25ec;
    f32 field_0x25f0;
    Vector3 field_0x25f4;
    f32 field_0x2600;
    f32 field_0x2604;
    bool field_0x2608;
    f32 field_0x260c;
    f32 field_0x2610;
    CStrId field_0x2618;
    f32 field_0x2620;
    void* field_0x2628;
    bool field_0x2630;
    bool field_0x2631;
    f32 boost;          // 0x2634
    Vector3 boost_dir;  // 0x2638
    bool field_0x2644;
    f32 field_0x2648;
    bool field_0x264c;
    f32 field_0x2650[4];
};
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, listener) == 0x22c0, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, sounds) == 0x2320, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, field_0x23cc) == 0x23cc, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, buttons) == 0x23e0, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, field_0x2468) == 0x2468, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, floor_hit) == 0x24d0, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, moving_fx) == 0x2560, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, callback) == 0x25d0, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, field_0x2618) == 0x2618, "layout");
static_assert(__builtin_offsetof(UnkBallMovement_l93db00, field_0x2650) == 0x2650, "layout");
static_assert(sizeof(UnkBallMovement_l93db00) == 0x2660, "layout");

void fn_710093db00(UnkBallMovement_l93db00* self) {
    fn_71010d76d8(reinterpret_cast<UnkPlayerMovement_l0d76d8*>(self));
    self->vtable = g_unk_7101a841a8 + 2;
    self->vtable2 = g_unk_7101a841a8 + 135;
    self->config = nullptr;
    self->mode = 1;
    self->running_speed_x = 560.0f;
    self->spider_running_speed_x = 350.0f;
    self->spider_impulse_speed_x = 4000.0f;
    self->air_running_speed_x = 560.0f;
    self->speed_y = 1510.0f;
    self->high_jump_boot_speed_y = 1740.0f;
    self->min_speed_y = -1800.0f;
    self->max_speed_y = 2085.0f;
    self->time_on_air_allowing_jump = 0.1f;
    self->no_jumping_gravity_factor = 2.5f;
    self->impact_ignore_input_time = 0.23333333f;
    self->impact_ignore_friction_time = 0.45f;

    self->listener.vtable = g_unk_7101a22878 + 2;
    CRntString_ConstructFromCString(&self->listener.name, "MOVEMENT_INPUT");
    self->listener.capacity = 20;
    // An array of 20 0x1c-byte events, after its element count.
    u64* block = static_cast<u64*>(AllocateArray(0x238, 5));
    *block = 20;
    self->listener.entries = block + 1;
    self->listener.vtable = g_unk_7101a22858 + 2;
    self->listener_owner = nullptr;

    for (f32& value : self->input)
        value = 0.0f;
    for (SoundHandle& sound : self->sounds)
        sound = {nullptr, -1};
    new (&self->preset) CStrId(g_empty_str_id);
    new (&self->path) CFilePathStrId(g_empty_file_path_id);
    self->resource = nullptr;
    for (SoundHandle& sound : self->fall_sounds)
        sound = {nullptr, -1};

    self->field_0x23b0 = true;
    self->field_0x23b1 = false;
    self->field_0x23b2 = false;
    for (f32& value : self->field_0x23b4)
        value = 0.0f;
    self->field_0x23cc = 6.0f;
    self->field_0x23d0 = -1.0f;
    self->field_0x23d4 = false;
    self->field_0x23d5 = false;
    self->field_0x23d6 = true;
    self->field_0x23d7 = false;
    self->field_0x23d8 = false;
    new (&self->buttons) UnkInputValueList_l872690();
    self->field_0x2410 = true;
    for (f32& value : self->field_0x2414)
        value = 0.0f;
    self->platform = nullptr;
    self->platform_entry = nullptr;
    self->platform_index = -1;
    self->field_0x243c = -1;
    new (&self->floor_edge) UnkBallSegment_l93db00();
    new (&self->wall_edge) UnkBallSegment_l93db00();
    for (f32& value : self->field_0x2468)
        value = 0.0f;
    self->field_0x2488 = false;
    self->field_0x2489 = false;
    self->field_0x248a = false;
    for (f32& value : self->field_0x248c)
        value = 0.0f;
    self->field_0x2498 = false;
    self->field_0x2499 = false;
    for (f32& value : self->field_0x249c)
        value = 0.0f;
    self->field_0x24c0 = false;
    for (f32& value : self->field_0x24c4)
        value = 0.0f;
    new (&self->floor_hit) UnkBallHit_l93db00();
    self->field_0x2518 = false;
    self->field_0x251c = 0.0f;
    self->field_0x2520 = 0.0f;
    self->time_ignoring_go_to_spider = 0.12f;
    self->field_0x2528 = 0.0f;
    self->field_0x2530 = 0.0f;
    self->field_0x2534 = 0.0f;
    self->landed = false;
    self->field_0x2539 = false;
    self->field_0x253a = false;
    self->field_0x253b = false;
    self->field_0x2540 = false;
    self->field_0x2541 = false;
    self->field_0x2542 = true;
    self->field_0x2544 = 0.0f;
    self->min_time_in_oil_state = 0.25f;
    self->field_0x254c = false;
    for (f32& value : self->field_0x2550)
        value = 0.0f;
    self->field_0x255c = false;

    new (&self->moving_fx) CStrId();
    new (&self->moving_oil_fx) CStrId();
    new (&self->moving_oil_sliding_fx) CStrId();
    new (&self->transformation_custom_material_fx) CStrId();
    new (&self->transformation_particles_fx) CStrId();
    new (&self->impulse_fx) CStrId();
    new (&self->fall_dust_fx) CFilePathStrId();
    new (&self->fall_oil_fx) CFilePathStrId();
    self->fx = nullptr;
    self->fx_showing = false;
    self->field_0x25b0 = nullptr;
    self->field_0x25b8 = nullptr;
    self->field_0x25c0 = false;
    new (&self->spider_impulse_end_shake) CStrId();

    self->callback = {nullptr, nullptr};
    self->field_0x25e0 = nullptr;
    self->field_0x25e8 = 0.0f;
    self->field_0x25ec = false;
    self->field_0x25f0 = 0.0f;
    self->field_0x25f4 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2600 = 0.0f;
    self->field_0x2604 = 0.0f;
    self->field_0x2608 = false;
    self->field_0x260c = 0.0f;
    self->field_0x2610 = 0.0f;
    new (&self->field_0x2618) CStrId(g_empty_str_id);
    self->field_0x2620 = 0.0f;
    self->field_0x2628 = nullptr;
    self->field_0x2630 = false;
    self->field_0x2631 = false;
    self->boost = 0.0f;
    self->boost_dir = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2644 = false;
    self->field_0x2648 = -1.0f;
    self->field_0x264c = false;
    for (f32& value : self->field_0x2650)
        value = 0.0f;

    self->buttons.PushBack(0x20);
    self->buttons.PushBack(1);
    self->buttons.PushBack(2);
    self->buttons.PushBack(4);
    self->layers[0] = 9;
    self->layers[1] = 0x249;
    self->layers[2] = 0x209;
    self->field_0x40 = Vector3(0.0f, 0.0f, 0.0f);
    self->callback = {self, fn_7100950044};
}
