// Unit 1176 (near CCentralUnitComponent): while the state machine is in state 2 and the event's target is not
// the one held at +0x530, projects the event's position and looks for a hit among the second target's entries
// (as src/game_s2/fn_71005528fc.cpp does); when none ends the search, hands the event to the component of the
// object at +0x6d8 if it is a CEmmyAIComponent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkTarget.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkEntry {
    u8 pad_0x0[0x48];
};

struct UnkTracker {
    u8 pad_0x0[0x30];
    UnkTarget* field_0x30;
};

struct UnkSinkHandle_l773018 : base::RefCounted {
    void* field_0x10;
};

struct UnkEventPosition_l773018 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

struct UnkEvent_l773018 {
    u8 pad_0x0[0x30];
    UnkEventPosition_l773018* position;
};

struct UnkOwnerActor_l773018 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* component;
};

struct UnkOwnerLink_l773018 {
    u8 pad_0x0[0x10];
    UnkOwnerActor_l773018* actor;
};

struct UnkUnitState_l773018 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkUnit_l773018 {
    u8 pad_0x0[0x40];
    UnkUnitState_l773018* current;
    u8 pad_0x48[0x500 - 0x48];
    u8 field_0x500[0x28];
    u32 state;
    u8 pad_0x52c[4];
    base::CountedRef target;
    u8 pad_0x538[0x5b0 - 0x538];
    u8 field_0x5b0[0x28];
    s32 sinkState;
    u8 pad_0x5dc[4];
    base::CountedRef sink;
    u8 pad_0x5e8[0x6d8 - 0x5e8];
    UnkOwnerLink_l773018* owner;
};
static_assert(__builtin_offsetof(UnkUnit_l773018, state) == 0x528, "layout");
static_assert(__builtin_offsetof(UnkUnit_l773018, target) == 0x530, "layout");
static_assert(__builtin_offsetof(UnkUnit_l773018, sinkState) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkUnit_l773018, sink) == 0x5e0, "layout");
static_assert(__builtin_offsetof(UnkUnit_l773018, owner) == 0x6d8, "layout");

static inline void TakeTarget_l773018(UnkUnit_l773018* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0x500);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

static inline void TakeSink_l773018(UnkUnit_l773018* self) {
    if (self->sinkState == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->field_0x5b0);
            fn_7100234f78(&self->sink, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->sinkState = 2;
    }
}

void fn_7100773018(UnkCentralUnit* unit, void* arg) {
    auto* self = reinterpret_cast<UnkUnit_l773018*>(unit);
    auto* event = static_cast<UnkEvent_l773018*>(arg);
    if (!self->current || self->current->id != 2)
        return;
    TakeTarget_l773018(self);
    auto* held = static_cast<UnkSinkHandle_l773018*>(self->target.ptr);
    if ((held ? held->field_0x10 : nullptr) == event->position)
        return;
    TakeSink_l773018(self);
    auto* sink = static_cast<UnkSinkHandle_l773018*>(self->sink.ptr);
    if (sink && sink->field_0x10) {
        base::math::CVector2D projected;
        {
            UnkEventPosition_l773018* position = event->position;
            f32 x = position->x;
            f32 y = position->y;
            f32 z = position->z;
            base::math::CVector3D point;
            point.x = x;
            point.y = y;
            point.z = z;
            fn_710007b430(&projected, &point);
        }
        TakeSink_l773018(self);
        sink = static_cast<UnkSinkHandle_l773018*>(self->sink.ptr);
        UnkTracker* tracker = fn_710028aca8(sink ? sink->field_0x10 : nullptr);
        if (!tracker)
            return;
        UnkTarget* target = tracker->field_0x30;
        if (!target)
            return;
        if (target->vf_0x18() != 0x10 || target->field_0xb0 == 0)
            return;
        bool hit = false;
        for (UnkEntry* entry = target->field_0xa8; entry != target->field_0xa8 + target->field_0xb0; ++entry) {
            if (fn_7100116de0(entry, &projected, 0, 1, 1.0f)) {
                hit = true;
                break;
            }
        }
        if (!hit)
            return;
    }
    if (!self->owner)
        return;
    UnkOwnerActor_l773018* actor = self->owner->actor;
    if (!actor)
        return;
    base::reflection::ReflectedObject* component = actor->component;
    if (!component)
        return;
    if (fn_710009d50c(component->refl_GetDynamicClass(), fn_710053b934()))
        fn_7100558bcc(reinterpret_cast<UnkFarAI_l558bcc*>(component), reinterpret_cast<UnkFarEntity_l558bcc*>(event));
}
