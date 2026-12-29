// CMagmaKraidPistonPlatformComponent unit (tools/tu_map.py, the name from reflection): finds the
// "MAGNET_SURFACE" child of the object at +0x30 and tells whether its +0x30 field is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "reflected/CMagmaKraidPistonPlatformComponent.h"
#include "reflected/CMagnetSurfaceComponent.h"
#include "types.h"

struct UnkRefl_fn_71005b6320;
extern template base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71005b6320>(void*);

// The signature src/game/CMagmaKraidScenarioControllerComponent/CMagmaKraidScenarioControllerComponent_b47.cpp
// calls it with.
struct UnkMagmaKraid_b47;

bool fn_7100918ef4(UnkMagmaKraid_b47* kraid) {
    auto* self = reinterpret_cast<CMagmaKraidPistonPlatformComponent*>(kraid);
    auto* o = reinterpret_cast<CMagnetSurfaceComponent*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71005b6320>(self->entity));
    return o && o->attached_actor != nullptr;
}
