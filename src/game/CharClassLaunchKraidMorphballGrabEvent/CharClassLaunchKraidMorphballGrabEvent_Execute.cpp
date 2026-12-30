// CharClassLaunchKraidMorphballGrabEvent (unit 1808 of tools/tu_map.py, the name from reflection):
// finds the entity named by the unit's string id (g_unk_7172770220, by its hash) in the game
// manager and, when its component at +0x240 is of the class fn_71005fac74 returns, hands it to
// fn_7100600c98.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkWeakTarget;

struct UnkKraidNameData {
    u8 unk_0x0[0x30];
    u64 hash;
};
extern UnkKraidNameData* g_unk_7172770220 __attribute__((visibility("hidden")));  // a string id's data

struct UnkKraidComponent;
void fn_7100600c98(UnkKraidComponent* component);

void fn_7100bbaa5c() {
    UnkGameManager* manager = g_unk_7101d47310;
    u64 key;
    alignas(8) u32 flags;
    u32 flags_value = g_unk_71727bebb8;
    key = g_unk_7172770220->hash;
    flags = flags_value;
    UnkActor* entity = reinterpret_cast<UnkActor*>(fn_7100debbc8(manager, &key, &flags));
    if (!entity)
        return;
    base::reflection::ReflectedObject* component = static_cast<base::reflection::ReflectedObject*>(entity->field_0x240);
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_71005fac74()))
        fn_7100600c98(reinterpret_cast<UnkKraidComponent*>(component));
}
