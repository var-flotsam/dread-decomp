// CNailongThornsAttack's unit: the attack's update, by state (+0x50). 1 winds up and passes the progress to the
// owner's CNailongAIComponent; 2 waits, then picks the next string id or ends; 4 shoots from node to node, round
// after round, at an interval that shortens with the rounds.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNailongAIComponent.h"
#include "game/CNailongThornsAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkThornsAttack_b68a4;

// The update matches in full only with fn_710060b344 defined in this file: its call after this one (state 3) is
// a tail call only when the compiler sees that fn_710060b344 does not keep its result's address.
CStrId fn_710060b344(UnkThornsAttack_b68a4* self);

struct UnkNailongAI_b59a4;
struct UnkNailongColourAI_b67a4;
struct UnkThornsAttack_l60c720;

void fn_710060c720(UnkThornsAttack_l60c720* self);
void fn_7100620ca4(UnkNailongColourAI_b67a4* self, f32 value);

// The owner's AI when it is a CNailongAIComponent.
static inline UnkNailongAI_l60d518* NailongAI(UnkThornsAttack_l60d518* self) {
    auto* ai = static_cast<ReflectedObject*>(self->actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) ? static_cast<UnkNailongAI_l60d518*>(ai)
                                                                          : nullptr;
}

static inline void SetProgress(UnkThornsAttack_l60d518* self, f32 progress) {
    fn_7100620ca4(reinterpret_cast<UnkNailongColourAI_b67a4*>(NailongAI(self)), progress);
}

static inline void ResetAI(UnkThornsAttack_l60d518* self) {
    fn_7100621020(reinterpret_cast<UnkNailongAI_b59a4*>(NailongAI(self)));
}

static inline void ShootNode(UnkThornsAttack_l60d518* self) {
    fn_710060c720(reinterpret_cast<UnkThornsAttack_l60c720*>(self));
}

// From `from` to `to` by t, held at `to` from 1 on.
static inline f32 Ease(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    f32 rest = (1.0f - t) * from;
    return to * t + rest;
}

void fn_710060bd2c(UnkThornsAttack_l60d518* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkNailongAI_l60d518* ai = NailongAI(self);
    switch (self->state) {
    case 1:
        self->windup += dt;
        if (self->windup >= self->owner->windup_time) {
            fn_710060c1bc(self, 4);
            if (ai->field_0x148c8 != 2)
                SetProgress(self, 0.0f);
        } else {
            f32 progress = self->windup / self->owner->windup_time;
            SetProgress(self, progress);
        }
        break;
    case 2:
        self->wait += dt;
        if (self->wait >= self->owner->wait_time || !fn_710110c83c(ai) || fn_7100df5740(g_unk_7101d47310)) {
            ResetAI(self);
            fn_710060c1bc(self, 5);
        } else {
            self->id = fn_710060b344(reinterpret_cast<UnkThornsAttack_b68a4*>(self));
            if (!(CStrId::Empty() == self->id)) {
                if (ReflectedObject* object = static_cast<ReflectedObject*>(self->actor->field_0x240))
                    static_cast<UnkNailongAI_l60d518*>(object)->field_0x14699 = false;
                ResetAI(self);
                fn_710060c1bc(self, 3);
            }
        }
        break;
    case 4:
        if (ai->field_0x148c8 == 2 && self->owner->field_0x110 == 1) {
            self->step_time += dt;
            f32 interval = Ease(self->owner->slow_interval, self->owner->fast_interval,
                                static_cast<f32>(self->round) / static_cast<f32>(self->owner->rounds));
            if (self->step_time >= interval) {
                self->step_time = 0.0f;
                ShootNode(self);
                self->node = self->forward ? self->node + 1 : self->node - 1;
                if (self->forward) {
                    if (self->node >= static_cast<s32>(ai->nodes.count))
                        self->node = 0;
                } else {
                    if (self->node < 0)
                        self->node = ai->nodes.count - 1;
                }
                if (self->node == self->last_node) {
                    if (self->round == self->owner->rounds) {
                        ShootNode(self);
                        self->round = 1;
                        if (self->field_0x70) {
                            ResetAI(self);
                            fn_710060c1bc(self, 5);
                            SetProgress(self, 0.0f);
                        } else {
                            fn_710060c1bc(self, 2);
                            SetProgress(self, 0.0f);
                        }
                    } else {
                        ++self->round;
                    }
                }
            }
        }
        break;
    }
}
