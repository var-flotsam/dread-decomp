// Unit 2571: stores three counters under their names in the game manager's blackboard (section 0x229
// of the reflection id table), unless the blackboard is locked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2571.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkStrIdHandle;
void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

// The counters' names in the blackboard.

// A name's handle (an id and the object a registry has for it) as fn_7100ae986c builds it in place;
// only the id is released.
struct UnkNameHandle_ec6714 {
    StringPoolEntry* id;
    void* object;

    explicit UnkNameHandle_ec6714(const CStrId& name) {
        fn_7100ae986c(reinterpret_cast<UnkStrIdHandle*>(this), name);
    }
    ~UnkNameHandle_ec6714() {
        if (StringPool* pool = g_string_pool) {
            if (id && id != &pool->empty) {
                --id->ref_count;
                if (id->ref_count == 0) {
                    StringPool_Release(pool, id);
                    pool = g_string_pool;
                }
            }
            id = &pool->empty;
        }
    }
};

struct UnkCountsOwner_ec6714 {
    s32* counts;  // three
};

// Stores counter `index` under `name`.
static inline void StoreCount(UnkGameManager* manager, CBlackboard* blackboard, const CStrId& name,
                              const UnkCountsOwner_ec6714* self, u32 index) {
    s32 value;
    UnkTypedValue v;
    UnkNameHandle_ec6714 handle(name);
    value = self->counts[index];
    const CStrId& section = GameManagerIdTable().field_0x1148;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!manager->field_0x968.field_0xe8) {
            v.type = base::reflection::ValueType<s32>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&handle), &v);
        }
    }
}

void fn_7100ec6714(UnkCountsOwner_ec6714* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    for (u32 i = 0; i < 3; ++i)
        StoreCount(manager, blackboard, g_unk_71729ce1a0[i], self, i);
}
