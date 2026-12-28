// From unit 2691 of tools/tu_map.py (CCameraComponent): adds an object to the list at +0xa8 unless it
// is there already, then notifies it (vf_0x40; vf_0x48 first when it was already listed).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkListener_71010e4804 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
};

bool fn_71010e4804(CCameraComponent* self, UnkListener_71010e4804* obj) {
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
