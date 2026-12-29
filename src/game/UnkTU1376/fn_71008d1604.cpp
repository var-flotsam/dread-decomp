// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): fn_71008d1604 runs the item life
// setup, hands the game manager's blackboard to the door (vtable slot 0x140), attaches each of its two linked
// entities' shield or demolition block list to the door, then refreshes its state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CItemLifeComponent.h"
#include "game/UnkDoorLife_l8d1604.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU437.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkDoorCentral_A4_b76;
struct UnkItemLife_l8e0f30;

struct UnkDoor_b0251;
struct UnkDoorLife_l8d1604;
void fn_71008d1b4c(UnkDoorLife_l8d1604* self, void* data);

// A shield or demolition block life component: each keeps a list that the door joins.
struct UnkDoorShieldLife_l8d1604 : ReflectedObject {
    u8 pad_0x8[0x408 - 0x8];
    UnkLinkList* list;  // 0x408 (its address is the list)
};
struct UnkDemolitionBlockLife_l8d1604 : ReflectedObject {
    u8 pad_0x8[0x3e8 - 0x8];
    UnkLinkList* list;  // 0x3e8 (its address is the list)
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71008d1604(UnkDoorCentral_A4_b76* door) {
    UnkDoorLife_l8d1604* self = reinterpret_cast<UnkDoorLife_l8d1604*>(door);
    fn_71008e0f30(reinterpret_cast<UnkItemLife_l8e0f30*>(self));
    self->vf_0x140(&g_unk_7101d47310->field_0x968);
    // Each link joins the linked entity's shield list, or else its demolition block list.
    for (u32 i = 0; i < 2; ++i) {
        if (ReflectedObject* life = self->links[i].Life()) {
            if (fn_710009d50c(life->refl_GetDynamicClass(), fn_71008ddcf0())) {
                self->joined[i].Join(reinterpret_cast<UnkLinkList*>(&static_cast<UnkDoorShieldLife_l8d1604*>(life)->list));
                continue;
            }
        }
        if (ReflectedObject* life = self->links[i].Life()) {
            if (fn_710009d50c(life->refl_GetDynamicClass(), fn_71008c4688()))
                self->joined[i].Join(reinterpret_cast<UnkLinkList*>(&static_cast<UnkDemolitionBlockLife_l8d1604*>(life)->list));
        }
    }
    fn_71008d1944(reinterpret_cast<UnkDoor_b0251*>(self), self->current && self->current->id == 1);
    fn_71008d1b4c(self, &self->field_0xa14);
}
