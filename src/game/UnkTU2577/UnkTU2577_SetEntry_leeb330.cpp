// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): finds (or appends) the
// record keyed by two string ids and stores two floats in it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecord_eb498;
UnkRecord_eb498* fn_7100eeb498(base::global::CRntVector<UnkRecord_eb498>* self);

static inline UnkEntry_leeb330* Find(base::global::CRntVector<UnkEntry_leeb330>& entries, const CStrId& first,
                                     const CStrId& second) {
    UnkEntry_leeb330* it = entries.data;
    for (UnkEntry_leeb330* end = entries.data + entries.count; it != end; ++it) {
        if (it->first == first && it->second == second)
            break;
    }
    return it;
}

void fn_7100eeb330(void* manager, CStrId* a, CStrId* b, f32 x, f32 y) {
    UnkSubAreaMgr_b190* self = static_cast<UnkSubAreaMgr_b190*>(manager);
    UnkEntry_leeb330* it = Find(self->field_0x990, *a, *b);
    if (it == &self->field_0x990.data[self->field_0x990.count])
        it = reinterpret_cast<UnkEntry_leeb330*>(
            fn_7100eeb498(reinterpret_cast<base::global::CRntVector<UnkRecord_eb498>*>(&self->field_0x990)));
    it->first = *a;
    it->second = *b;
    it->field_0x10 = y;
    it->field_0x14 = x;
}
