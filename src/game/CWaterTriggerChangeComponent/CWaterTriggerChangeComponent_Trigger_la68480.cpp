// CWaterTriggerChangeComponent's unit (unit 1579): starts a water change. The pools behind two lazily resolved
// links are filled or drained and take new levels; a third link adds what is left of another change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/CActorComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CWaterNozzleComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU437.h"
#include "game/UnkTU53.h"
#include "game/UnkTU883.h"
#include "types.h"

struct UnkWaterPool1396;
void fn_7100909530(UnkWaterPool1396* self);
void fn_7100909c9c(UnkWaterPool1396* self);

// A counted reference to the target's weak handle (a base::CountedRef).
struct UnkWaterTargetHandle_la68480 {
    UnkCountedWater_b51* ptr;
};

// A reference resolved from its source the first time it is needed.
struct UnkWaterLink_la68480 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u32 pad_0x34;
    UnkWaterTargetHandle_la68480 handle;  // 0x38

    // The link's target, resolving the link first if it is still pending.
    void* Target() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(reinterpret_cast<base::CountedRef*>(&handle),
                              reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        return handle.ptr ? handle.ptr->field_0x10 : nullptr;
    }
};

struct UnkWaterTriggerChange_la68480 {
    u8 pad_0x0[0x40];
    f32 elapsed;  // 0x40
    bool active;  // 0x44
    u8 pad_0x45[0x13];
    UnkStruct_710024fa0c* firstComponent;   // 0x58
    UnkStruct_710024fa0c* secondComponent;  // 0x60
    u8 pad_0x68[0x40];
    UnkWaterLink_la68480 first;    // 0xa8
    UnkWaterLink_la68480 second;   // 0xe8
    UnkWaterLink_la68480 chained;  // 0x128
    f32 duration;                  // 0x168
    u8 pad_0x16c[0x4];
    f32 endLevel;     // 0x170
    f32 secondLevel;  // 0x174
    f32 startLevel;   // 0x178

    // What is left of the change's time.
    f32 TimeLeft() const {
        f32 left = duration - elapsed;
        if (left <= 0.0f)
            return 0.0f;
        return left >= duration ? duration : left;
    }
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, duration) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, startLevel) == 0x178, "layout");

// From `start` to `end` as `t` goes from 0 to 1.
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    if (t >= 1.0f)
        return end;
    if (t < 0.0f)
        return start;
    return (1.0f - t) * start + t * end;
}

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

// Enables the target's activatable component.
static inline void Activate(void* target) {
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(fn_7100899610(target)), true);
}

void fn_7100a68480(UnkWaterTriggerChange_la68480* self, bool flag) {
    if (self->active) {
        f32 t = SmoothStepCubic(self->elapsed / self->duration);
        self->startLevel = Lerp(self->startLevel, self->endLevel, t);
    }

    if (self->first.Target()) {
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(self->first.Target()))) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            if (!self->active) {
                if (!IsNear(self->startLevel, fn_7100902abc(pool)))
                    self->startLevel = fn_7100902abc(pool);
            }
            if (self->chained.Target()) {
                auto* other = reinterpret_cast<UnkWaterTriggerChange_la68480*>(
                    fn_71005c1008(reinterpret_cast<u64>(self->chained.Target())));
                if (other && other->active)
                    self->duration += other->TimeLeft();
            }
            self->endLevel = fn_7100909ca4(pool);
        }
        if (self->endLevel > 1.1920929e-07f) {
            Activate(self->first.Target());
            if (self->firstComponent)
                fn_710024fa0c(self->firstComponent, true);
        }
    }

    if (self->second.Target()) {
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(self->second.Target()))) {
            if (flag)
                fn_7100909530(pool);
            else
                fn_7100909c9c(pool);
            self->secondLevel = fn_7100909ca4(pool);
        }
        if (self->secondLevel > 1.1920929e-07f) {
            Activate(self->second.Target());
            if (self->secondComponent)
                fn_710024fa0c(self->secondComponent, true);
        }
    }

    self->active = true;
    self->elapsed = 0.0f;
}
