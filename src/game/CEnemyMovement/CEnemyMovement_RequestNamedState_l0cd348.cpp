// CEnemyMovement unit: takes a reference on the request's string, turns it (or the empty string) into a state id and
// asks the state machine at +0x700 for that state, which switches now unless it is busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "types.h"

u32 fn_71010cc114(const char* name);

struct UnkSharedString_l0cd348 {
    u8 pad_0x0[0x10];
    const char* text;  // 0x10
    u8 pad_0x18[0x2c];
    s32 ref_count;  // 0x44

    const char* CStr() const { return text ? text : g_empty_text; }
};

struct UnkStateRequest_l0cd348 {
    u8 pad_0x0[0x10];
    UnkSharedString_l0cd348* state_name;  // 0x10
};

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 6, 0x7fffffff> UnkMovementStates_l0cd348;

struct UnkEnemyMovement_l0cd348 {
    u8 pad_0x0[0x700];
    UnkMovementStates_l0cd348 states;  // 0x700
};
static_assert(__builtin_offsetof(UnkEnemyMovement_l0cd348, states) == 0x700, "layout");
static_assert(__builtin_offsetof(UnkMovementStates_l0cd348, pending) == 0xa4, "layout");

static inline void RequestState_l0cd348(UnkMovementStates_l0cd348* states, u32 id) {
    states->pending = id;
    if (states->busy)
        return;
    states->ApplyPending();
}

void fn_71010cd348(UnkEnemyMovement_l0cd348* self, UnkStateRequest_l0cd348* request) {
    ++request->state_name->ref_count;
    RequestState_l0cd348(&self->states, fn_71010cc114(request->state_name->CStr()));
}
