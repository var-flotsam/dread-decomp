// base::file::nx::CDeviceNX's unit (tools/tu_map.py unit 38): counts a use on the held entry
// (+0x44) and forwards to fn_710002e224 with the device's part at +0x10, the entry's part at +0x10,
// the caller's flag and 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/nx/CDeviceNX.h"
#include "base/file/nx/UnkNamedId.h"
#include "base/global/CRntString.h"
#include "base/global/StringPool.h"
#include "types.h"

struct UnkDeviceEntryRef38 {
    base::global::StringPoolEntry* entry;
};

static inline base::global::CRntString* Use38(UnkDeviceEntryRef38* ref) {
    ref->entry->reads++;
    return &ref->entry->string;
}

s32 fn_710002e1fc(u8* self, UnkDeviceEntryRef38* ref, bool flag) {
    return fn_710002e224(&reinterpret_cast<UnkNamedId_710002ddc0*>(self)->name, Use38(ref), flag, true);
}
