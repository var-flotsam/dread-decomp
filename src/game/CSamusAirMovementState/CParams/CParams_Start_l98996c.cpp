// CSamusAirMovementState::CParams unit (tools/tu_map.py, unit 1455): builds the hang state's default params and, when
// the air state may start its move from the update's position (fn_710098aa68), hands them on to the machine
// (fn_710098ae04), unless the magnet glove takes the move over (fn_710098abc0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusAirMovementState/CParams.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkTU1455.h"
#include "types.h"

using base::math::Vector3;

struct UnkAirState_l98aa68;
struct UnkAirState_l989278;
bool fn_710098aa68(UnkAirState_l98aa68* self, void* a, void* b);
bool fn_710098abc0(UnkAirState_l989278* self, const UnkAirWords_B71a6* words, UnkAirRequest_B71a6* req, bool a,
                   bool b);

extern void* g_unk_7101a22c88[];
extern const base::math::CVector2D g_unk_710164b334 __attribute__((visibility("hidden")));

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l98996c() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkMoveParams_l98996c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkMoveParams_l98996c(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]), request(DefaultRequest_l98996c()), field_0x38(3), field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkMoveParams_l98996c) == 0x48, "layout");

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkHangParams_l98996c : UnkMoveParams_l98996c {
    Vector3 field_0x48;
    Vector3 field_0x54;
    Vector3 field_0x60;
    void* field_0x70;
    Vector3 field_0x78;
    UnkSegment2D segment;  // 0x84
    u32 field_0x98;
    u32 field_0x9c;

    UnkHangParams_l98996c()
        : UnkMoveParams_l98996c(&g_unk_7101a22c88[2]),
          field_0x48(0.0f, 0.0f, 0.0f),
          field_0x54(0.0f, 0.0f, 0.0f),
          field_0x60(0.0f, 0.0f, 0.0f),
          field_0x70(nullptr),
          field_0x78(0.0f, 0.0f, 0.0f),
          segment(g_unk_710164b334, g_unk_710164b334) {
        field_0x98 = 0xffffffff;
        field_0x9c = 0xffffffff;
    }
};
static_assert(__builtin_offsetof(UnkHangParams_l98996c, segment) == 0x84, "layout");
static_assert(sizeof(UnkHangParams_l98996c) == 0xa0, "layout");

// The update context: its first word is the frame's dt; its transform's last column is the position.
struct UnkAirUpdate_l98996c {
    u8 pad_0x0[0xb8];
    f32 transform[3][4];  // 0xb8

    Vector3 Position() const { return Vector3(transform[0][3], transform[1][3], transform[2][3]); }
};

struct UnkAirSelf_l98996c {
    void* vtable;
    UnkAirTarget_B71a6* machine;  // 0x8
};

static inline bool CanStart(UnkAirSelf_l98996c* self, Vector3&& position, UnkHangParams_l98996c* params) {
    return fn_710098aa68(reinterpret_cast<UnkAirState_l98aa68*>(self), &position, params);
}

void fn_710098996c(UnkAirState_l989278* state, const f32* dt) {
    auto* self = reinterpret_cast<UnkAirSelf_l98996c*>(state);
    const auto* update = reinterpret_cast<const UnkAirUpdate_l98996c*>(dt);
    UnkHangParams_l98996c params;
    if (!CanStart(self, update->Position(), &params))
        return;
    UnkAirRequest_B71a6 request;
    if (!fn_710098abc0(state, reinterpret_cast<const UnkAirWords_B71a6*>(&params.field_0x48), &request, false, false))
        fn_710098ae04(self->machine, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
}
