#pragma once

// What the life components' headers need beyond the reflected types: the callbacks a life component tells of
// what happens to it. No RTTI, reflected type or string names any of them; the names are inferred from use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

class CActor;
class DamageRequest;

// What the callbacks of CLifeComponent's `on_life_set` get, by value: the life as set, changed or not, and whether
// it went up (built by the life's setter, fn_7101160278, and handed out by fn_710116179c; fn_7101165180 always
// says not).
struct LifeChange {
    f32 life;
    bool increased;
};
static_assert(sizeof(LifeChange) == 0x8, "LifeChange layout");

using LifeChangeCallback = base::DeferredCallback<LifeChange>;
// The callbacks of `on_dead` get the owner (fn_7100874460).
using ActorCallback = base::DeferredCallback<CActor*>;

// One function a life component asks or tells about a hit, with the context it was given: CBasicLifeComponent,
// CDemolitionBlockLifeComponent and CItemLifeComponent call one at +0x248 from slot 0x1e0 (fn_71008a4090,
// fn_71008c86c8, fn_71008e22c8) and return its result, and CBasicLifeComponent one at +0x258 from slot 0x1c0,
// when it dies (fn_71008a3e64), whose result it ignores. Null when nobody asked.
struct HitCallback {
    void* context;
    u32 (*fn)(void* context, const DamageRequest* request);
};
static_assert(sizeof(HitCallback) == 0x10, "HitCallback layout");
