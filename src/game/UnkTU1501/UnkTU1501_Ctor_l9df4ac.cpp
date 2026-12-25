// UnkTU1501: CSamusMovement's constructor: the player movement's, then the vtable, the input listener, the lists and
// hits, one block of parameters for each movement state, two timers and the tuning's defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityLayout.h"
#include "game/UnkInputValueList_l872690.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;

struct UnkPlayerMovement_l0d76d8;
struct UnkAirParams_l988d78;
struct UnkFloorSlideStateData_ovb0004;
struct UnkGrappleMovement_l999e5c;
struct UnkHangParams_l9a0018;
struct UnkMagnetState_l9a610c;

extern void* g_unk_7101a8a048[];  // The movement's vtable.
extern void* g_unk_7101a8a498[];  // Its state machine's.

void fn_71010d76d8(UnkPlayerMovement_l0d76d8* self);
void fn_7100988d78(UnkAirParams_l988d78* self);
void fn_71009b3ad0(void* params);
void fn_7100991b30(UnkFloorSlideStateData_ovb0004* self);
void fn_710098ff98(void* params);
void fn_7100999e5c(UnkGrappleMovement_l999e5c* self);
void fn_71009a0018(UnkHangParams_l9a0018* self);
void fn_7100991548(void* params);
void fn_710098e660(void* params);
void fn_71009a3638(void* params);
void fn_71009affbc(void* params);
void fn_7100997878(void* params);
void fn_71009a3fa0(void* params);
void fn_71009a610c(UnkMagnetState_l9a610c* self);
void fn_71009b3460(void* params);
void fn_71009f112c();
void fn_71009f1150();

// A collision hit (0x48 bytes): what was hit, its id and the hit's values.
struct UnkHit_l9df4ac {
    void* object;
    void* field_0x8;
    s32 id;           // 0x10
    f32 values[12];  // 0x14

    UnkHit_l9df4ac() : object(nullptr), field_0x8(nullptr), id(-1), values() {}
};
static_assert(sizeof(UnkHit_l9df4ac) == 0x48, "");

// The hits of the last step, behind their count.
struct UnkHitList_l9df4ac {
    u32 count;
    u8 storage[32 * sizeof(UnkHit_l9df4ac)];

    UnkHitList_l9df4ac() : count(0) {}
};

// The machine of the movement's states.
struct UnkStateMachine_l9df4ac {
    void** vtable;
    void* field_0x8;
    void* current;  // 0x10
    void* next;     // 0x18
    u32 count;      // 0x20
    void* states[15];
    u32 field_0xa0;
    u32 field_0xa4;
    bool field_0xa8;
    bool field_0xa9;

    UnkStateMachine_l9df4ac()
        : vtable(g_unk_7101a8a498 + 2), field_0x8(nullptr), current(nullptr), next(nullptr), count(0), field_0xa4(0xf),
          field_0xa8(false), field_0xa9(false) {}
};

struct UnkCallback_l9df4ac {
    void* owner;
    void (*fn)();
};

struct UnkMelee2_l9df4ac {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkSamusMovement_l9df4ac {
    void** vtable;
    u8 pad_0x8[0x3c8 - 0x8];
    u32 layers[3];  // 0x3c8
    u8 pad_0x3d4[0x2278 - 0x3d4];
    CStrId name;          // 0x2278
    CFilePathStrId path;  // 0x2280
    void* resource;       // 0x2288
    f32 field_0x2290[5];
    u8 pad_0x22a4[4];
    UnkAbilityInputListener listener;  // 0x22a8
    void* listener_owner;              // 0x22f0

    // The input (+0x22f8).
    bool field_0x22f8;
    bool field_0x22f9;
    bool jump_released;  // 0x22fa
    f32 hold;            // 0x22fc
    bool buffer_jump;    // 0x2300
    f32 buffered_jump;   // 0x2304
    bool field_0x2308;
    f32 field_0x230c;
    bool field_0x2310;
    f32 field_0x2314;
    f32 field_0x2318;
    bool field_0x231c;
    f32 field_0x2320;
    bool field_0x2324;
    bool field_0x2325;
    u8 pad_0x2326[0x2330 - 0x2326];
    f32 field_0x2330;
    f32 field_0x2334;
    f32 field_0x2338;
    f32 push;  // 0x233c
    f32 field_0x2340;
    u8 pad_0x2344[4];
    bool field_0x2348;
    bool field_0x2349;

    UnkInputValueList_l872690 buttons;  // 0x2350
    Vector3 field_0x2380;
    u8 pad_0x238c[4];
    UnkHit_l9df4ac floor_hit;     // 0x2390
    UnkHitList_l9df4ac hits;      // 0x23d8
    Vector3 field_0x2cdc;
    Vector3 field_0x2ce8;
    UnkStateMachine_l9df4ac machine;  // 0x2cf8

