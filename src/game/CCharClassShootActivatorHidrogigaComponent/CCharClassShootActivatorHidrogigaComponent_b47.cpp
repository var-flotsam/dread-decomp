// CCharClassShootActivatorHidrogigaComponent unit (tools/tu_map.py): resolves the lazily resolved handle at
// +0x5f8 (source at +0x5c8; state at +0x5f0 is 1 until the handle takes its value and 2 after; the shape of
// CMagmaKraidScenarioControllerComponent_b45.cpp's fn_710091793c) and stores `value` at +0x2f8 of what
// fn_7100897b0c finds for the object the handle names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/CCharClassShootActivatorHidrogigaComponent.h"
#include "base/UnkDestructors.h"
#include "game/UnkShootActivatorHidrogigaComponent_7100897458.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkCountedHidrogiga_b47 : base::RefCounted {
    void* field_0x10;
};

using UnkRef = base::UnkRefPtrMember;

struct UnkHidrogigaTarget_b47 {
    u8 pad_0x0[0x2f8];
    bool field_0x2f8;
};
struct UnkHidrogigaPart_b44a2;  // CCharClassShootActivatorHidrogigaComponent_b44.cpp

void fn_7100898498(UnkShootActivatorHidrogiga_b47* object, bool value) {
    auto* self = reinterpret_cast<UnkShootActivatorHidrogigaComponent_7100897458*>(object);
    if (self->state == 1) {
        {
            UnkRef fresh = fn_7100353be8(self->field_0x5c8);
            fn_710031d208(&self->field_0x5f8, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    auto* c = static_cast<UnkCountedHidrogiga_b47*>(self->field_0x5f8.ptr);
    if (!c || !c->field_0x10)
        return;
    // the original reloads the object after the test
    if (auto* target = reinterpret_cast<UnkHidrogigaTarget_b47*>(
            fn_7100897b0c(*reinterpret_cast<void* volatile*>(&c->field_0x10))))
        target->field_0x2f8 = value;
}
