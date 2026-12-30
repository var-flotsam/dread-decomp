// Constructor of a component in the CCharClassActivatableComponent unit: the component base
// constructor fn_71010c4148, the vtable, the string-id list at +0x40 (fn_71007b1528), a cleared flag
// and word, then the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassActivatableComponent.h"
#include "game/CComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "reflected/CActivatableComponent.h"

struct UnkStateObject;

struct UnkActivatableComponent;
void fn_7100878d24(UnkActivatableComponent* component) {
    auto* self = reinterpret_cast<CActivatableComponent*>(component);
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a7ac20 + 2;
    fn_71007b1528(reinterpret_cast<char*>(&self->blackboard_ids));
    self->loaded = false;
    self->activation = 0.0f;
    reinterpret_cast<void (*)(CActivatableComponent*)>((*reinterpret_cast<void***>(self))[3])(self);
}
