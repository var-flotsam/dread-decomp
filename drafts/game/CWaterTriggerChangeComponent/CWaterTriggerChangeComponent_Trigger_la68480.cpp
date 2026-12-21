// CWaterTriggerChangeComponent unit (unit 1579 of tools/tu_map.py): starts a water change. The pools behind
// the two lazily resolved links (+0xb0, +0xf0) are switched (flag) and their levels taken as the change's
// targets; a third link (+0x160) adds what is left of another change. Names and layouts are placeholders.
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
struct UnkWaterLink {
    u8 source[0x28];
    u32 state;
    u32 pad_0x2c;
    base::CountedRef handle;
};

// The link's target, resolving the link first if it is still pending.
static inline void* Target(u8* source, u32* state, base::CountedRef* handle) {
    if (*state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(source);
            fn_710031d208(handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        *state = 2;
    }
    auto* c = static_cast<UnkCountedWater_b51*>(handle->ptr);
    return c ? c->field_0x10 : nullptr;
}

struct UnkWaterTriggerChange {
    u8 pad_0x0[0x40];
    f32 elapsed;                       // 0x40
    bool active;                       // 0x44
    u8 pad_0x45[0x13];
    UnkStruct_710024fa0c* first_comp;  // 0x58
    UnkStruct_710024fa0c* second_comp; // 0x60
    u8 pad_0x68[0x48];
    UnkWaterLink first;   // 0xb0
    u8 pad_0xe8[0x8];
    UnkWaterLink second;  // 0xf0
    u8 pad_0x128[0x8];
    UnkWaterLink chained; // 0x130
    f32 duration;         // 0x168
    u8 pad_0x16c[0x4];
    f32 endLevel;         // 0x170
    f32 secondLevel;      // 0x174
    f32 startLevel;       // 0x178
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange, duration) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange, startLevel) == 0x178, "layout");

static inline void* FirstTarget(UnkWaterTriggerChange* self) {
    return Target(self->first.source, &self->first.state, &self->first.handle);
}

static inline void* SecondTarget(UnkWaterTriggerChange* self) {
    return Target(self->second.source, &self->second.state, &self->second.handle);
}

static inline void* ChainedTarget(UnkWaterTriggerChange* self) {
    return Target(self->chained.source, &self->chained.state, &self->chained.handle);
}

static const f32 kLevelTolerance = 0.001f;
static const f32 kEpsilon = 1.1920929e-07f;

// The level at the change's current time.
static inline f32 CurrentLevel(UnkWaterTriggerChange* self) {
    f32 t = SmoothStepCubic(self->elapsed / self->duration);
    f32 start = self->startLevel;
    f32 end = self->endLevel;
    if (t >= 1.0f)
        return end;
    if (t < 0.0f)
        return start;
    f32 level = (1.0f - t) * start;
    level += t * end;
    return level;
}

// Enables the activatable component of a target and the given component.
static inline void Activate(void* target, UnkStruct_710024fa0c* comp) {
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(fn_7100899610(target)), true);
    if (comp)
        fn_710024fa0c(comp, true);
}

void fn_7100a68480(UnkWaterTriggerChange* self, bool flag) {
    if (self->active)
        self->startLevel = CurrentLevel(self);

    if (FirstTarget(self)) {
        auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(FirstTarget(self)));
        if (pool) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            if (!self->active) {
                f32 start = self->startLevel;
                f32 level = fn_7100902abc(pool);
                if (start + kLevelTolerance < level || start - kLevelTolerance > level)
                    self->startLevel = fn_7100902abc(pool);
            }
            if (void* chainedTarget = ChainedTarget(self)) {
                auto* other = reinterpret_cast<UnkWaterTriggerChange*>(fn_71005c1008(reinterpret_cast<u64>(chainedTarget)));
                if (other && other->active) {
                    f32 duration = other->duration;
                    f32 left = duration - other->elapsed;
                    f32 extra = left >= duration ? duration : left;
                    self->duration += left > 0.0f ? extra : 0.0f;
                }
            }
            self->endLevel = fn_7100909ca4(pool);
        }
        if (self->endLevel > kEpsilon)
            Activate(FirstTarget(self), self->first_comp);
    }

    if (SecondTarget(self)) {
        auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(SecondTarget(self)));
        if (pool) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            self->secondLevel = fn_7100909ca4(pool);
        }
        if (self->secondLevel > kEpsilon)
            Activate(SecondTarget(self), self->second_comp);
    }

    self->active = true;
    self->elapsed = 0.0f;
}
