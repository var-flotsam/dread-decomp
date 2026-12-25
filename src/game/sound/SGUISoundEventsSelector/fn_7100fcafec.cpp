// Destructors (complete and deleting) of an object holding an array of (8 bytes, string id) entries: restores
// the vtable, releases the ids and frees the array, then runs the base destructor (which resets
// and destroys its name string, fn_710007ed40 and CRntString's destructor) and frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkIdEntry_0x10 {
    u64 field_0x0;
    UnkStrIdTwoStep id;
};

struct UnkNamedBase_0x38 {
    void** vtable;
    CRntString name;

    ~UnkNamedBase_0x38() {
        vtable = &g_unk_7101cabad0[2];
        CRntString_Clear(&name);
    }
};

struct UnkIdArrayOwner_7100fcafec : UnkNamedBase_0x38 {
    u8 unk_0x38[0x98];
    base::global::CRntVector<UnkIdEntry_0x10> entries;

    inline ~UnkIdArrayOwner_7100fcafec() {
        vtable = &g_unk_7101caba40[2];
        entries.Free();
    }
};

void fn_7100fcaeec(UnkIdArrayOwner_7100fcafec& self) {
    self.~UnkIdArrayOwner_7100fcafec();
}

void fn_7100fcafec(UnkIdArrayOwner_7100fcafec& self) {
    delete &self;
}
