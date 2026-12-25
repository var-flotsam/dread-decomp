// Unit 2563 (CMinimapData hint): appends a string-id keyed record (sub-object, u16 array, four words) to a
// keyed array, growing it when full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkPart48.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU83.h"
#include "game/UnkU16Array_b0228.h"
#include "types.h"

using base::global::CStrId;

// The sub-object, copied by fn_71000cbae4.
struct UnkSub_le56058 {
    alignas(8) u8 data[0x28];
    UnkSub_le56058() = default;
    UnkSub_le56058(const UnkSub_le56058& o) {
        fn_71000cbae4(reinterpret_cast<UnkPart48*>(this), reinterpret_cast<const UnkPart48*>(&o));
    }
};

struct UnkKeyedRecord_le56058 {
    UnkSub_le56058 sub;      // 0x0
    UnkU16Array_b0228 list;  // 0x28
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;

    UnkKeyedRecord_le56058(const UnkKeyedRecord_le56058& o)
        : sub(o.sub), list(o.list), field_0x50(o.field_0x50), field_0x54(o.field_0x54), field_0x58(o.field_0x58),
          field_0x5c(o.field_0x5c) {}
};
static_assert(sizeof(UnkKeyedRecord_le56058) == 0x60, "layout");

struct UnkKeyedRecords_le56058 {
    UnkKeyedRecord_le56058* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

void fn_7100e56058(UnkKeyedRecords_le56058* self, const CStrId* key, const UnkKeyedRecord_le56058* item) {
    if (self->count == self->capacity)
        fn_7100e56814(self, self->step + self->count);
    new (&self->keys[self->count]) CStrId(*key);
    new (&self->values[self->count]) UnkKeyedRecord_le56058(*item);
    ++self->count;
}
