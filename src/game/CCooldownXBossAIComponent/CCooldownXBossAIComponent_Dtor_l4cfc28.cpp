// CCooldownXBossAIComponent's unit (tools/tu_map.py unit 754): the destructor. Its members go last first:
// the damage state, the callback lists, the track listener, the navigation link, the records by id, the
// three parts with their own listeners and the two out-of-line members, then the boss base destructor
// (fn_71003ac388).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCooldownXBossAttack.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/UnkAttackDtorBase.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU341.h"
#include "game/UnkWeakListener.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game/navmesh/UnkNavListLink.h"
#include "types.h"

using base::global::CStrId;

struct UnkCooldownXRecord_ovb0088;
void fn_71004cb4cc(void* self);
struct UnkLavaDropsAttack_ovb0111;
void fn_71004c86cc(UnkLavaDropsAttack_ovb0111*);

struct UnkCooldownXCallbacks_l4cfc28;
template <>
struct base::UnkCallbackTraits<UnkCooldownXCallbacks_l4cfc28> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkCooldownXCallbackList_l4cfc28 = base::UnkCallbackListShort<UnkCooldownXCallbacks_l4cfc28>;

// The part at +0x149a8.
struct UnkCooldownXPartA_l4cfc28 : UnkAttackDtorBase {
    u8 pad_0x8[0x68];
    UnkWeakListener listener;  // 0x70
    u8 pad_0x90[0x10];
    u8 shape[0x138];  // 0xa0: destroyed by fn_7100d62bd8
    u32 field_0x1d8;

    ~UnkCooldownXPartA_l4cfc28() {
        vtable = g_unk_7101a3e5b8 + 2;
        field_0x1d8 = 0;
        fn_7100d62bd8(shape);
    }
};
static_assert(__builtin_offsetof(UnkCooldownXPartA_l4cfc28, field_0x1d8) == 0x1d8, "layout");

// The part at +0x15480.
struct UnkCooldownXPartB_l4cfc28 : UnkAttackDtorBase {
    u8 pad_0x8[0x68];
    UnkWeakListener listener;  // 0x70

    ~UnkCooldownXPartB_l4cfc28() { vtable = g_unk_7101a3e8b8 + 2; }
};

// The part at +0x155a8.
struct UnkCooldownXPartC_l4cfc28 : UnkAttackDtorBase {
    u8 pad_0x8[0x70];
    UnkWeakListener listener;  // 0x78

    ~UnkCooldownXPartC_l4cfc28() { vtable = g_unk_7101a3e4b0 + 2; }
};

// A record kept by id (0x40 bytes), destroyed out of line.
struct UnkCooldownXRecordEntry_l4cfc28 {
    u8 data[0x40];
    ~UnkCooldownXRecordEntry_l4cfc28() { fn_71004d0b00(reinterpret_cast<UnkCooldownXRecord_ovb0088*>(this)); }
};

// The records by id, owning both arrays.
struct UnkCooldownXRecords_l4cfc28 : base::global::CRntSmallDictionary<CStrId, UnkCooldownXRecordEntry_l4cfc28> {
    ~UnkCooldownXRecords_l4cfc28() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

struct UnkCooldownXBossAIComponentD_l4cfc28 {
    void** vtable;
    u8 pad_0x8[0x149a0];
    UnkCooldownXPartA_l4cfc28 part_a;  // 0x149a8
    u8 pad_0x14b88[0x5a8];
    u8 field_0x15130[0x350];
    UnkCooldownXPartB_l4cfc28 part_b;  // 0x15480
    u8 field_0x15510[0x98];
    UnkCooldownXPartC_l4cfc28 part_c;  // 0x155a8
    u8 pad_0x15640[0x18];
    UnkCooldownXRecords_l4cfc28 records;           // 0x15658
    u8 pad_0x15680[0x10];
    UnkCooldownXCallbackList_l4cfc28 callbacks_e;  // 0x15690
    UnkCooldownXCallbackList_l4cfc28 callbacks_d;  // 0x156d0
    UnkCooldownXCallbackList_l4cfc28 callbacks_c;  // 0x15710
    u8 pad_0x15750[0x8];
    // The boss's place in the navigation list, and the two pointers that go with it.
    UnkNavListLink nav;                            // 0x15758
    UnkWeakListener listener;                      // 0x15770
    UnkCooldownXCallbackList_l4cfc28 callbacks_b;  // 0x15790
    UnkCooldownXCallbackList_l4cfc28 callbacks_a;  // 0x157d0
    u8 pad_0x15810[0x28];
    u8 damage[0x10];  // 0x15838: destroyed by fn_71008c1558
};
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, field_0x15130) == 0x15130, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, part_b) == 0x15480, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, part_c) == 0x155a8, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, records) == 0x15658, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, callbacks_e) == 0x15690, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, nav) == 0x15758, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, callbacks_a) == 0x157d0, "layout");
static_assert(__builtin_offsetof(UnkCooldownXBossAIComponentD_l4cfc28, damage) == 0x15838, "layout");

void fn_71004cfc28(UnkCooldownXBossAIComponentD_l4cfc28* self) {
    self->vtable = g_unk_7101a3ed58 + 2;
    fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(self->damage));
    self->callbacks_a.~UnkCooldownXCallbackList_l4cfc28();
    self->callbacks_b.~UnkCooldownXCallbackList_l4cfc28();
    self->listener.~UnkWeakListener();
    self->nav.~UnkNavListLink();
    self->callbacks_c.~UnkCooldownXCallbackList_l4cfc28();
    self->callbacks_d.~UnkCooldownXCallbackList_l4cfc28();
    self->callbacks_e.~UnkCooldownXCallbackList_l4cfc28();
    self->records.~UnkCooldownXRecords_l4cfc28();
    self->part_c.~UnkCooldownXPartC_l4cfc28();
    fn_71004cb4cc(self->field_0x15510);
    self->part_b.~UnkCooldownXPartB_l4cfc28();
    fn_71004c86cc(reinterpret_cast<UnkLavaDropsAttack_ovb0111*>(self->field_0x15130));
    self->part_a.~UnkCooldownXPartA_l4cfc28();
    fn_71003ac388(reinterpret_cast<UnkBossAI_l3ac388*>(self));
}
