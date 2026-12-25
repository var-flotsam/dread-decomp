// CMapAcquisitionComponent's static initialiser: the unit header, the component's id, a plain and
// an extended bool property, and the class's registration.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CMapAcquisitionComponent.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"

// The unit's data (its statics, merged into one block).
struct UnkMapAcquisitionTU {
    UnkTUHeader header;
    u64 field_0x18;
    UnkReflType type;  // 0x20
};

extern UnkMapAcquisitionTU g_unk_7172750e58 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172750da0;
extern char g_unk_7101a92110[];
extern char g_unk_7101a92168[];
void fn_7100a88028(UnkProperty* p);
void fn_7100a84880(void* p);
void fn_7100a848f8(void* p);
extern char g_unk_7172750e10;

void CMapAcquisitionComponent_InitStatics() {
    UnkMapAcquisitionTU& tu = g_unk_7172750e58;
    InitHeader(tu.header);
    new (&g_unk_7172750da0) CStrId("MAP", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172750da0, &g_unk_7101a19000);
    InitPropertyVtableFirst(&g_unk_7172750da8, reinterpret_cast<void**>(g_unk_7101a92110), g_unk_71726db788,
                            "Used", refl_TypeOf<base::reflection::ValueType<bool>>(), fn_7100a88028, fn_7100a84880);
    InitPropertyEx(&g_unk_7172750dd0, g_unk_7101a45fe8, g_unk_71726db788,
                   reinterpret_cast<void**>(g_unk_7101a92168), fn_71002ef5bc, "Acquired",
                   refl_TypeOf<base::reflection::ValueType<bool>>(), reinterpret_cast<void (*)(UnkPropertyEx<>*)>(fn_7100a88028),
                   fn_7100a848f8);
    fn_7100a849c8();
    fn_710009ec00(&g_unk_7172750e10, &tu.type);
}
