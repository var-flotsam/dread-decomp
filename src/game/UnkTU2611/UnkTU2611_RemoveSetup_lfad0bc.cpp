// Unit 2611 (tools/tu_map.py): drops an id from a setup state's list of current setups and applies the setups
// that are left again, handing every kind over where the setup is the one in use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct CBlackboard;
struct UnkSubareaSetup;
void fn_7100facbe8(UnkSubareaSetupState* self, u32 index, const UnkSubareaSetup* from, const UnkSubareaSetup* to,
                   bool enable);
void fn_7100fa5c40(void* self, void* arg);
void fn_7100fac824(UnkNameSet_ovb0259* self, CBlackboard* blackboard);

// A setup as it is found by name: the setup it stands for at +0x10, its own id at +0x18.
struct UnkSetupEntry_lfad0bc {
    u8 pad_0x0[0x10];
    CStrId target;  // 0x10
    CStrId id;      // 0x18
};

struct UnkSetupState_lfad0bc {
    u8 pad_0x0[0x10];
    UnkSetupEntry_lfad0bc** setups;  // 0x10
    u32 setup_count;                 // 0x18
    u8 pad_0x1c[0x1c];
    u8 sub[0x118];                         // 0x38
    CRntVector<base::UnkStrIdMember> ids;  // 0x150
};
static_assert(__builtin_offsetof(UnkSetupState_lfad0bc, sub) == 0x38, "sub");
static_assert(__builtin_offsetof(UnkSetupState_lfad0bc, ids) == 0x150, "ids");

static inline UnkSubAreaMgr_b190* SubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaMgr_b190*>(manager);
}

static inline const CStrId& CurrentId(UnkSubAreaMgr_b190* manager) {
    return manager->field_0x3f0 ? manager->field_0x3f0->field_0x0 : g_empty_str_id;
}

// The first setup named `id`, or null; empty slots are skipped.
inline UnkSetupEntry_lfad0bc* FindSetup_lfad0bc(UnkSetupState_lfad0bc* self, const base::UnkStrIdMember& id) {
    UnkSetupEntry_lfad0bc** it = self->setups;
    UnkSetupEntry_lfad0bc** end = it + self->setup_count;
    const base::global::StringPoolEntry* want = id.data;
    for (; it != end; ++it) {
        UnkSetupEntry_lfad0bc* entry = *it;
        if (entry && entry->id.data == want)
            return entry;
    }
    return nullptr;
}

// Where `id` is in the list, or -1.
static inline s32 IndexOf(CRntVector<base::UnkStrIdMember>& ids, const CStrId* id) {
    for (u32 i = 0; i < ids.count; ++i)
        if (fn_71000ce740(&ids, i)->data == id->data)
            return i;
    return -1;
}

// Takes the id at `index` out of the list, moving the ones after it down.
static inline void EraseId(CRntVector<base::UnkStrIdMember>* ids, u32 index) {
    if (index >= ids->count)
        return;
    ids->data[index].~UnkStrIdMemberOf();
    for (u32 i = index; i < ids->count - 1; ++i) {
        base::UnkStrIdMember* slot = ids->data + i;
        new (slot) base::UnkStrIdMember(static_cast<base::UnkStrIdMember&&>(*(slot + 1)));
        (ids->data + i + 1)->~UnkStrIdMemberOf();
    }
    ids->count = ids->count - 1;
}

bool fn_7100fad0bc(UnkSubAreaRecord_0x188* record, const CStrId* id, bool refresh, bool handOver) {
    UnkSetupState_lfad0bc* self = reinterpret_cast<UnkSetupState_lfad0bc*>(record);
    if (id->data == &g_string_pool->empty)
        return false;
    const CStrId& none = GameManagerIdTable().field_0xd80;
    if (id->data == none.data)
        return false;

    s32 index = IndexOf(self->ids, id);
    if (index < 1)
        return false;
    EraseId(&self->ids, index);

    for (u32 i = 0; i < self->ids.count; ++i) {
        UnkSetupEntry_lfad0bc* setup = FindSetup_lfad0bc(self, *fn_71000ce740(&self->ids, i));
        if (handOver && (setup->target == GameManagerIdTable().field_0x11a8 ||
                         setup->target == CurrentId(SubAreaManager()))) {
            for (u32 kind = 0; kind < 9; ++kind) {
                fn_7100facbe8(reinterpret_cast<UnkSubareaSetupState*>(self), kind,
                              reinterpret_cast<const UnkSubareaSetup*>(self->sub),
                              reinterpret_cast<const UnkSubareaSetup*>(setup), true);
                fn_7100facbe8(reinterpret_cast<UnkSubareaSetupState*>(self), kind,
                              reinterpret_cast<const UnkSubareaSetup*>(self->sub),
                              reinterpret_cast<const UnkSubareaSetup*>(setup), false);
            }
        }
        fn_7100fa5c40(self->sub, setup);
    }
    if (refresh)
        fn_7100fac824(reinterpret_cast<UnkNameSet_ovb0259*>(self), &g_unk_7101d47310->field_0x968);
    return true;
}
