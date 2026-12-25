// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): sets the game manager up for a new
// profile name: resets its blackboards, runs the script's default settings, stamps the build number into the
// archive blackboard, copies the defaults down and optionally saves.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkProfileSaveArg.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntString;

struct UnkUserDataOwner;

extern u32 g_unk_7101a20300;              // the build number (fn_7100000980's first store)

static inline UnkUserDataOwner* GetOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// A blackboard seen through its vtable (called through a pointer, so the call stays virtual).
struct UnkBoardCall_ldf97b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};
static inline void Reset(CBlackboard& board) {
    reinterpret_cast<UnkBoardCall_ldf97b4*>(&board)->vf_0x18();
}

// The game manager's members this uses (game/UnkGameManager.h leaves most of them as padding).
struct UnkGameManagerBoards_ldf97b4 {
    u8 pad_0x0[0x7f0];
    CRntString field_0x7f0;  // the profile's name
    CBlackboard field_0x820;  // the archive blackboard
    u8 pad_0x910[0x58];
    CBlackboard field_0x968;
    u8 pad_0xa58[0x58];
    CBlackboard field_0xab0;
    u8 pad_0xba0[0x58];
    CBlackboard field_0xbf8;
    u8 pad_0xce8[0x58];
    CBlackboard field_0xd40;
};
static_assert(__builtin_offsetof(UnkGameManagerBoards_ldf97b4, field_0x820) == 0x820, "layout");
static_assert(__builtin_offsetof(UnkGameManagerBoards_ldf97b4, field_0xd40) == 0xd40, "layout");

// CLEANUP(steering): barrier: keeps the address of the +0x968 blackboard from living across the calls
s32 fn_7100df97b4(UnkGameManager* manager, const CRntString& name, bool a, bool b) {
    auto* self = reinterpret_cast<UnkGameManagerBoards_ldf97b4*>(manager);
    fn_7101203768(GetOwner());
    fn_7100dee46c(manager);
    CRntString_Assign(&self->field_0x7f0, &name);
    fn_7101047ea8(&self->field_0x820);
    Reset(self->field_0x968);
    Reset(self->field_0xab0);
    Reset(self->field_0xbf8);
    Reset(self->field_0xd40);
    fn_7101047ea8(&self->field_0x820);

    fn_7100000790("Init.InitDefaultSettings", g_empty_text);

    const base::global::CStrId& key = GameManagerIdTable().field_0x1148;
    CGameBBPropID& version = Qid(g_unk_7172758bf0);
    if (CBlackboard::CSection* section = fn_71010472e0(&self->field_0x820, key)) {
        if (!self->field_0x820.field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<s32>();
            v.value = &g_unk_7101a20300;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&version), &v);
        }
    }

    Reset(self->field_0xbf8);
    fn_7101047068(&self->field_0xab0, &self->field_0xbf8);
    // Hides where the pointer came from, so the address of its blackboard is made again here.
    UnkGameManager* current = manager;
    asm("" : "+r"(current));
    fn_7101047068(&current->field_0x968, &self->field_0xab0);
    fn_7101198c0c(g_unk_7101d47330);

    if (b) {
        UnkProfileSaveArg arg = {};
        return fn_7100df99f8(current, 2, &arg, a);
    }
    return 0x7fffffff;
}
