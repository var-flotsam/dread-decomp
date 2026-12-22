// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): whether a change between two keys changes the names to
// keep; if so (or with `all`), copies both lists of names out. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkIdList;

void fn_7100eeb87c(CSubAreaManager* self, const CStrId* key, CRntVector<CStrId>* out);

// Reads through the growing accessor, though the index is always in range.
static inline bool Contains(CRntVector<CStrId>& names, const CStrId& id) {
    for (u32 i = 0; i < names.count; ++i)
        if (names.GrowAt(i) == id)
            return true;
    return false;
}

bool fn_7100ee8470(CSubAreaManager* self, void* prev, void* cur, UnkIdList* list, UnkIdSet* set, bool all) {
    CRntVector<CStrId>* curOut = reinterpret_cast<CRntVector<CStrId>*>(list);
    CRntVector<CStrId>* prevOut = reinterpret_cast<CRntVector<CStrId>*>(set);
    curOut->Clear();
    prevOut->Clear();

    CRntVector<CStrId> curNames(0xf);
    fn_7100eeb87c(self, static_cast<const CStrId*>(cur), &curNames);
    CRntVector<CStrId> prevNames(0xf);
    fn_7100eeb87c(self, static_cast<const CStrId*>(prev), &prevNames);

    bool changed = all;
    for (const CStrId& id : curNames) {
        if (!Contains(prevNames, id)) {
            changed = true;
            break;
        }
    }
    for (const CStrId& id : prevNames) {
        if (changed || !Contains(curNames, id)) {
            changed = true;
            break;
        }
    }
    if (changed) {
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(curOut), reinterpret_cast<const UnkStruct_0x28*>(&curNames));
        fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(prevOut),
                      reinterpret_cast<const UnkStruct_0x28*>(&prevNames));
    }

    prevNames.Free();
    curNames.Free();
    return changed;
}
