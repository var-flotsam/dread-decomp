// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100eeaa48: announces a sub-area change: the script CurrentScenario.OnSubAreaChange gets the four ids and the flag, the central units are told (fn_7100ddb7bc) and the change is queued at +0xa60 (fn_7100ef1608).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CAutsharpAIComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct CSubAreaManager;

// The pooled data behind an id as its text accessor sees it.
struct UnkIdTextData_ovb0190 {
    u8 pad_0x0[0x10];
    CRntString str;
    u8 pad_0x40[0x4];
    s32 reads;
};
static inline const char* Text(const CStrId& id) {
    typedef s32 AnyS32;
    ++*reinterpret_cast<AnyS32*>(&reinterpret_cast<UnkIdTextData_ovb0190*>(id.data)->reads);
    const char* s = reinterpret_cast<UnkIdTextData_ovb0190*>(id.data)->str.data;
    return s ? s : g_empty_text;
}

// The four ids and the flag of the sub-area change, as the deferred call takes them.
struct UnkSubAreaChange_b190 {
    union {
        CStrId prev_a;
    };
    union {
        CStrId prev_b;
    };
    union {
        CStrId cur_a;
    };
    union {
        CStrId cur_b;
    };
    bool flag;
    UnkSubAreaChange_b190(const CStrId& a, const CStrId& b, const CStrId& c, const CStrId& d, bool f)
        : prev_a(a), prev_b(b), cur_a(c), cur_b(d), flag(f) {}
    ~UnkSubAreaChange_b190() {}
};
void fn_7100eeac18(UnkSubAreaChange_b190* self);

struct UnkDoorRegistry_b61;
struct UnkUnit2547;
void fn_7100ddb7bc(UnkUnit2547* self, void* a, void* b, void* c, void* d, bool e);

// The part of the sub-area manager this function reaches: the queue of announced changes.
struct UnkSubAreaManager_ovb0190 {
    u8 pad_0x0[0xa60];
    base::global::CRntVector<UnkSubAreaChange_b190> field_0xa60;  // 0xa60
};

void fn_7100eeaa48(CSubAreaManager* self, const CStrId& prev_a, const CStrId& prev_b, const CStrId& cur_a,
                   const CStrId& cur_b, bool flag) {
    fn_7100000790("CurrentScenario.OnSubAreaChange", "ssssb", Text(prev_a), Text(prev_b), Text(cur_a), Text(cur_b), flag);
    UnkDoorRegistry_b61* reg = g_unk_71726bee10;
    if (!reg) {
        reg = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
        fn_7100ddb6dc(reg);
        g_unk_71726bee10 = reg;
    }
    fn_7100ddb7bc(reinterpret_cast<UnkUnit2547*>(reg), const_cast<CStrId*>(&prev_a), const_cast<CStrId*>(&prev_b),
                  const_cast<CStrId*>(&cur_a), const_cast<CStrId*>(&cur_b), flag);
    UnkSubAreaChange_b190 change(prev_a, prev_b, cur_a, cur_b, flag);
    fn_7100ef1608(&reinterpret_cast<UnkSubAreaManager_ovb0190*>(self)->field_0xa60, &change);
    fn_7100eeac18(&change);
}
