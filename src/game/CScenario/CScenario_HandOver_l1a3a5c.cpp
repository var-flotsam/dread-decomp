// CScenario unit: for the layer `index` of a scenario, hands over from the entry stored under `from` to the one
// stored under `to`: takes the actors of `to` off the lists, except those `from` also holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CDrop.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkScenarioLinks_l1a3a5c.h"
#include "types.h"

void fn_7100e02498(UnkGameManager* manager, void* actor);
u64 fn_71011a3574(UnkGameManagerSub_0x608* self, u32 index, const CStrId& id);

u64 fn_71011a3a5c(UnkGameManagerSub_0x608* self, u32 index, const CStrId& from, const CStrId& to) {
    UnkScenarioLayer_l1a3574* layers = reinterpret_cast<UnkScenarioLayer_l1a3574*>(self);
    UnkScenarioKey_l1a3574* const* fromKey = reinterpret_cast<UnkScenarioKey_l1a3574* const*>(&from);
    UnkScenarioKey_l1a3574* const* toKey = reinterpret_cast<UnkScenarioKey_l1a3574* const*>(&to);
    fn_710025bda0(reinterpret_cast<UnkLinkSets_l25bda0*>(layers[index].field_0x20));
    if (layers[index].modulus != 0) {
        UnkScenarioKey_l1a3574* key = *fromKey;
        u32 slot = (key->lo ^ key->hi) % layers[index].divisor;
        UnkScenarioEntry_l1a3574** bucket = &layers[index].buckets[slot];
        if (bucket) {
            UnkScenarioEntry_l1a3574* fromEntry = *bucket;
            if (fromEntry) {
                UnkGameManager* manager = g_unk_7101d47310;
                do {
                    if (fromEntry->key == key) {
                        UnkScenarioEntry_l1a3574* toEntry = FindEntry_l1a3a5c(&layers[index], *toKey);
                        if (!toEntry)
                            return 1;
                        UnkCaterzillaLinks_ovb0054* fromLinks = LinksOf_l1a3a5c(fromEntry);
                        UnkCaterzillaLinks_ovb0054* toLinks = LinksOf_l1a3a5c(toEntry);
                        u32 fromCount = fromEntry->count;
                        u32 toCount = toEntry->count;
                        u32 state = SubAreaManager_l1a3a5c()->ready;
                        while (toCount != 0) {
                            --toCount;
                            UnkScenarioActor_l1a3574* actor = LinkedActor_l1a3a5c(toLinks, toCount);
                            if (!actor || actor->field_0x1b5)
                                continue;
                            void* registered = fn_7100360044(actor);
                            void* drop = fn_71007c04f0(actor);
                            bool always = state == 2 && (registered || drop);
                            // Both lists are sorted by id: step back to the last id that is not above this one.
                            UnkScenarioActor_l1a3574* other = nullptr;
                            while (!(always || fromCount == 0)) {
                                other = LinkedActor_l1a3a5c(fromLinks, fromCount - 1);
                                if (other && other->name->id <= actor->name->id)
                                    break;
                                --fromCount;
                            }
                            if (ChangesHands_l1a3a5c(always, actor, other)) {
                                if (actor->field_0x1a8) {
                                    fn_71011a2a24(self, actor);
                                    u64 id = actor->name->id;
                                    alignas(8) u32 flags = 4;
                                    if (fn_7100deba8c(manager, &id, &flags))
                                        fn_7100e02498(manager, actor);
                                }
                            }
                        }
                        return 1;
                    }
                    fromEntry = fromEntry->next;
                } while (fromEntry);
            }
        }
    }
    fn_71011a3574(self, index, to);
    return 1;
}
