// Unit 2611: drops an id from a sub-area setup state's id list and hands the remaining ids' setups over.
// Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkSubareaSetupState;
struct UnkSubareaSetup;
struct UnkNameSet_ovb0259;
void fn_7100facbe8(UnkSubareaSetupState* self, u32 index, const UnkSubareaSetup* from,
                   const UnkSubareaSetup* to, bool enable);
void fn_7100fa5c40(void* self, void* arg);
void fn_7100fac824(UnkNameSet_ovb0259* self, CBlackboard* blackboard);

// A setup as it is found by name: the id it is switched to at +0x10, its own id at +0x18.
struct UnkSetupEntry_lfad0bc {
    u8 pad_0x0[0x10];
    base::global::StringPoolEntry* target;  // 0x10
    CStrId id;                              // 0x18
};

struct UnkSetupState_lfad0bc {
    u8 pad_0x0[0x10];
    UnkSetupEntry_lfad0bc** setups;  // 0x10
    u32 setup_count;                 // 0x18
    u8 pad_0x1c[0x150 - 0x1c];
    CRntVector<base::UnkStrIdMember> ids;  // 0x150
};
static_assert(__builtin_offsetof(UnkSetupState_lfad0bc, ids) == 0x150, "ids");

struct UnkSubAreaView_lfad0bc {
    u8 pad_0x0[0x3f0];
    CStrId* current;  // 0x3f0
};

// The first setup named `id`, or null; empty slots are skipped.
static inline UnkSetupEntry_lfad0bc* FindSetup_lfad0bc(UnkSetupState_lfad0bc* self,
                                                       base::global::StringPoolEntry* want) {
    UnkSetupEntry_lfad0bc** it = self->setups;
    UnkSetupEntry_lfad0bc** end = it + self->setup_count;
    for (; it != end; ++it) {
        UnkSetupEntry_lfad0bc* entry = *it;
        if (entry && entry->id.data == want)
            return entry;
    }
    return nullptr;
}

static inline UnkSubAreaView_lfad0bc* SubArea_lfad0bc() {
    void* instance = g_unk_7101d47360;
    if (!instance) {
        instance = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(instance);
        g_unk_7101d47360 = static_cast<UnkManager*>(instance);
    }
    return static_cast<UnkSubAreaView_lfad0bc*>(instance);
}

bool fn_7100fad0bc(UnkSetupState_lfad0bc* self, const CStrId& id, bool notify, bool hand_over) {
    if (id.data == &g_string_pool->empty)
        return false;
    if (id.data == GameManagerIdTable().field_0xd80.data)
        return false;

    int index = 0;
    for (;; ++index) {
        if (static_cast<u32>(index) >= self->ids.count)
            return false;
        if (fn_71000ce740(&self->ids, index)->data == id.data)
            break;
    }
    if (index < 1)
        return false;
    self->ids.EraseAt(index);

    void* current = reinterpret_cast<char*>(self) + 0x38;
    if (!hand_over) {
        for (u32 i = 0; i < self->ids.count; ++i) {
            UnkSetupEntry_lfad0bc* setup = FindSetup_lfad0bc(self, fn_71000ce740(&self->ids, i)->data);
            fn_7100fa5c40(current, setup);
        }
    } else {
        for (u32 i = 0; i < self->ids.count; ++i) {
            UnkSetupEntry_lfad0bc* setup = FindSetup_lfad0bc(self, fn_71000ce740(&self->ids, i)->data);
            bool same = setup->target == GameManagerIdTable().field_0x11a8.data;
            if (!same) {
                CStrId* now = SubArea_lfad0bc()->current;
                same = setup->target == (now ? now : &g_empty_str_id)->data;
            }
            if (same) {
                for (u32 kind = 0; kind < 9; ++kind) {
                    fn_7100facbe8(reinterpret_cast<UnkSubareaSetupState*>(self), kind,
                                  static_cast<const UnkSubareaSetup*>(current),
                                  reinterpret_cast<const UnkSubareaSetup*>(setup), true);
                    fn_7100facbe8(reinterpret_cast<UnkSubareaSetupState*>(self), kind,
                                  static_cast<const UnkSubareaSetup*>(current),
                                  reinterpret_cast<const UnkSubareaSetup*>(setup), false);
                }
            }
            fn_7100fa5c40(current, setup);
        }
    }
    if (notify)
        fn_7100fac824(reinterpret_cast<UnkNameSet_ovb0259*>(self), &g_unk_7101d47310->field_0x968);
    return true;
}
