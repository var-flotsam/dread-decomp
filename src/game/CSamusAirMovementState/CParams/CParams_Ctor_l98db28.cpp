// CSamusAirMovementState::CParams's unit (tools/tu_map.py unit 1455): a constructor of a small message: its
// vtable, a default ActionInsertRequest (no action, the default time and start, the mask of all timeline
// layers), a kind of 3 and cleared words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l98db28 __attribute__((aligned(4)));

struct UnkAirMessage_l98db28 {
    void** vtable;
    ActionInsertRequest request;  // 0x8
    u32 kind;                     // 0x38
    UnkU64Align4_l98db28 field_0x3c;
    u32 field_0x44;
};
static_assert(sizeof(UnkAirMessage_l98db28) == 0x48, "layout");

void fn_710098db28(UnkAirMessage_l98db28* self) {
    self->vtable = &g_unk_7101a22cb8[2];
    new (&self->request) ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                             base::global::timeline::AllLayers().bits);
    self->kind = 3;
    self->field_0x3c = 0;
    self->field_0x44 = 0;
}
