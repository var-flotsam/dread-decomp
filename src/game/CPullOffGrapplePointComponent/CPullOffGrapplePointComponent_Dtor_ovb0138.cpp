// CPullOffGrapplePointComponent's unit (tools/tu_map.py): the destructor. The listener at +0x110,
// the callback list at +0xc8, the string-id table at +0xa0 and the name at +0x98, then the base
// destructor fn_710082ca68.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineListener.h"
#include "types.h"

void fn_710082ca68(char*);

struct UnkPullOffCallbacks_ovb0138;
template <>
struct base::UnkCallbackTraits<UnkPullOffCallbacks_ovb0138> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkPullOffCallbackList_ovb0138 = base::UnkCallbackListShort<UnkPullOffCallbacks_ovb0138>;

struct UnkPullOffComponent_ovb0138 {
    char* vtable;
    u8 pad_0x8[0x90];
    base::UnkStrIdMember name;                 // 0x98
    UnkOwnedStrIdTable table;                  // 0xa0
    UnkPullOffCallbackList_ovb0138 callbacks;  // 0xc8
    u8 pad_0x108[0x8];
    UnkTimelineListener listener;  // 0x110
};
static_assert(__builtin_offsetof(UnkPullOffComponent_ovb0138, listener) == 0x110, "layout");

void fn_710082d908(UnkPullOffComponent_ovb0138* self) {
    self->vtable = reinterpret_cast<char*>(g_unk_7101a76dc0) + 0x10;
    self->listener.~UnkTimelineListener();
    self->callbacks.~UnkPullOffCallbackList_ovb0138();
    self->table.~UnkOwnedStrIdTable();
    using base::UnkStrIdMember;
    self->name.~UnkStrIdMember();
    fn_710082ca68(reinterpret_cast<char*>(self));
}
