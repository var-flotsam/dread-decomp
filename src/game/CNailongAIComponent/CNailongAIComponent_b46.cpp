// A Nailong AI message handler (tools/tu_map.py: the CNailongAIComponent unit): after the base
// handler, when the message's flag (+0x20) is set and the owner's component at +0x278 is not busy,
// sets the slot colour through the owner's +0x228 chain: white with alpha cleared in state 2 (+0x148c8)
// after a second call on its +0x138, else opaque black.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU127.h"
#include "game/UnkTU253.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::math::CVector4D;

struct UnkStruct_71001436f4;

struct UnkNailongSlots_b46a2 {
    u8 pad_0x0[0x138];
    void* field_0x138;
};

struct UnkNailongModel_b46a2 {
    u8 pad_0x0[0x50];
    UnkNailongSlots_b46a2* slots;
};

struct UnkNailongAI_b46a2 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x148c8 - 0x38];
    u32 state;
};

struct UnkNailongMsg_b46a2 {
    u8 pad_0x0[0x20];
    bool flag;
};

u32 fn_71006220bc(UnkNailongAI_b46a2* self, UnkNailongMsg_b46a2* msg) {
    u32 r = fn_7101111dc8(self, msg);
    if (msg->flag) {
        void* c = self->actor->field_0x278;
        if (c && !fn_7101136308(c)) {
            if (self->state == 2) {
                CVector4D colour;
                colour.x = 1.0f;
                colour.y = 1.0f;
                colour.z = 1.0f;
                colour.w = 1.0f;
                fn_71001c287c(static_cast<UnkNailongModel_b46a2*>(self->actor->field_0x228)->slots->field_0x138, 0, 1,
                              &colour, 1);
                colour.w = 0.0f;
                fn_71001436f4(reinterpret_cast<UnkStruct_71001436f4*>(
                                  static_cast<UnkNailongModel_b46a2*>(self->actor->field_0x228)->slots),
                              1, &colour, 1);
            } else {
                UnkNailongSlots_b46a2* slots = static_cast<UnkNailongModel_b46a2*>(self->actor->field_0x228)->slots;
                CVector4D colour;
                colour.x = 0.0f;
                colour.y = 0.0f;
                colour.z = 0.0f;
                colour.w = 1.0f;
                fn_71001436f4(reinterpret_cast<UnkStruct_71001436f4*>(slots), 0, &colour, 1);
            }
        }
    }
    return r;
}
