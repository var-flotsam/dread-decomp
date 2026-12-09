// CSamusAirMovementState::CParams's unit (tools/tu_map.py, unit 1455): builds the state's default params, looks
// for a state matching the owner's position (fn_710098aa68) and, when one is found and fn_710098abc0 does not
// take it over, passes the params on to the target (fn_710098ae04). Names and layouts are placeholders.
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/UnkDestructors.h"
#include "base/math/UnkSegment2D.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1730.h"
#include "types.h"

extern void* g_unk_7101a22c88[];
extern const base::math::CVector2D g_unk_710164b334 __attribute__((visibility("hidden")));

// The default request: no action, the default time and start, no insert flags and the all-flags mask.
static inline ActionInsertRequest DefaultRequest_l98996c() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l98996c __attribute__((aligned(4)));

// The base params (vtable g_unk_7101a22cb8); the derived class's vtable is stored once the base is built.
struct UnkAirParamsBase_l98996c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l98996c field_0x3c;
    u32 field_0x44;

    explicit UnkAirParamsBase_l98996c(void* derived_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l98996c()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = derived_vtable;
    }
};

// The block of the derived params that fn_710098abc0 fills in.
struct UnkAirTail_l98996c {
    u64 field_0x0;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u32 field_0x20;
    u64 field_0x28;
    u64 field_0x30;

    UnkAirTail_l98996c()
        : field_0x0(0), field_0x8(0), field_0x10(0), field_0x18(0), field_0x20(0), field_0x28(0), field_0x30(0) {}
};
static_assert(sizeof(UnkAirTail_l98996c) == 0x38, "layout");

// The params with vtable g_unk_7101a22c88.
struct UnkAirParams_l98996c : UnkAirParamsBase_l98996c {
    UnkAirTail_l98996c tail;  // 0x48
    u32 field_0x80;
    UnkSegment2D segment;  // 0x84
    u32 field_0x9c;

    UnkAirParams_l98996c()
        : UnkAirParamsBase_l98996c(reinterpret_cast<char*>(g_unk_7101a22c88) + 0x10), tail(), field_0x80(0),
          segment(g_unk_710164b334, g_unk_710164b334) {
        segment.field_0x14 = 0xffffffff;
        field_0x9c = 0xffffffff;
    }
};
static_assert(__builtin_offsetof(UnkAirParams_l98996c, segment) == 0x84, "layout");
static_assert(sizeof(UnkAirParams_l98996c) == 0xa0, "layout");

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

void fn_71009a609c(UnkAirRequest_B71a6* self);
inline UnkAirRequest_B71a6::UnkAirRequest_B71a6() { fn_71009a609c(this); }

// The owner's position, as three words.
struct UnkAirPosition_l98996c {
    u32 x, y, z;
};

struct UnkAirOwner_l98996c {
    u8 pad_0x0[0xc4];
    u32 x;  // 0xc4
    u8 pad_0xc8[0xd4 - 0xc8];
    u32 y;  // 0xd4
    u8 pad_0xd8[0xe4 - 0xd8];
    u32 z;  // 0xe4
};

struct UnkAirState_l98996c {
    void* vtable;
    UnkAirTarget_B71a6* target;  // 0x8
};

bool fn_710098aa68(UnkAirState_l98996c* self, const UnkAirPosition_l98996c* position, UnkAirParams_l98996c* params);
bool fn_710098abc0(UnkAirState_l98996c* self, UnkAirTail_l98996c* tail, UnkAirRequest_B71a6* request, s32 a, s32 b);

void fn_710098996c(UnkAirState_l98996c* self, UnkAirOwner_l98996c* owner) {
    UnkAirParams_l98996c params;
    {
        u32 x = owner->x, y = owner->y, z = owner->z;
        UnkAirPosition_l98996c position;
        position.x = x;
        position.y = y;
        position.z = z;
        if (!fn_710098aa68(self, &position, &params))
            return;
    }
    UnkAirRequest_B71a6 request;
    if (!fn_710098abc0(self, &params.tail, &request, 0, 0))
        fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
