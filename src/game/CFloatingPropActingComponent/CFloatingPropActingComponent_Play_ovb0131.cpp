// CFloatingPropActingComponent's unit (tools/tu_map.py unit 1253): plays the animation 0xebbf0dc6e95286de on
// the object at +0x40 (its +0x10) through fn_7101176ea8 with key 0x459ee01c881801a, a random start (a
// fraction in [0, 1]) and the mask of all timeline layers, then sets the flag at +0x9c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "types.h"

extern "C" int rand();

struct UnkStruct_7101176ea8;
struct UnkRequest_7101176ea8;

struct UnkFloatingPropHolder_ovb0131 {
    u8 pad_0x0[0x10];
    UnkStruct_7101176ea8* animation;  // 0x10
};

struct UnkFloatingProp_ovb0131 {
    u8 pad_0x0[0x40];
    UnkFloatingPropHolder_ovb0131* holder;  // 0x40
    u8 pad_0x48[0x54];
    bool playing;  // 0x9c
};

void CFloatingPropActingComponent_PlayAnimation(UnkFloatingProp_ovb0131* self) {
    ActionInsertRequest req(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                            base::global::timeline::AllLayers().bits);
    req.action = 0xebbf0dc6e95286deull;
    // A random start: an absolute fraction in [0, 1].
    f32 start = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    req.start.origin = kAnimTimeAbsolute;
    req.start.unit = kAnimTimeFraction;
    req.start.value = start;
    UnkStruct_7101176ea8* animation = self->holder ? self->holder->animation : nullptr;
    CAnimationComponent_SendActionRequestRecordToTrack(animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&req), 0x459ee01c881801aull);
    self->playing = true;
}