    // The states' parameters.
    u8 air[0x2fc8 - 0x2da8];           // 0x2da8
    u8 field_0x2fc8[0x3170 - 0x2fc8];
    u8 floor_slide[0x3420 - 0x3170];  // 0x3170
    u8 field_0x3420[0x35d0 - 0x3420];
    u8 grapple[0x4188 - 0x35d0];  // 0x35d0
    u8 hang[0x4370 - 0x4188];     // 0x4188
    u8 field_0x4370[0x44f8 - 0x4370];
    u8 field_0x44f8[0x4688 - 0x44f8];
    u8 field_0x4688[0x4810 - 0x4688];
    u8 field_0x4810[0x4998 - 0x4810];
    u8 field_0x4998[0x4b20 - 0x4998];
    u8 field_0x4b20[0x4ca8 - 0x4b20];
    u8 magnet_glove[0x4ff0 - 0x4ca8];  // 0x4ca8
    u8 field_0x4ff0[0x5190 - 0x4ff0];

    // The stick's flick.
    s32 flick_count;      // 0x5190
    u32 flick_completed;  // 0x5194
    bool flick_armed;     // 0x5198
    f32 field_0x519c;
    f32 field_0x51a0;

    // The slide's request.
    bool field_0x51a4;
    bool field_0x51a5;
    f32 field_0x51a8;
    f32 field_0x51ac;
    bool field_0x51b0;
    Vector3 field_0x51b4;
    Vector3 field_0x51c0;
    bool field_0x51cc;
    bool field_0x51cd;
    f32 field_0x51d0;
    bool field_0x51d4;
    UnkHit_l9df4ac slide_hit;  // 0x51d8
    bool field_0x5220;
    UnkCallback_l9df4ac field_0x5228;
    u32 field_0x5238;
    u32 field_0x523c;
    void* field_0x5240;
    UnkCallback_l9df4ac field_0x5248;
    f32 field_0x5258;
    u8 pad_0x525c[4];
    u8 timer[0x5310 - 0x5260];  // 0x5260
    void* field_0x5310;
    void* field_0x5318;
    bool field_0x5320;
    f32 field_0x5324[8];
    bool field_0x5344;
    u64 field_0x5348[4];
    u32 field_0x5368;
    UnkMelee2_l9df4ac listener2;  // 0x5370
    void* field_0x5390;
    bool field_0x5398;
    u8 pad_0x5399[7];
    u8 timer2[0x5450 - 0x53a0];  // 0x53a0
    void* field_0x5450;
    void* field_0x5458;
    u8 pad_0x5460[8];
    void* legs[2];  // 0x5468
    void* field_0x5478;
    void* field_0x5480;
    u32 field_0x5488;
    f32 field_0x548c;
    Vector3 field_0x5490[5];
    f32 field_0x54cc[5];
    Vector3 field_0x54e0[2];
    f32 field_0x54f8[10];
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, buttons) == 0x2350, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, hits) == 0x23d8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, machine) == 0x2cf8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, air) == 0x2da8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, slide_hit) == 0x51d8, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, timer) == 0x5260, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, timer2) == 0x53a0, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, legs) == 0x5468, "layout");
static_assert(__builtin_offsetof(UnkSamusMovement_l9df4ac, field_0x54f8) == 0x54f8, "layout");

