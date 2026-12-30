// CThermalRoomFX: its constructor (fn_710087c0a4). The activatable part (the component base
// constructor fn_71010c4148, CActivatableComponent's vtable, the string-id list at +0x40
// (fn_71007b1528), a cleared flag and word), then its own vtable and the class-entry pass of
// base::core::CBaseObject (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "game/CCharClassActivatableComponent.h"
#include "game/CComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "reflected/CActivatableComponent.h"

struct UnkStateObject;
struct UnkNode;
extern void* g_unk_7101a7b1e0[];

struct UnkThermalRoomFX;
void fn_710087c0a4(UnkThermalRoomFX* component) {
    auto* self = reinterpret_cast<CActivatableComponent*>(component);
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    *reinterpret_cast<void***>(self) = g_unk_7101a7ac20 + 2;
    fn_71007b1528(reinterpret_cast<char*>(&self->blackboard_ids));
    self->loaded = false;
    self->activation = 0.0f;
    *reinterpret_cast<void***>(self) = g_unk_7101a7b1e0 + 2;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
