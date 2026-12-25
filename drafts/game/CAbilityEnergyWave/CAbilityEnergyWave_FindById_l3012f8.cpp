// CAbilityEnergyWave unit: returns the component's ability whose definition is named `id`, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"

using base::global::CStrId;

// The abilities as the unit's callers know them.
static inline UnkAbility** AsSlot(CAbility** it) {
    return reinterpret_cast<UnkAbility**>(it);
}
static inline CAbility** AsAbilities(UnkAbility** it) {
    return reinterpret_cast<CAbility**>(it);
}
static inline bool IsNamed(UnkAbility* ability, const CStrId& key) {
    return reinterpret_cast<CAbility*>(ability)->def->name.data == key.data;
}

// The slot of the ability named `key`, or the end. The first ability is tested before the loop, as the
// original does.
static inline UnkAbility** FindSlot(UnkAbility** it, CAbility** end, CStrId key) {
    if (AsAbilities(it) != end) {
        if (IsNamed(*it, key))
            return it;
        for (++it; AsAbilities(it) != end; ++it)
            if (IsNamed(*it, key))
                return it;
    }
    return AsSlot(end);
}

UnkAbility* fn_71003012f8(UnkAbilitySet* set, const CStrId& id) {
    CAbilityComponent* self = reinterpret_cast<CAbilityComponent*>(set);
    UnkAbility** it = FindSlot(AsSlot(self->begin()), self->end(), id);
    if (it == AsSlot(self->end()))
        return nullptr;
    return *it;
}
