// CWaterTriggerChangeComponent's unit (unit 1579): starts a water change. The pools behind two lazily resolved
// links are filled or drained and take new levels; a third link adds what is left of another change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CWaterNozzleComponent.h"
#include "game/UnkTU53.h"
#include "game/UnkTU883.h"
#include "game/UnkWaterTriggerChange_la68480.h"
#include "types.h"

struct UnkWaterPool1396;
void fn_7100909530(UnkWaterPool1396* self);
void fn_7100909c9c(UnkWaterPool1396* self);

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
