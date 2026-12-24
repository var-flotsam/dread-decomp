// Unit 2666 (lua_bind): steps the AI component's current attack name to the next (argument true)
// or previous attack of its list, ending on the empty id past either end; with no current name it
// takes the first or last attack. Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CAttack.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

struct UnkAIComponent_l086030 {
    u8 pad_0x0[0x1618];
    base::UnkCountedArray<CAttack*, 44> attacks;  // 0x1618
    CStrId current;                              // 0x1780
};
static_assert(__builtin_offsetof(UnkAIComponent_l086030, current) == 0x1780, "layout");

struct UnkAIOwner_l086030 {
    u8 pad_0x0[0x240];
    UnkAIComponent_l086030* component;  // 0x240
};

struct UnkAIHolder_l086030 {
    u8 pad_0x0[0x10];
    UnkAIOwner_l086030* owner;  // 0x10
};

// The manager as this function sees it: its first member.
struct UnkAIManagerView_l086030 {
    UnkAIHolder_l086030* holder;
};

static inline UnkManager_71726af468* AIManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline const CStrId& AttackName(CAttack* attack) {
    return *reinterpret_cast<const CStrId*>(fn_7100360890(attack));
}

// The id's string, counting the read.
static inline const base::global::CRntString& ReadString(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether the attack's name is the id.
static inline bool IsNamed(CAttack* attack, const CStrId& id) {
    const CStrId& name = AttackName(attack);
    const base::global::CRntString& wanted = ReadString(id);
    const base::global::CRntString& found = ReadString(name);
    return found.key == wanted.key;
}

static inline void SetName(CStrId& id, CAttack* attack) {
    CStrId name(AttackName(attack));
    id = name;
}

s32 fn_7101086030(lua_State* L) {
    bool forward = false;
    if (!fn_71010c0270(L, "b", &forward))
        return 0;
    UnkAIHolder_l086030* holder = reinterpret_cast<UnkAIManagerView_l086030*>(AIManager())->holder;
    if (!holder)
        return 0;
    UnkAIOwner_l086030* owner = holder->owner;
    if (!owner)
        return 0;
    UnkAIComponent_l086030* component = owner->component;
    if (!component)
        return 0;
    base::UnkCountedArray<CAttack*, 44>& attacks = component->attacks;
    u32 count = attacks.count;
    if (count == 0)
        return 0;
    CStrId& current = component->current;
    bool named = current.data != &g_string_pool->empty;
    bool to_next = forward;
    CAttack** first = attacks.begin();
    if (named) {
        if (to_next) {
            for (CAttack** it = first; it != attacks.end(); ++it) {
                if (IsNamed(*it, current)) {
                    if (it + 1 != attacks.end())
                        SetName(current, it[1]);
                    else
                        current = g_empty_str_id;
                    return 0;
                }
            }
        } else {
            for (s32 i = count - 1; i >= 0; --i) {
                if (IsNamed(first[static_cast<u32>(i)], current)) {
                    if (--i >= 0)
                        SetName(current, first[static_cast<u32>(i)]);
                    else
                        current = g_empty_str_id;
                    return 0;
                }
            }
        }
    } else if (to_next) {
        SetName(current, *first);
    } else {
        SetName(current, attacks.end()[-1]);
    }
    return 0;
}
