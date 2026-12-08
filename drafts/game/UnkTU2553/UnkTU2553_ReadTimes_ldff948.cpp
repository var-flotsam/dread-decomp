// Unit 2553 (CGameManager::CTunableGameManager): registers one of the game manager's blackboards and, when it
// has the game section, reads three time values from it. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CStrId;

struct UnkBlackboardSet_71727bebe8;
extern UnkBlackboardSet_71727bebe8 g_unk_71727bebe8;
void fn_7100ae8bfc(UnkBlackboardSet_71727bebe8* set, CBlackboard* blackboard);

struct UnkBlackboardSlot_ldff948 {
    CBlackboard blackboard;
    u8 pad_0xf0[0x58];
};
static_assert(sizeof(UnkBlackboardSlot_ldff948) == 0x148, "layout");

struct UnkTimesManager_ldff948 {
    u8 pad_0x0[0x730];
    f32 field_0x730;
    f32 field_0x734;
    f32 field_0x738;
    f32 field_0x73c;
    u8 pad_0x740[0x968 - 0x740];
    UnkBlackboardSlot_ldff948 slots[1];
};

// Reads the float `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFloat_ldff948(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                     f32* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &qid.id, out);
}

void fn_7100dff948(void* manager, u32 index) {
    auto* self = static_cast<UnkTimesManager_ldff948*>(manager);
    CBlackboard* blackboard = &self->slots[index].blackboard;
    fn_7100ae8bfc(&g_unk_71727bebe8, blackboard);
    const CStrId& section = base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x229];
    if (!fn_7101047208(blackboard, section))
        return;

    f32 first = 0.0f;
    ReadFloat_ldff948(blackboard, base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x229],
                      g_unk_7172758cf0, &first);
    self->field_0x730 = first;

    f32 elapsed = 0.0f;
    ReadFloat_ldff948(blackboard, base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x229],
                      g_unk_7172758d30, &elapsed);
    f32 extra = 0.0f;
    ReadFloat_ldff948(blackboard, base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x229],
                      g_unk_7172758d70, &extra);

    f32 pending = self->field_0x73c;
    if (pending > 0.0f) {
        pending -= elapsed;
        self->field_0x738 = extra + pending;
    } else {
        pending = 0.0f;
    }
    self->field_0x734 = pending + elapsed;
    self->field_0x73c = 0.0f;
}
