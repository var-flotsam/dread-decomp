// CCharClassModifyBumpedActionTrack unit: default constructor of the class with four empty string ids.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CTrack.h"
#include "base/reflection/UnkClassGetters.h"
#include "types.h"

using base::global::CStrId;

struct UnkClass;
struct UnkRoot;
void fn_710006afb8(UnkRoot* self, UnkClass* cls);
extern UnkClass g_unk_71727abcd8 __attribute__((visibility("hidden")));
extern void* g_unk_7101aa7c88[];  // the four-id class's vtable

struct UnkRoot {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;

    explicit UnkRoot(UnkClass* cls) { fn_710006afb8(this, cls); }
};

struct UnkFourIds : UnkRoot {
    CStrId field_0x18;
    CStrId field_0x20;
    CStrId field_0x28;
    CStrId field_0x30;

    explicit UnkFourIds(UnkClass* cls)
        : UnkRoot(cls),
          field_0x18((vtable = g_unk_7101aa7c88 + 2, CStrId("", true))),
          field_0x20("", true),
          field_0x28("", true),
          field_0x30("", true) {}
};

void fn_7100d1b8c4(UnkFourIds* self) {
    fn_7100d1b068();
    new (self) UnkFourIds(&g_unk_71727abcd8);
}
