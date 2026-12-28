// CAnimatedCameraCtrl unit (tools/tu_map.py unit 2692): starts the camera: clears the flags, takes the
// sub-area manager's current name and enables it, then, with an animation, starts its blend and runs the start
// script and callback, else runs the end step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkMask.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

struct UnkManager;

struct UnkSubarea_l0e8998 {
    CStrId name;
};

struct UnkSubareaManager_l0e8998 {
    u8 pad_0x0[0x3f0];
    UnkSubarea_l0e8998* current;  // 0x3f0

    const CStrId& CurrentName() { return current ? current->name : g_empty_str_id; }
};

static inline void* SubareaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

struct UnkCamCallback_l0e8998 {
    void* arg;
    void (*fn)(void* arg);
};

struct UnkAnimatedCameraBegin_l0e8998 {
    u8 pad_0x0[0x9c];
    s32 field_0x9c;
    u8 pad_0xa0[0x4];
    u32 field_0xa4;
    u8 pad_0xa8[0x1c];
    f32 field_0xc4;
    u8 pad_0xc8[0x198];
    f32 field_0x260;
    u8 pad_0x264[0x44];
    void* field_0x2a8;
    u8 pad_0x2b0[0x30];
    base::global::CRntString field_0x2e0;
    u8 pad_0x310[0x98];
    UnkCamCallback_l0e8998 on_start;  // 0x3a8
    u8 pad_0x3b8[0xe0];
    u8 field_0x498;
    u8 pad_0x499[0x43];
    s32 field_0x4dc;
    u8 pad_0x4e0[0x30];
    CStrId field_0x510;
    bool field_0x518;
    u8 pad_0x519[0x33];
    bool field_0x54c;
    u8 pad_0x54d[0x33];
    bool field_0x580;
    u8 pad_0x581[0x3];
    u32 field_0x584[3];
    u8 pad_0x590[0x10];
    CStrId field_0x5a0;

    void StartBlend(s32 state, f32 weight) {
        field_0x9c = state;
        field_0xa4 = 0;
        field_0xc4 = weight;
    }
};
static_assert(__builtin_offsetof(UnkAnimatedCameraBegin_l0e8998, on_start) == 0x3a8, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCameraBegin_l0e8998, field_0x5a0) == 0x5a0, "layout");

struct UnkAnimatedCameraEnd_b0101;
struct UnkAnimatedCameraStart_b0101;
void fn_71010e8ff8(UnkAnimatedCameraEnd_b0101* self);

// CLEANUP(steering): fixed-store: the callback pair cleared as one block, its address kept across the call
void fn_71010e8998(UnkAnimatedCameraStart_b0101* camera) {
    auto* self = reinterpret_cast<UnkAnimatedCameraBegin_l0e8998*>(camera);
    self->field_0x518 = false;
    self->field_0x54c = false;
    self->field_0x580 = false;
    self->field_0x584[0] = 0;
    self->field_0x584[1] = 0;
    self->field_0x584[2] = 0;
    self->field_0x260 = 0.01f;
    self->field_0x5a0 = static_cast<UnkSubareaManager_l0e8998*>(SubareaManager())->CurrentName();
    if (self->field_0x5a0.data != &g_string_pool->empty)
        fn_7100eed3a4(SubareaManager(), &self->field_0x5a0, UnkMaskOf<UnkSubAreaMaskTag>::All(), true);
    if (self->field_0x510.data != &g_string_pool->empty && self->field_0x510.data != g_empty_str_id.data)
        self->field_0x510 = g_empty_str_id;
    if (self->field_0x2a8) {
        u8 ended = self->field_0x498;
        self->field_0x4dc = ended ^ 1;
        if (ended == 0)
            self->StartBlend(2, 0.0f);
        else
            self->StartBlend(1, 1.0f);
        if (self->field_0x2e0.data && *self->field_0x2e0.data) {
            const char* args = g_empty_rnt_string.data;
            fn_7100000790(self->field_0x2e0.data, args ? args : g_empty_text);
        }
        if (self->on_start.fn) {
            self->on_start.fn(self->on_start.arg);
            __builtin_memset(&self->on_start, 0, sizeof(self->on_start));
        }
    } else {
        fn_71010e8ff8(reinterpret_cast<UnkAnimatedCameraEnd_b0101*>(self));
    }
}
