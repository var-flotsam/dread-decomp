// CHecathonAIComponent's unit: ends the attack started at +0x147c8 (starts the plankton FX and the
// g_unk_710164a0b8 timeline id unless the stop-cone track is playing), re-arms the attack and reloads
// the delays from the tunable g_tunable_char_class_hecatho_ai_component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/CHecathonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkHecathonAI_b60.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkRefl_fn_71005aad7c;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(void*);
void fn_710080c944(char* p0);

static inline f32 Tunable_l5ab918(u32 offset) {
    return *reinterpret_cast<f32*>(reinterpret_cast<char*>(&g_tunable_char_class_hecatho_ai_component) + offset);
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
                mask.id = base::global::timeline::AllLayers().bits;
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
