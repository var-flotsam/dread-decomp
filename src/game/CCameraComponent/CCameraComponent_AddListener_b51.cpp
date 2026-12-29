// From unit 2691 of tools/tu_map.py (CCameraComponent): adds an object to the list at +0xa8 unless it
// is there already, then notifies it (vf_0x40; vf_0x48 first when it was already listed).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "game/UnkCameraListed.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkListener_71010e4804;  // a UnkCameraListed

bool fn_71010e4804(CCameraComponent* self, UnkListener_71010e4804* listener) {
    auto* obj = reinterpret_cast<UnkCameraListed*>(listener);
    if (!obj)
        return false;
    CCameraFX* effect = reinterpret_cast<CCameraFX*>(obj);
    base::LinkedList<CCameraFX*>& effects = self->effects;
    for (auto* n = effects.first; n; n = n->next) {
        if (n->value == effect) {
            obj->vf_0x48();
            obj->vf_0x40();
            return true;
        }
    }
    effects.PushBack(effect);
    obj->vf_0x40();
    return true;
}
