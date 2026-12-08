// CHecathonAIComponent's unit: ends the attack started at +0x147c8 (starts the plankton FX and the
// g_unk_710164a0b8 timeline id unless the stop-cone track is playing), re-arms the attack and reloads
// the delays from the tunable g_unk_71726e8d00. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkHecathonKey_b60;
extern UnkHecathonKey_b60 g_unk_710164a0b8;  // reached through the GOT

struct UnkHecathonAI_b60 {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x10];
    UnkActor* owner;
    u8 pad_0x38[0x14764 - 0x38];
    f32 field_0x14764;
    f32 field_0x14768;
    f32 field_0x1476c;
    f32 field_0x14770;
    f32 field_0x14774;
    f32 field_0x14778;
    u8 pad_0x1477c[0x147a4 - 0x1477c];
    f32 field_0x147a4;
    u8 pad_0x147a8[0x147b8 - 0x147a8];
    u32 field_0x147b8;
    u8 pad_0x147bc[0x147c8 - 0x147bc];
    bool field_0x147c8;
    u8 pad_0x147c9[3];
    bool field_0x147cc;
    u8 pad_0x147cd;
    bool field_0x147ce;
    u8 pad_0x147cf;
    bool active;
    bool field_0x147d1;
    u8 pad_0x147d2;
    bool field_0x147d3;
};

struct UnkRefl_fn_71005aad7c;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(void*);
void fn_710080c944(char* p0);
bool fn_71005ab190(UnkHecathonAI_b60* self);
void fn_71005ab414(UnkHecathonAI_b60* self, bool);

static inline f32 Tunable_l5ab918(u32 offset) {
    return *reinterpret_cast<f32*>(reinterpret_cast<char*>(&g_unk_71726e8d00) + offset);
}

static inline bool StopConePlaying(void* charClass) {
    return fn_710117b348(static_cast<UnkAnimationComponent*>(charClass), fn_7100c50d58());
}

void fn_71005ab918(UnkHecathonAI_b60* self) {
    if (self->field_0x147c8) {
        void* charClass = self->owner->field_0x220;
        auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
        if (charClass && timeline && !StopConePlaying(charClass)) {
            if (!self->field_0x147d1) {
                self->field_0x147d1 = true;
                fn_710080c944(reinterpret_cast<char*>(
                    base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(self->field_0x18)));
            }
            if (!self->field_0x147d3) {
                self->field_0x147d3 = true;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = UnkAll_SpitSend().value;
                fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a0b8), &mask.id, false,
                              -1.0f);
            }
        }
        self->field_0x147a4 = 1.0f;
        self->field_0x147c8 = false;
        self->field_0x147b8 = 0;
        if (!self->field_0x147cc && !self->field_0x147ce) {
            bool ready = fn_71005ab190(self);
            bool flag_0x147ce = self->field_0x147ce;
            self->field_0x147cc = ready;
            if ((charClass && ready) && 0 == flag_0x147ce && !StopConePlaying(charClass))
                fn_71005ab414(self, false);
        } else {
            if (self->field_0x147cc)
                self->field_0x147ce = true;
            self->field_0x147cc = true;
        }
        if (self->field_0x1476c == 0.0f)
            self->field_0x1476c = Tunable_l5ab918(0x2c);
        self->field_0x14768 = Tunable_l5ab918(0x28);
    }
    self->field_0x14764 = Tunable_l5ab918(0x24);
}