void fn_71009df4ac(UnkSamusMovement_l9df4ac* self) {
    fn_71010d76d8(reinterpret_cast<UnkPlayerMovement_l0d76d8*>(self));
    self->vtable = g_unk_7101a8a048 + 2;
    new (&self->name) CStrId(g_empty_str_id);
    new (&self->path) CFilePathStrId(g_empty_file_path_id);
    self->resource = nullptr;
    self->field_0x2290[0] = 0.0f;
    self->field_0x2290[1] = 1.0f;
    self->field_0x2290[2] = -1.0f;
    self->field_0x2290[3] = -1.0f;
    self->field_0x2290[4] = -1.0f;

    self->listener.vtable = g_unk_7101a22878 + 2;
    CRntString_ConstructFromCString(&self->listener.name, "MOVEMENT_INPUT");
    self->listener.capacity = 20;
    // An array of 20 0x1c-byte events, after its element count.
    u64* block = static_cast<u64*>(AllocateArray(0x238, 5));
    *block = 20;
    self->listener.entries = block + 1;
    self->listener.vtable = g_unk_7101a22858 + 2;
    self->listener_owner = nullptr;

    self->field_0x22f8 = false;
    self->field_0x22f9 = true;
    self->jump_released = false;
    self->hold = 0.0f;
    self->buffer_jump = false;
    self->buffered_jump = 0.0f;
    self->field_0x2308 = false;
    self->field_0x230c = 0.0f;
    self->field_0x2310 = false;
    self->field_0x2314 = 0.0f;
    self->field_0x2318 = 0.0f;
    self->field_0x231c = false;
    self->field_0x2320 = 0.0f;
    self->field_0x2324 = false;
    self->field_0x2325 = false;
    self->field_0x2330 = 0.0f;
    self->field_0x2334 = 0.0f;
    self->field_0x2338 = 0.0f;
    self->push = 0.0f;
    self->field_0x2340 = 0.0f;
    self->field_0x2348 = false;
    self->field_0x2349 = false;

    new (&self->buttons) UnkInputValueList_l872690();
    self->field_0x2380 = Vector3(0.0f, 0.0f, 0.0f);
    new (&self->floor_hit) UnkHit_l9df4ac();
    new (&self->hits) UnkHitList_l9df4ac();
    self->field_0x2cdc = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x2ce8 = Vector3(0.0f, 0.0f, 0.0f);
    new (&self->machine) UnkStateMachine_l9df4ac();

    fn_7100988d78(reinterpret_cast<UnkAirParams_l988d78*>(self->air));
    fn_71009b3ad0(self->field_0x2fc8);
    fn_7100991b30(reinterpret_cast<UnkFloorSlideStateData_ovb0004*>(self->floor_slide));
    fn_710098ff98(self->field_0x3420);
    fn_7100999e5c(reinterpret_cast<UnkGrappleMovement_l999e5c*>(self->grapple));
    fn_71009a0018(reinterpret_cast<UnkHangParams_l9a0018*>(self->hang));
    fn_7100991548(self->field_0x4370);
    fn_710098e660(self->field_0x44f8);
    fn_71009a3638(self->field_0x4688);
    fn_71009affbc(self->field_0x4810);
    fn_7100997878(self->field_0x4998);
    fn_71009a3fa0(self->field_0x4b20);
    fn_71009a610c(reinterpret_cast<UnkMagnetState_l9a610c*>(self->magnet_glove));
    fn_71009b3460(self->field_0x4ff0);

    self->flick_count = 0;
    self->flick_completed = 0;
    self->flick_armed = true;
    self->field_0x519c = 0.4f;
    self->field_0x51a0 = 0.4f;
    self->field_0x51a4 = false;
    self->field_0x51a5 = false;
    self->field_0x51a8 = 0.0f;
    self->field_0x51ac = 0.0f;
    self->field_0x51b0 = false;
    self->field_0x51b4 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x51c0 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x51cc = false;
    self->field_0x51cd = false;
    self->field_0x51d0 = 0.0f;
    self->field_0x51d4 = false;
    new (&self->slide_hit) UnkHit_l9df4ac();
    self->field_0x5220 = false;
    self->field_0x5228 = {nullptr, nullptr};
    self->field_0x5238 = 2;
    self->field_0x523c = 0;
    self->field_0x5240 = nullptr;
    self->field_0x5248 = {self, fn_71009f112c};
    self->field_0x5258 = 1.0f;
    fn_710002f4e4(self->timer);

    self->field_0x5310 = nullptr;
    self->field_0x5318 = nullptr;
    self->field_0x5320 = false;
    for (f32& value : self->field_0x5324)
        value = 0.0f;
    self->field_0x5344 = false;
    for (u64& value : self->field_0x5348)
        value = 0;
    self->field_0x5368 = 0;
    self->listener2.vtable = g_unk_7101a22d48 + 2;
    self->listener2.field_0x8 = 0;
    self->listener2.field_0x10 = 0;
    self->listener2.field_0x18 = 0;
    self->field_0x5390 = nullptr;
    self->field_0x5398 = false;
    fn_710002f4e4(self->timer2);

    self->field_0x5450 = nullptr;
    self->field_0x5458 = nullptr;
    self->legs[0] = nullptr;
    self->legs[1] = nullptr;
    self->field_0x5478 = nullptr;
    self->field_0x5480 = nullptr;
    self->field_0x5488 = 0;
    self->field_0x548c = -20.0f;
    for (Vector3& value : self->field_0x5490)
        value = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x54cc[0] = -10.0f;
    self->field_0x54cc[1] = 0.0f;
    self->field_0x54cc[2] = 0.0f;
    self->field_0x54cc[3] = 0.0f;
    self->field_0x54cc[4] = 0.523599f;
    self->field_0x54e0[0] = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x54e0[1] = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x54f8[0] = 30.0f;
    self->field_0x54f8[1] = 25.0f;
    self->field_0x54f8[2] = 0.0f;
    self->field_0x54f8[3] = 5.0f;
    self->field_0x54f8[4] = 25.0f;
    self->field_0x54f8[5] = -25.0f;
    self->field_0x54f8[6] = 15.0f;
    self->field_0x54f8[7] = -15.0f;
    self->field_0x54f8[8] = 15.0f;
    self->field_0x54f8[9] = -15.0f;

    self->buttons.PushBack(0x20);
    self->buttons.PushBack(1);
    self->buttons.PushBack(2);
    self->layers[0] = 9;
    self->layers[1] = 0x249;
    self->layers[2] = 0x209;
    self->field_0x5228 = {self, fn_71009f1150};
}
