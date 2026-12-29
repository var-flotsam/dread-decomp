// A constructor in the CCentralUnitComponent unit (tools/tu_map.py unit 1176): two adjacent
// 0x40-byte objects of the shape fn_71004076e4 builds at +0x14750 (each stores its base vtable,
// clears its array, capacity 10, flags 0xf, the default allocator, then its own vtable).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkQuetzoaAI.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkCentralUnitList_b44a2 : UnkCallbackBase_l649b44 {
    base::CountedRef field_0x38;

    UnkCentralUnitList_b44a2() {
        vtable = g_unk_7101a20950 + 2;
        field_0x38.ptr = nullptr;
    }
};

struct UnkCentralUnitPair_b44a2 {
    UnkCentralUnitList_b44a2 field_0x0;
    UnkCentralUnitList_b44a2 field_0x40;
};
static_assert(sizeof(UnkCentralUnitPair_b44a2) == 0x80, "layout");

void fn_710077b454(UnkCentralUnitPair_b44a2* self) {
    new (self) UnkCentralUnitPair_b44a2();
}

// Stores the owner (+0x18) and passes a copy of its string id (+0x30) to the member at +0x790
// (fn_710077018c).
struct UnkCentralUnitOwner_b44a2 {
    u8 pad_0x0[0x30];
    base::global::CStrId field_0x30;
};

struct UnkCentralUnitMember_b44a2;
void fn_710077018c(UnkCentralUnitMember_b44a2* self, base::global::CStrId* id);

struct UnkCentralUnitComponent_b44a2 {
    u8 pad_0x0[0x18];
    UnkCentralUnitOwner_b44a2* owner;
    u8 pad_0x20[0x770];
    u8 field_0x790[0x38];
    UnkCentralUnitMember_b44a2* member() { return reinterpret_cast<UnkCentralUnitMember_b44a2*>(field_0x790); }
};

void fn_71007700fc(UnkCentralUnitComponent_b44a2* self, UnkCentralUnitOwner_b44a2* owner) {
    self->owner = owner;
    UnkCentralUnitMember_b44a2* member = self->member();
    base::global::CStrId id = owner->field_0x30;
    fn_710077018c(member, &id);
}
