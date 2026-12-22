// CWaterTriggerChangeComponent's unit (unit 1579): starts a water change. The pools behind two lazily resolved
// links are filled or drained and take new levels; a third link adds what is left of another change.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "game/CActorComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CWaterNozzleComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU437.h"
#include "game/UnkTU53.h"
#include "game/UnkTU883.h"
#include "types.h"

struct UnkWaterPool1396;
void fn_7100909530(UnkWaterPool1396* self);
void fn_7100909c9c(UnkWaterPool1396* self);
f32 fn_7100909ca4(UnkWaterPool1396* self);

// A reference resolved from its source the first time it is needed.
struct UnkWaterLink_la68480 {
    u8 source[0x28];
    u32 state;  // 0x28
    u32 pad_0x2c;
    base::CountedRef handle;  // 0x30
};

struct UnkWaterTriggerChange_la68480 {
    u8 pad_0x0[0x40];
    f32 elapsed;  // 0x40
    bool active;  // 0x44
    u8 pad_0x45[0x13];
    UnkStruct_710024fa0c* firstComponent;   // 0x58
    UnkStruct_710024fa0c* secondComponent;  // 0x60
    u8 pad_0x68[0x48];
    UnkWaterLink_la68480 first;  // 0xb0
    u8 pad_0xe8[0x8];
    UnkWaterLink_la68480 second;  // 0xf0
    u8 pad_0x128[0x8];
    UnkWaterLink_la68480 chained;  // 0x130
    f32 duration;                  // 0x168
    u8 pad_0x16c[0x4];
    f32 endLevel;     // 0x170
    f32 secondLevel;  // 0x174
    f32 startLevel;   // 0x178
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, duration) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, startLevel) == 0x178, "layout");

// The link's target, resolving the link first if it is still pending.
template <UnkWaterLink_la68480 UnkWaterTriggerChange_la68480::*Link>
static inline void* Target(UnkWaterTriggerChange_la68480* self) {
    if ((self->*Link).state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8((self->*Link).source);
            fn_710031d208(&(self->*Link).handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        (self->*Link).state = 2;
    }
    auto* c = static_cast<UnkCountedWater_b51*>((self->*Link).handle.ptr);
    return c ? c->field_0x10 : nullptr;
}

// The level at the change's current time.
static inline f32 CurrentLevel(UnkWaterTriggerChange_la68480* self) {
    f32 t = SmoothStepCubic(self->elapsed / self->duration);
    f32 end = self->endLevel;
    if (t >= 1.0f)
        return end;
    f32 start = self->startLevel;
    if (t < 0.0f)
        return start;
    f32 level = (1.0f - t) * start;
    level += t * end;
    return level;
}

static inline bool IsNear(f32 a, f32 b) {
    return a + 0.001f >= b && a - 0.001f <= b;
}

// Enables the target's activatable component and the given one.
static inline void Activate(void* target, UnkStruct_710024fa0c* component) {
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(fn_7100899610(target)), true);
    if (component)
        fn_710024fa0c(component, true);
}

void fn_7100a68480(UnkWaterTriggerChange_la68480* self, bool flag) {
    if (self->active)
        self->startLevel = CurrentLevel(self);

    if (Target<&UnkWaterTriggerChange_la68480::first>(self)) {
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(Target<&UnkWaterTriggerChange_la68480::first>(self)))) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            if (!self->active) {
                if (!IsNear(self->startLevel, fn_7100902abc(pool)))
                    self->startLevel = fn_7100902abc(pool);
            }
            if (Target<&UnkWaterTriggerChange_la68480::chained>(self)) {
                auto* other = reinterpret_cast<UnkWaterTriggerChange_la68480*>(
                    fn_71005c1008(reinterpret_cast<u64>(Target<&UnkWaterTriggerChange_la68480::chained>(self))));
                if (other && other->active) {
                    f32 duration = other->duration;
                    f32 left = duration - other->elapsed;
                    f32 capped = left >= duration ? duration : left;
                    self->duration += !(left <= 0.0f) ? capped : 0.0f;
                }
            }
            self->endLevel = fn_7100909ca4(pool);
        }
        if (self->endLevel > 1.1920929e-07f)
            Activate(Target<&UnkWaterTriggerChange_la68480::first>(self), self->firstComponent);
    }

    if (Target<&UnkWaterTriggerChange_la68480::second>(self)) {
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(Target<&UnkWaterTriggerChange_la68480::second>(self)))) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            self->secondLevel = fn_7100909ca4(pool);
        }
        if (self->secondLevel > 1.1920929e-07f)
            Activate(Target<&UnkWaterTriggerChange_la68480::second>(self), self->secondComponent);
    }

    self->active = true;
    self->elapsed = 0.0f;
}
