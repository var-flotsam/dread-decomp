// CEmmyForestAIComponent's unit (tools/tu_map.py unit 784): a reflected invoker on the component (+8 of the
// object): clears the byte at +0x2a700, then looks up two named entries (the unit's static ids) in the list
// owner reached through +0x29558 (+0x10 of it; fn_7100772cb0) and passes each one found (+0x58 of it) to
// fn_710110f8ac. Returns the empty value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CEmmyForestAIComponent.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1176NamedList.h"
#include "game/UnkTU2702.h"
#include "reflected/CEmmyForestAIComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkEmmyForestHolder_A2_b72 {
    u8 pad_0x0[0x10];
    UnkNamedList_7100772cb0* list;
};

struct UnkEmmyForestLink_A2_b72 {
    UnkEmmyForestHolder_A2_b72* holder;
    UnkNamedList_7100772cb0* List() const { return holder ? holder->list : nullptr; }
};

UnkReflValue CEmmyForestAIComponent_InvokeStopWeightedEdges(void*, char* obj) {
    char* self = static_cast<char*>(reinterpret_cast<UnkReflTypedPtr*>(obj)->ptr);
    UnkEmmyForestLink_A2_b72& link = *reinterpret_cast<UnkEmmyForestLink_A2_b72*>(self + 0x29558);
    reinterpret_cast<CEmmyForestAIComponent*>(self)->field_0x2a700 = false;
    if (link.List()) {
        UnkNamedEntry_7100772cb0* a = fn_7100772cb0(link.List(), &g_unk_71726dbe18);
        UnkNamedEntry_7100772cb0* b = fn_7100772cb0(link.List(), &g_unk_71726dbe20);
        if (a)
            fn_710110f8ac(self, a->field_0x58);
        if (b)
            fn_710110f8ac(self, b->field_0x58);
    }
    return base::reflection::refl_EmptyValue();
}
