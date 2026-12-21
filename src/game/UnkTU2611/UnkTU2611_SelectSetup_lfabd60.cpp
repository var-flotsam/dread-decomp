// Unit 2611 (tools/tu_map.py): makes the setup named by an id the current one of a setup state: records it on
// the id vector, hands every kind over and refreshes the name set. Names and layouts are placeholders.
#include "base/UnkCloneRecords.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CStrId;

struct CBlackboard;
struct UnkNameSet_ovb0259;
struct UnkSubareaSetupState;
struct UnkSubareaSetup;
bool fn_7100fab880(UnkNameSet_ovb0259* self, bool flag);
void fn_7100fad0bc(UnkSubAreaRecord_0x188* self, const CStrId* id, bool flag, bool other);
void fn_7100facbe8(UnkSubareaSetupState* self, u32 index, const UnkSubareaSetup* from, const UnkSubareaSetup* to,
                   bool enable);
void fn_7100fa5c40(void* self, void* arg);
void fn_7100fac824(UnkNameSet_ovb0259* self, CBlackboard* blackboard);

struct UnkSetupEntry_lfabd60 {
    u8 pad_0x0[0x18];
    CStrId id;
};

struct UnkSetupState_lfabd60 {
    u8 pad_0x0[0x10];
    UnkSetupEntry_lfabd60** setups;  // 0x10
    u32 setup_count;                 // 0x18
    u8 pad_0x1c[0x1c];
    u8 sub[0x118];                   // 0x38
    base::UnkStrIdVec kinds;         // 0x150
};
static_assert(__builtin_offsetof(UnkSetupState_lfabd60, sub) == 0x38, "sub");
static_assert(__builtin_offsetof(UnkSetupState_lfabd60, kinds) == 0x150, "kinds");

bool fn_7100fabd60(UnkSubareaSetupState* state, const CStrId* id, bool refresh, bool handOver) {
    UnkSetupState_lfabd60* self = reinterpret_cast<UnkSetupState_lfabd60*>(state);
    if (id->data == &g_string_pool->empty)
        return false;
    const CStrId& key = GameManagerIdTable().field_0xd80;
    if (id->data == key.data)
        return fn_7100fab880(reinterpret_cast<UnkNameSet_ovb0259*>(self), refresh);

    u32 n = self->kinds.count;
    CStrId* end = &self->kinds.data[n];
    if ((n ? end[-1] : *end).data == id->data)
        return false;

    UnkSetupEntry_lfabd60* entry = nullptr;
    UnkSetupEntry_lfabd60** it = self->setups;
    UnkSetupEntry_lfabd60** setups_end = it + self->setup_count;
    for (; it != setups_end; ++it) {
        if (*it && (*it)->id.data == id->data) {
            entry = *it;
            break;
        }
    }
    if (!entry)
        return false;

    fn_7100fad0bc(reinterpret_cast<UnkSubAreaRecord_0x188*>(self), id, false, false);
    self->kinds.PushBack(*id);
    if (handOver) {
        for (u32 kind = 0; kind < 9; ++kind) {
            fn_7100facbe8(state, kind,
                          reinterpret_cast<const UnkSubareaSetup*>(self->sub),
                          reinterpret_cast<const UnkSubareaSetup*>(entry), true);
            fn_7100facbe8(state, kind,
                          reinterpret_cast<const UnkSubareaSetup*>(self->sub),
                          reinterpret_cast<const UnkSubareaSetup*>(entry), false);
        }
    }
    fn_7100fa5c40(self->sub, entry);
    if (refresh)
        fn_7100fac824(reinterpret_cast<UnkNameSet_ovb0259*>(self), &g_unk_7101d47310->field_0x968);
    return true;
}
