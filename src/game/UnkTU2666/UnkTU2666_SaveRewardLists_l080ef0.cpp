// Unit 2666: stores two name lists in the profile blackboard: all but the last name of a global
// list, and the six ending reward names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct lua_State;

// A listed string id: copies count a reference, moves leave the empty string behind.
struct UnkListId_l080ef0 : base::global::StrIdBase {
    UnkListId_l080ef0(const char* str, bool flag) : StrIdBase(str, flag) {}
    UnkListId_l080ef0(const UnkListId_l080ef0& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkListId_l080ef0(UnkListId_l080ef0&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkListId_l080ef0() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkNameList_l080ef0 : CRntVector<UnkListId_l080ef0> {
    UnkNameList_l080ef0() : CRntVector<UnkListId_l080ef0>(0xf) {}
    ~UnkNameList_l080ef0() { Free(); }
};

const CRntVector<UnkListId_l080ef0>* fn_7100e68844();

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline void StoreNames(CBlackboard* profile, const CStrId& section_id, const CGameBBPropID& name,
                              UnkNameList_l080ef0& names) {
    CBlackboard::CSection* section = fn_71010472e0(profile, section_id);
    if (section && !profile->field_0xe8) {
        UnkTypedValue value{&g_type_CRntVector_CStrId, &names};
        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name.id)), &value);
    }
}

// CLEANUP(steering): flatten: inlines the six EmplaceBack calls, as the original does
__attribute__((flatten)) s32 fn_7101080ef0(lua_State* L) {
    CBlackboard* profile = &g_unk_7101d47310->field_0x820;
    UnkNameList_l080ef0 listed;
    const CRntVector<UnkListId_l080ef0>* all = fn_7100e68844();
    for (u32 i = 0; i < all->count - 1; ++i)
        listed.PushBackCopy(all->data[i]);
    {
        const CStrId& section_id = GameManagerIdTable().field_0x1be8;
        StoreNames(profile, section_id, Qid(g_unk_717275adb0), listed);
    }
    UnkNameList_l080ef0 rewards;
    rewards.EmplaceBack(UnkListId_l080ef0("0_OK", true));
    rewards.EmplaceBack(UnkListId_l080ef0("0_GOOD", true));
    rewards.EmplaceBack(UnkListId_l080ef0("0_EXCELLENT", true));
    rewards.EmplaceBack(UnkListId_l080ef0("1_OK", true));
    rewards.EmplaceBack(UnkListId_l080ef0("1_GOOD", true));
    rewards.EmplaceBack(UnkListId_l080ef0("1_EXCELLENT", true));
    {
        const CStrId& section_id = GameManagerIdTable().field_0x1bf0;
        StoreNames(profile, section_id, Qid(g_unk_717275ae78), rewards);
    }
    return 0;
}
