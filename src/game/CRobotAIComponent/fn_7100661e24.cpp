// CRobotAIComponent's unit: runs the base step; when it gives 0, answers 0 if the event's owner AI is a
// CEmmyAIComponent and the event carries one of a set of flags, else 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkSluggerEvent_l661e24;
struct UnkEventAI_l661e24 {
    virtual const base::reflection::CClass* vf_0x0();
};
struct UnkEventActor_l661e24 {
    u8 pad_0x0[0x240];
    UnkEventAI_l661e24* ai;
};
struct UnkEventLink_l661e24 {
    u8 pad_0x0[0x10];
    UnkEventActor_l661e24* actor;
};
struct UnkSluggerEvent {
    u8 pad_0x0[0x8];
    UnkEventLink_l661e24* link;
    u8 pad_0x10[0xb4 - 0x10];
    u32 flags;
};

// As its caller (src/game/CAutsharpAIComponent/CAutsharpAIComponent_Patrol_ovb0117.cpp) declares it.
struct UnkAutsharpAI_b0117;

// An event with one of these flags gets the base step's answer.
constexpr u32 kBaseAnswerFlags = 0x2a05d6fe;

// Whether the event's owner AI is a CEmmyAIComponent.
static inline bool FromEmmy(UnkSluggerEvent* event) {
    if (event->link && event->link->actor) {
        UnkEventAI_l661e24* ai = event->link->actor->ai;
        return ai && fn_710009d50c(ai->vf_0x0(), fn_710053b934());
    }
    return false;
}

// CLEANUP(steering): the flags are tested here again, after the caller's test: only the bytes ask for the second test.
static inline u32 AnswerEvent(UnkSluggerEvent* event, u32 result, bool from_emmy) {
    u32 answer = 2;
    if (event->flags & kBaseAnswerFlags)
        answer = result;
    else if (from_emmy)
        answer = 0;
    return answer;
}

s32 fn_7100661e24(UnkAutsharpAI_b0117* ai, void* message) {
    UnkSluggerAI* self = reinterpret_cast<UnkSluggerAI*>(ai);
    UnkSluggerEvent* event = static_cast<UnkSluggerEvent*>(message);
    u32 result = fn_7101105e44(self, event);
    const bool from_emmy = !result && FromEmmy(event);
    if (result || event->flags & kBaseAnswerFlags)
        return result;
    return AnswerEvent(event, result, from_emmy);
}
