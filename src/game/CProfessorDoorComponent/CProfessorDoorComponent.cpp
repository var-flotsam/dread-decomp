// CProfessorDoorComponent: its constructor (fn_71007ddd8c). The component base constructor
// fn_71010c4148, the base class's vtable, the string-id list at +0x40 (fn_71007d762c), three cleared
// flags at +0x78, then its own vtable and the class-entry pass of base::core::CBaseObject
// (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CComponent.h"
#include "game/CEmmyWakeUpComponent.h"
#include "reflected/CEventPropComponent.h"

struct UnkStateObject;
struct UnkNode;
extern void* g_unk_7101a72ff8[];

struct UnkProfessorDoorComponent;

void fn_71007ddd8c(UnkProfessorDoorComponent* component) {
    auto* self = reinterpret_cast<CEventPropComponent*>(component);
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a72d70 + 2;
    fn_71007d762c(reinterpret_cast<char*>(&self->blackboard_ids));
    self->event_pending = false;
    self->event_launched = false;
    self->event_finished = false;
    *reinterpret_cast<void***>(self) = g_unk_7101a72ff8 + 2;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
