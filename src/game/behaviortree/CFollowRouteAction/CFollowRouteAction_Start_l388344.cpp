// behaviortree::CFollowRouteAction's unit (tools/tu_map.py unit 485): fn_7100388344 hands the owner's AI
// navigation a kind-7 parameter block aimed at the route target's path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAIComponent.h"
#include "game/UnkTU365.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game_s2/UnkParams7.h"
#include "types.h"

// What fn_7100382150 finds for the target actor: its path starts at +0x30.
struct UnkRoutePathHolder_l388344 {
    u8 pad_0x0[0x30];
    u8 path[1];  // 0x30
};

// The route target handle the AI's part (+0x1350) resolves to.
struct UnkRouteTarget_l388344 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkRouteAI_l388344 {
    u8 pad_0x0[0x1350];
    u8 part[1];  // 0x1350
    u8 pad_0x1351[0x13b8 - 0x1351];
    u32 field_0x13b8;
};

struct UnkRouteOwner_l388344 {
    u8 pad_0x0[0x240];
    UnkRouteAI_l388344* ai;  // 0x240
};

struct UnkFollowRouteAction_l388344 {
    u8 pad_0x0[0x18];
    UnkRouteOwner_l388344* owner;  // 0x18
};

// CLEANUP(steering): fixed-store: the parameter block's zeroed runs written as single wide stores
void fn_7100388344(UnkFollowRouteAction_l388344* self) {
    UnkRouteOwner_l388344* owner = self->owner;
    if (!owner)
        return;
    UnkRouteAI_l388344* ai = owner->ai;
    if (!ai)
        return;
    UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai));
    if (!navigation)
        return;
    UnkRouteTarget_l388344* target =
        reinterpret_cast<UnkRouteTarget_l388344*>(*fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(ai->part)));
    if (!target || !target->actor)
        return;
    UnkRoutePathHolder_l388344* holder = reinterpret_cast<UnkRoutePathHolder_l388344*>(fn_7100382150(target->actor));

    // The block's defaults, then this move's values; field_0x38 is unset in the original.
    UnkParams7 params;
    __builtin_memset(params.field_0x8, 0, sizeof(params.field_0x8));
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, sizeof(params.field_0x20));
    params.field_0x30 = 0;
    params.vtable = &g_unk_7101a265a8[2];
    params.field_0x40 = 0;
    params.field_0x50 = 0;
    params.field_0x58 = 0;
    params.field_0x5a = 0;
    params.field_0x5c = 0;
    params.field_0x5e = 0;
    params.field_0x64 = 0;
    params.field_0x98 = 0;
    params.field_0x78 = 0;
    params.field_0x34 = 7;
    params.field_0x90 = 0;
    __builtin_memset(params.field_0x68, 0, sizeof(params.field_0x68));
    __builtin_memset(params.field_0x80, 0, sizeof(params.field_0x80));
    params.field_0x5d = 1;
    params.field_0x5e = 1;
    params.field_0x18 = 1.0f;
    params.field_0x1c = 1;
    params.field_0x59 = 1;
    params.field_0x5a = 1;
    params.field_0x48 = holder->path;
    params.field_0x50 = 1;
    params.field_0x54 = ai->field_0x13b8;
    params.field_0x58 = 1;
    fn_71006f4b0c(navigation, &params, 1);
}
