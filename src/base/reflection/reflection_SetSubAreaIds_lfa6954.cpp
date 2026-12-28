// base::reflection's unit (tools/tu_map.py): sets an object's two named ids (+0x10, +0x18),
// builds their "subarea_..." file-path id (fn_7100fa6ad0) into +0x20 and resets the value at +0xc8 and
// the two flags after it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/UnkPathId_lfa6ad0.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkNamedId_lfa6ad0;

UnkPathId_lfa6ad0 fn_7100fa6ad0(UnkNoArg, const UnkNamedId_lfa6ad0* area, const UnkNamedId_lfa6ad0* first,
                                const UnkNamedId_lfa6ad0* second);

struct UnkSubAreaRef_lfa6954 {
    u8 pad_0x0[0x10];
    CStrId first;          // 0x10
    CStrId second;         // 0x18
    CFilePathStrId path;   // 0x20
    u8 pad_0x28[0xa0];
    f32 field_0xc8;
    bool field_0xcc;
    bool field_0xcd;
};

void fn_7100fa6954(UnkSubAreaRef_lfa6954* self, const CStrId* area, const CStrId* first, const CStrId* second) {
    self->first = *first;
    self->second = *second;
    UnkPathId_lfa6ad0 built = fn_7100fa6ad0(UnkNoArg(), reinterpret_cast<const UnkNamedId_lfa6ad0*>(area),
                                            reinterpret_cast<const UnkNamedId_lfa6ad0*>(first),
                                            reinterpret_cast<const UnkNamedId_lfa6ad0*>(second));
    CFilePathStrId& path = static_cast<CFilePathStrId&>(built.id);
    self->path = static_cast<CFilePathStrId&&>(path);
    path.~CFilePathStrId();
    self->field_0xc8 = -1.0f;
    self->field_0xcc = false;
    self->field_0xcd = false;
}
