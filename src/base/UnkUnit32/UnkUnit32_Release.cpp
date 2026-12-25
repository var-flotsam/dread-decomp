// From unit 32 of tools/tu_map.py (0x71000255c4-0x7100027774): the release of a resource reference
// (base/UnkStrIdPathPair.h: the string id, then the file-path id, then the counted resource, each
// left empty), its destructor (the release, then the members) and its copy assignment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "types.h"

static inline void Drop(base::core::CAsset* r) {
    if (--r->ref_count == 0)
        fn_710001737c(r);
}

void fn_7100027044(base::core::CAssetLink* self) {
    self->ids.id.~CStrId();
    self->ids.path.~CFilePathStrId();
    if (base::core::CAsset* r = self->resource) {
        Drop(r);
        self->resource = nullptr;
    }
}

// The same object as callers outside the unit name it.
struct UnkIdPair;

void fn_7100026f70(UnkIdPair* pair) {
    base::core::CAssetLink* self = reinterpret_cast<base::core::CAssetLink*>(pair);
    fn_7100027044(self);
    if (base::core::CAsset* r = self->resource)
        Drop(r);
    self->ids.path.~CFilePathStrId();
    self->ids.id.~CStrId();
}
