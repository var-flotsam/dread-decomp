// CScenario unit: flushes the scenario's actor lists, then empties the bound-object maps of its three layers,
// detaching each attached object from its map and removing it from the game manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "game/UnkBoundMap_b260.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenario.h"
#include "game/UnkTU2553.h"
#include "types.h"

void CScenario_ClearActorLists(UnkScenario* self);

// Detaches the objects still attached to the map and removes them from the game manager.
static inline void ReleaseObjects(UnkBoundMap_b260* self) {
    for (auto* node = self->map.first; node; node = node->next) {
        UnkBoundObject_b260* object = node->value;
        if (object->detached)
            continue;
        if (object->owner == self)
            object->owner = nullptr;
        fn_7100debc28(g_unk_7101d47310, reinterpret_cast<UnkRemovedValue_b60*>(object));
    }
}

void fn_71011a19a4(void* scenario) {
    UnkScenario* self = static_cast<UnkScenario*>(scenario);
    CScenario_ClearActorLists(self);
    for (UnkLinkSets_l25bda0& layer : self->field_0x20) {
        for (UnkBoundMap_b260 *it = layer.field_0x8.values, *end = it + layer.field_0x8.count; it != end; ++it)
        {
            ReleaseObjects(it);
            it->map.Clear();
        }
    }
}
