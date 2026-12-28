// CAbilityEnergyWave's unit: the component's ability whose definition is named `id`, or null.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "types.h"

using base::global::CStrId;

// A forward iterator over the component's abilities.
struct UnkAbilityIter_l3013ec {
    CAbility** slot;

    CAbility*& operator*() const { return *slot; }
    UnkAbilityIter_l3013ec& operator++() {
        ++slot;
        return *this;
    }
    bool operator==(const UnkAbilityIter_l3013ec& other) const { return slot == other.slot; }
    bool operator!=(const UnkAbilityIter_l3013ec& other) const { return slot != other.slot; }
};

// Holds for an ability whose definition has the name.
struct UnkAbilityIsNamed_l3013ec {
    CStrId name;

    bool operator()(const CAbility* ability) const { return ability->def->name.data == name.data; }
};

// std::find_if with the predicate by reference.
template <class Iter, class Pred>
static inline Iter FindIf_l3013ec(Iter first, Iter last, const Pred& pred) {
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

static inline UnkAbilityIter_l3013ec Begin(const CAbilityComponent* component) { return {component->begin()}; }
static inline UnkAbilityIter_l3013ec End(const CAbilityComponent* component) { return {component->end()}; }

UnkAbility* fn_71003013ec(UnkAbilitySet* set, const CStrId& id) {
    auto* component = reinterpret_cast<CAbilityComponent*>(set);
    UnkAbilityIter_l3013ec it =
        FindIf_l3013ec(Begin(component), End(component), UnkAbilityIsNamed_l3013ec{id});
    if (it == End(component))
        return nullptr;
    return reinterpret_cast<UnkAbility*>(*it);
}
