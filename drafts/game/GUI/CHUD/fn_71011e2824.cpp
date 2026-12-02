// GUI::CHUD (unit 2751): tells the missile counter that the missile maximum changed (no ammo added).
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

struct UnkHud_2950;

struct UnkItemChange_2950 {
    base::global::CStrId item;
    u8 pad_0x8[4];
    bool filled;  // 0xc
};

bool CHUD_UpdateMissileCounterOnItemChange(UnkHud_2950* self, const UnkItemChange_2950* change);

static inline UnkQualifiedId& Qid_l1e2824(UnkPropertyEx<>& item) {
    UnkQualifiedId& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_71011e2824(UnkHud_2950* self) {
    base::global::CStrId item = Qid_l1e2824(g_unk_717275a218).id;
    UnkItemChange_2950 change{item};
    CHUD_UpdateMissileCounterOnItemChange(self, &change);
}
