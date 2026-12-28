// Unit 2666 Lua binding: fills a property table with the selected ability's name and, for every ability of
// the ability component, whether it is activated, unlocked and affordable with the special energy, plus the
// number of unlocked abilities.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>
#include "base/global/CStrId.h"
#include "game/CAbilityLayout.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;
struct UnkEnergy_b0164;
UnkEnergy_b0164* fn_7100df55c8(UnkGameManager* self);
const CStrId& fn_71003010c4(CAbilityComponent* self);

// States 0 and 1 are the ones of an ability not unlocked yet.
static inline bool IsUnlocked(const CAbility* ability) {
    return static_cast<u32>(ability->State()) >= 2;
}

s32 fn_710107bf80(lua_State* L) {
    CAbilityComponent* component = static_cast<CAbilityComponent*>(fn_7100df5440(g_unk_7101d47310));
    if (!component)
        return 0;
    PropertyBag bag;
    CStrId selected = fn_71003010c4(component);
    fn_710050e4dc(&bag, CStrId("SelectedId", true), selected.Text());
    u32 count = component->abilities.count;
    s32 unlocked = 0;
    for (u32 i = 0; i < count; ++i) {
        CAbility* ability = component->abilities.data[i];
        char text[256];
        // Only the state is guarded against an empty slot: the original reads the definition either way.
        bool activated;
        const UnkAbilityDef* def;
        if (ability) {
            activated = ability->State() == 6;
            def = ability->def;
        } else {
            activated = false;
            def = ability->def;
        }
        sprintf(text, "%sActivated", def->name.Text());
        fn_710050f4ac(&bag, CStrId(text, true), activated);
        sprintf(text, "%sIsUnlocked", ability->def->name.Text());
        fn_710050f4ac(&bag, CStrId(text, true), IsUnlocked(ability));
        sprintf(text, "%sHasEnoughSE", ability->def->name.Text());
        f32 energy = 0.0f;
        if (fn_7100dec788(g_unk_7101d47310)) {
            if (UnkEnergy_b0164* life = fn_7100df55c8(g_unk_7101d47310))
                energy = fn_7100a1ff18(reinterpret_cast<UnkLifeComponent*>(life));
        }
        f32 cost = ability->Virtual<f32>(0xc0);
        cost = !(cost < 1e-5f) ? cost : 1e-5f;
        bool enough = energy >= cost;
        fn_710050f4ac(&bag, CStrId(text, true), enough);
        if (IsUnlocked(ability))
            ++unlocked;
        fn_7100aa3b9c(&bag, CStrId("NumUnlockedAbilities", true), unlocked);
    }
    return fn_71010c0b40(L, "t", &bag);
}
