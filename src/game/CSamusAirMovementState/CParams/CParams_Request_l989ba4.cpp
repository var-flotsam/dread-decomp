// CSamusAirMovementState::CParams unit (tools/tu_map.py, unit 1455): builds a request, asks fn_710098abc0
// with the update context's three words at +0xc4/+0xd4/+0xe4 and, when that holds, passes the request on
// (fn_710098ae04). Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1455.h"
#include "types.h"

struct UnkAirRequest_B71a6 {
    void* vtable;
    u8 pad_0x8[0x80 - 0x8];
    base::UnkRefPtrMember ref_0x80;
    base::UnkRefPtrMember ref_0x88;
    u8 pad_0x90[0xa0 - 0x90];
    u64 value;

    UnkAirRequest_B71a6();
    ~UnkAirRequest_B71a6() {
        vtable = reinterpret_cast<char*>(g_unk_7101a874f0) + 0x10;
    }
};

struct UnkAirWords_B71a6 {
    u32 a, b, c;
};

struct UnkAirMachine_l989278 {
    u8 pad_0x0[0xa4];
    s32 state;  // 0xa4
};

struct UnkAirGrab_l989278 {
    u8 pad_0x0[0x134];
    s32 state;  // 0x134
    u8 pad_0x138[0x178 - 0x138];
    bool active;  // 0x178
};

struct UnkAirOwner_l989278 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAirGrab_l989278* grab;  // 0x2a8
};

struct UnkAirMovement_l989278 {
    u8 pad_0x0[0x1dc];
    f32 speed_y;  // 0x1dc
    u8 pad_0x1e0[0x7e4 - 0x1e0];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2325 - 0x7e5];
    bool field_0x2325;
};

struct UnkAirConfig_l989278 {
    u8 pad_0x0[0xd8];
    f32 field_0xd8;
};

struct UnkAirState_l989278 {
    void** vtable;
    UnkAirMachine_l989278* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkAirOwner_l989278* owner;  // 0x30
    UnkAirMovement_l989278* movement;  // 0x38
    UnkAirConfig_l989278* config;  // 0x40
    u8 pad_0x48[0x190 - 0x48];
    f32 field_0x190;
    f32 field_0x194;
    f32 field_0x198;
    f32 field_0x19c;
    u8 pad_0x1a0[0x20c - 0x1a0];
    f32 field_0x20c;
};
static_assert(__builtin_offsetof(UnkAirState_l989278, field_0x20c) == 0x20c, "layout");

// The update context: its first word is the frame's dt; three words further on are read here.
struct UnkAirUpdate_l989ba4 {
    f32 dt;
    u8 pad_0x4[0xc4 - 0x4];
    u32 field_0xc4;
    u8 pad_0xc8[0xd4 - 0xc8];
    u32 field_0xd4;
    u8 pad_0xd8[0xe4 - 0xd8];
    u32 field_0xe4;
};

struct UnkAirTarget_B71a6;

void fn_71009a609c(UnkAirRequest_B71a6* self);
inline UnkAirRequest_B71a6::UnkAirRequest_B71a6() { fn_71009a609c(this); }
bool fn_710098abc0(UnkAirState_l989278* self, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, s32 a,
                   s32 b);

void fn_7100989ba4(UnkAirState_l989278* self, const f32* dt) {
    const auto* update = reinterpret_cast<const UnkAirUpdate_l989ba4*>(dt);
    UnkAirRequest_B71a6 req;
    u32 a = update->field_0xc4, b = update->field_0xd4, c = update->field_0xe4;
    UnkAirWords_B71a6 words;
    words.a = a;
    words.b = b;
    words.c = c;
    if (fn_710098abc0(self, &words, &req, 0, 0))
        fn_710098ae04(reinterpret_cast<UnkAirTarget_B71a6*>(self->machine), &req);
}
