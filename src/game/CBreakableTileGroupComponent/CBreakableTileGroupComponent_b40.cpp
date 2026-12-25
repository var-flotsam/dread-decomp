// CBreakableTileGroupComponent unit (tools/tu_map.py unit 1167): fn_7100758388 is an assignment of a
// record: three words, a string id (copied), the flag at +0x40, then the array of 0x40-byte entries at
// +0x18 taken over from the other record (base::global::CRntVector's move assignment; the entries are destroyed
// through their vtables first).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTileEntry_bt.h"
#include "types.h"

struct UnkTileRecord_bt {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    base::global::CStrId field_0x10;
    base::global::CRntVector<UnkTileEntry_bt> field_0x18;
    bool field_0x40;
};

UnkTileRecord_bt* fn_7100758388(UnkTileRecord_bt* self, UnkTileRecord_bt* other) {
    self->field_0x0 = other->field_0x0;
    self->field_0x4 = other->field_0x4;
    self->field_0x8 = other->field_0x8;
    self->field_0x10 = other->field_0x10;
    self->field_0x40 = other->field_0x40;
    self->field_0x18 = static_cast<base::global::CRntVector<UnkTileEntry_bt>&&>(other->field_0x18);
    return self;
}
