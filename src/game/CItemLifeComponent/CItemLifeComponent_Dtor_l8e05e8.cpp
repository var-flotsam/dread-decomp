// CItemLifeComponent's unit (tools/tu_map.py): the destructor. The listener at +0x318, the three arrays at
// +0x290 (the first one's entries point to slots that are cleared), the string-id table at +0x268 and the
// name at +0x260, then the base destructor fn_710115f91c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "game/CItemLifeComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkHandleListener.h"
#include "types.h"

struct UnkItemLifeComponent_l8e05e8 {
    void** vtable;
    u8 pad_0x8[0x258];
    base::UnkStrIdMember name;                   // 0x260
    UnkOwnedStrIdTable table;                    // 0x268
    base::global::CRntVector<void**> lists[3];   // 0x290
    u8 pad_0x308[0x10];
    UnkHandleListener listener;        // 0x318
};
static_assert(__builtin_offsetof(UnkItemLifeComponent_l8e05e8, listener) == 0x318, "layout");

void fn_71008e05e8(void* p) {
    auto* self = static_cast<UnkItemLifeComponent_l8e05e8*>(p);
    self->vtable = &g_unk_7101a7f028[2];
    self->listener.~UnkHandleListener();
    base::global::CRntVector<void**>& links = self->lists[0];
    for (void*** it = links.data, ***end = links.data + links.count; it != end; ++it)
        **it = nullptr;
    for (base::global::CRntVector<void**>& list : self->lists)
        list.Clear();
    self->lists[2].Free();
    self->lists[1].Free();
    self->lists[0].Free();
    self->table.~UnkOwnedStrIdTable();
    using base::UnkStrIdMember;
    self->name.~UnkStrIdMember();
    fn_710115f91c(self);
}
