// CChozoCommanderXLifeComponent's unit (tools/tu_map.py unit 1369): the destructor. The callback lists
// at +0x2f0 and +0x2b0, the string-id table at +0x288, the name at +0x280 and the listener at +0x248,
// then the life component base destructor (fn_710115f91c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChozoCommanderXLifeComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkWeakListener.h"
#include "types.h"

struct UnkCommanderXCallbacks_l8bd4c0;
template <>
struct base::UnkCallbackTraits<UnkCommanderXCallbacks_l8bd4c0> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkCommanderXCallbackList_l8bd4c0 = base::UnkCallbackListShort<UnkCommanderXCallbacks_l8bd4c0>;

struct UnkCommanderXLife_l8bd4c0 {
    void** vtable;
    u8 pad_0x8[0x240];
    UnkWeakListener listener;  // 0x248
    u8 pad_0x268[0x18];
    base::UnkStrIdMember name;                     // 0x280
    UnkOwnedStrIdTable table;                      // 0x288
    UnkCommanderXCallbackList_l8bd4c0 callbacks_a;  // 0x2b0
    UnkCommanderXCallbackList_l8bd4c0 callbacks_b;  // 0x2f0
};
static_assert(__builtin_offsetof(UnkCommanderXLife_l8bd4c0, table) == 0x288, "layout");
static_assert(__builtin_offsetof(UnkCommanderXLife_l8bd4c0, callbacks_b) == 0x2f0, "layout");

void fn_71008bd4c0(UnkCommanderXLife_l8bd4c0* self) {
    self->vtable = &g_unk_7101a7df38[2];
    self->callbacks_b.~UnkCommanderXCallbackList_l8bd4c0();
    self->callbacks_a.~UnkCommanderXCallbackList_l8bd4c0();
    self->table.~UnkOwnedStrIdTable();
    using base::UnkStrIdMember;
    self->name.~UnkStrIdMember();
    self->listener.~UnkWeakListener();
    fn_710115f91c(self);
}
