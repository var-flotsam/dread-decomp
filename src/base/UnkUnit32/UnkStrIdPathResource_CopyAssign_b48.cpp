// From unit 32 of tools/tu_map.py: the copy assignment of the id/path resource record (0x18 bytes)
// by copy and move: a copy of `other` (fn_7100027464) is moved into `self` (fn_7100027118) and
// released (fn_7100026f70).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathRecord_b48.h"
#include "game/UnkTU32.h"
#include "types.h"

namespace base::core { class CAssetLink; }
struct UnkIdPair;

UnkStrIdPathRecord_b48* CopyAssignAssetLink(UnkStrIdPathRecord_b48* self, const UnkStrIdPathRecord_b48* other) {
    if (self != other) {
        UnkStrIdPathRecord_b48 tmp;
        fn_7100027464(&tmp, other);
        fn_7100027118(reinterpret_cast<base::core::CAssetLink*>(self), reinterpret_cast<base::core::CAssetLink*>(&tmp));
        fn_7100026f70(reinterpret_cast<UnkIdPair*>(&tmp));
    }
    return self;
}
