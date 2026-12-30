// Constructors of two components in the CCharClassEventPropComponent unit. fn_71007dcc98 is a near
// copy of fn_7100878d24 (src/game/CCharClassActivatableComponent/CCharClassActivatableComponent.cpp):
// the component base constructor fn_71010c4148, the vtable, the member at +0x40 (fn_71007d762c),
// three cleared flags, then the post-construction virtual call (slot 3). fn_71007db53c builds a
// derived component on that one (inlined): its own vtable, two cleared ranges, two containers on the
// default allocator, then the same virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "game/UnkTU1246.h"
#include "reflected/CEventPropComponent.h"
#include "types.h"

struct UnkStateObject;

static inline void InitEventPropComponent(CEventPropComponent* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a72d70 + 2;
    fn_71007d762c(reinterpret_cast<char*>(&self->blackboard_ids));
    self->event_pending = false;
    self->event_launched = false;
    self->event_finished = false;
}

struct UnkEventPropComponent;

void fn_71007dcc98(UnkEventPropComponent* component) {
    auto* self = reinterpret_cast<CEventPropComponent*>(component);
    InitEventPropComponent(self);
    reinterpret_cast<void (*)(CEventPropComponent*)>((*reinterpret_cast<void***>(self))[3])(self);
}

struct UnkEventPropDerived : CEventPropComponent {
    void* field_0x80;
    void* field_0x88;
    void* field_0x90;
    void* field_0x98;
    u32 field_0xa0;
    u32 field_0xa4;
    base::IAllocator* field_0xa8;
    void* field_0xb0;
    s64 field_0xb8;
    u32 field_0xc0;
    bool field_0xc4;
    bool field_0xc5;
    bool field_0xc6;
    void* field_0xc8;
    void* field_0xd0;
    u32 field_0xd8;
    bool field_0xdc;
    u32 field_0xe0;
    base::IAllocator* field_0xe8;
    bool field_0xf0;
    bool field_0xf1;
};

void fn_71007db53c(UnkEventPropDerived* self) {
    InitEventPropComponent(self);
    *reinterpret_cast<void***>(self) = g_unk_7101a72ba8 + 2;
    self->field_0x80 = nullptr;
    self->field_0x88 = nullptr;
    self->field_0x90 = nullptr;
    self->field_0x98 = nullptr;
    self->field_0xa0 = 10;
    self->field_0xa4 = 14;
    self->field_0xa8 = GetDefaultAllocator();
    self->field_0xb0 = nullptr;
    self->field_0xb8 = -1;
    self->field_0xc0 = 0;
    self->field_0xc4 = false;
    self->field_0xc5 = false;
    self->field_0xc6 = false;
    self->field_0xc8 = nullptr;
    self->field_0xd0 = nullptr;
    self->field_0xd8 = 10;
    self->field_0xdc = true;
    self->field_0xe0 = 15;
    self->field_0xe8 = GetDefaultAllocator();
    self->field_0xf0 = true;
    self->field_0xf1 = true;
    reinterpret_cast<void (*)(UnkEventPropDerived*)>((*reinterpret_cast<void***>(self))[3])(self);
}
