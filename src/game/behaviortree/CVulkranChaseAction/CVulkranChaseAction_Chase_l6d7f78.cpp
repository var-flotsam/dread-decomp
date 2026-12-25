// behaviortree::CVulkranChaseAction's unit (tools/tu_map.py unit 1082): once the chase is on and the owner's
// movement can take it, looks for the next goal when the AI asks for one and, when there is one, tells the
// navigation which way round to go (kind 6), called back through fn_71006d8494.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEnemyMovement.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game/behaviortree/CVulkranChaseAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

bool fn_71006d75dc(UnkVulkranChaseAction* self, void* out, bool* side);
char* fn_71006d8494(char* p0);

struct UnkVulkranOwner_l6d7f78 {
    u8 pad_0x0[0x218];
    void* movement;  // 0x218
    u8 pad_0x220[0x298 - 0x220];
    void* navigation;  // 0x298
};

struct UnkVulkranAI_l6d7f78 {
    u8 pad_0x0[0x14733];
    bool wants_goal;  // 0x14733
};

struct UnkVulkranChase_l6d7f78 {
    u8 pad_0x0[0x18];
    UnkVulkranOwner_l6d7f78* owner;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    UnkVulkranAI_l6d7f78* ai;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    bool has_goal;           // 0x48
    bool desired_clockwise;  // 0x49
    u8 pad_0x4a[2];
    f32 goal[3];  // 0x4c
    u8 pad_0x58[2];
    bool chasing;  // 0x5a
};
static_assert(__builtin_offsetof(UnkVulkranChase_l6d7f78, chasing) == 0x5a, "layout");

// The kind-6 block (vtable g_unk_7101a25fb0): which way to go, and what to call back.
struct UnkGoAroundParams_l6d7f78 {
    void** vtable;
    f32 direction[3];    // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[3];
    void* object;       // 0x20
    char* (*fn)(char*);  // 0x28
    bool has_callback;  // 0x30
    u8 pad_0x31[3];
    u32 kind;        // 0x34
    bool clockwise;  // 0x38
    bool has_clockwise;  // 0x39
};

// Whether both hold; both are read first.
static inline bool Both(bool a, bool b) {
    return a && b;
}

bool fn_71006d7f78(UnkVulkranChaseAction* self) {
    auto* chase = reinterpret_cast<UnkVulkranChase_l6d7f78*>(self);
    if (!chase->chasing)
        return true;
    void* movement = chase->owner->movement;
    void* navigation = chase->owner->navigation;
    if (fn_71010cab0c(movement) || fn_71010cc3a4(movement) == 4 || fn_71010cc3a4(movement) == 2)
        return true;
    if (chase->ai && chase->ai->wants_goal)
        chase->has_goal = fn_71006d75dc(self, chase->goal, &chase->desired_clockwise);
    if (!Both(navigation != nullptr, chase->has_goal))
        return false;

    UnkGoAroundParams_l6d7f78 params;
    params.direction[0] = 0.0f;
    params.direction[1] = 0.0f;
    params.direction[2] = 0.0f;
    params.has_direction = false;
    params.has_callback = false;
    params.object = nullptr;
    params.fn = nullptr;
    params.vtable = g_unk_7101a25fb0 + 2;
    params.kind = 6;
    params.clockwise = chase->desired_clockwise;
    params.has_clockwise = true;
    params.speed = 1.0f;
    params.has_speed = true;
    params.object = chase;
    params.fn = fn_71006d8494;
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
    return true;
}
