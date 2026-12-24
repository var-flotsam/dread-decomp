// CAIAttackComponent unit (tools/tu_map.py unit 2705): fn_7101134420 starts an attack on the component
// unless the owner's AI is in state 2, under the given id or the attack's own.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CStrId.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "types.h"

using base::global::CStrId;

struct UnkAIAttackEntry_l134420 {
    void** vtable;

    void vf_0x28() { reinterpret_cast<void (*)(UnkAIAttackEntry_l134420*)>(vtable[0x28 / 8])(this); }
};

struct UnkAIAttackAI_l134420 {
    void** vtable;

    void vf_0x288(UnkAIAttackEntry_l134420* entry) {
        reinterpret_cast<void (*)(UnkAIAttackAI_l134420*, UnkAIAttackEntry_l134420*)>(vtable[0x288 / 8])(this,
                                                                                                         entry);
    }
};

// The component, as this function reads it (the header's placeholder name for it).
struct UnkCommanderPlayer_b67a2 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x10];
    bool field_0x48;
    u8 pad_0x49[0x157];
    UnkAIAttackEntry_l134420* field_0x1a0;
    bool field_0x1a8;

    bool vf_0x168(const CStrId* id, bool flag, bool arg3, u32 arg4, f32 arg5) {
        return reinterpret_cast<bool (*)(UnkCommanderPlayer_b67a2*, const CStrId*, bool, bool, u32, f32)>(
            vtable[0x168 / 8])(this, id, flag, arg3, arg4, arg5);
    }
    bool vf_0x170(const CStrId* id, bool flag) {
        return reinterpret_cast<bool (*)(UnkCommanderPlayer_b67a2*, const CStrId*, bool)>(vtable[0x170 / 8])(
            this, id, flag);
    }
    void vf_0x1c0() { reinterpret_cast<void (*)(UnkCommanderPlayer_b67a2*)>(vtable[0x1c0 / 8])(this); }

    // Starts the attack by its id; the empty id starts it without one.
    bool StartWith(UnkAIAttackEntry_l134420* entry, const CStrId& id, bool flag, u32 arg3, f32 arg5) {
        if (&g_string_pool->empty != id.data) {
            if (!vf_0x168(&id, flag, false, arg3, arg5))
                return false;
            field_0x1a0 = entry;
            field_0x1a8 = false;
            entry->vf_0x28();
            return true;
        }
        field_0x48 = true;
        vf_0x1c0();
        field_0x1a0 = entry;
        entry->vf_0x28();
        return true;
    }
};

// The given id, or the attack's own.
static inline CStrId IdOrOwn(const CStrId* name, UnkGoliathXSlamAttack_b58a3* attack, UnkActor* owner) {
    if (name)
        return *name;
    return CAttack_MakeIdWithAnimState(attack, owner);
}

bool fn_7101134420(UnkCommanderPlayer_b67a2* player, void* entry, bool flag, u32 arg3, const CStrId* name,
                   f32 arg5) {
    if (!entry)
        return false;
    void* ai = player->owner->field_0x218;
    if (ai && fn_71010cc3a4(ai) == 2)
        return false;
    UnkGoliathXSlamAttack_b58a3* attack = static_cast<UnkGoliathXSlamAttack_b58a3*>(entry);
    bool allowed;
    {
        CStrId id = CAttack_MakeIdWithAnimState(attack, player->owner);
        allowed = player->vf_0x170(&id, flag);
    }
    if (!allowed)
        return false;
    bool started;
    {
        CStrId id = IdOrOwn(name, attack, player->owner);
        started = player->StartWith(static_cast<UnkAIAttackEntry_l134420*>(entry), id, flag, arg3, arg5);
    }
    if (!started)
        return false;
    if (auto* owner_ai = static_cast<UnkAIAttackAI_l134420*>(player->owner->field_0x240))
        owner_ai->vf_0x288(static_cast<UnkAIAttackEntry_l134420*>(entry));
    return true;
}
