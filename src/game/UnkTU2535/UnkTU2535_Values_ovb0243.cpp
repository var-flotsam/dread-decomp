// Unit 2535 of tools/tu_map.py (no name hint): reflected invokers over an array of type-erased values built from
// the object at +8 of the call's object (fn_7100ad2fac): one returns it as a value of the list type of the class
// attribute, the other joins it into a string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CGameLink.h"
#include "game/UnkTU1632.h"
#include "game/UnkTU2535.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;
using base::global::CRntString;
using base::global::CStrId;

struct UnkReflType;
char* fn_7100ad2fac(char* self, char* source);

// The values the callee builds in place.
struct UnkValueList_a5368 {
    union {
        base::global::CRntVector<ErasedValue> values;
    };
    UnkValueList_a5368() {}
    ~UnkValueList_a5368() { values.Free(); }
};

UnkReflValue fn_7100da5368(void*, char* obj) {
    UnkValueList_a5368 list;
    auto* link = static_cast<CBaseGameLink*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    fn_7100ad2fac(reinterpret_cast<char*>(&list), reinterpret_cast<char*>(&link->path));
    const CType* type = reinterpret_cast<const CType*>(fn_710025d654());
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &list, 0);
    return r;
}

// The values the callee builds in place.
struct UnkValueList_a5184 {
    union {
        base::global::CRntVector<ErasedValue> values;
    };
    UnkValueList_a5184() {}
    ~UnkValueList_a5184() { values.Free(); }
};

// Room for a string id that the out-of-line constructor (fn_7100000850) builds; it is left
// without a destructor, since its string is always handed on.
union UnkStrIdSlot_a5184 {
    CStrId id;
    UnkStrIdSlot_a5184() {}
    ~UnkStrIdSlot_a5184() {}
};

union UnkStrHolder_a5184 {
    CRntString str;
    UnkStrHolder_a5184() {}
    ~UnkStrHolder_a5184() {}
};

CStrId* fn_7100da5184(CStrId* self, char* source) {
    UnkStrIdSlot_a5184 slot;
    UnkStrHolder_a5184 holder;
    UnkValueList_a5184 list;
    auto* link = reinterpret_cast<CBaseGameLink*>(source);
    fn_7100ad2fac(reinterpret_cast<char*>(&list), reinterpret_cast<char*>(&link->path));
    new (&holder.str) CRntString(JoinValueListIntoSeparatedString(&list));
    CStrId_ConstructFromRntString(&slot.id, holder.str, true);
    self->ReleaseAndTake(slot.id);
    holder.str.~CRntString();
    return self;
}
