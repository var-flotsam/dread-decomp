// CMagnetSlidingBlockComponent's static initialiser: the unit header, the component's id, one bool
// property, the class's registration, four names and the looping vibration file.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CMagnetSlidingBlockComponent.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"

using base::global::CFilePathStrId;

// The unit's data (its statics, merged into one block).
struct UnkMagnetSlidingBlockTU {
    UnkTUHeader header;
    u64 field_0x18;
    CStrId magnet;               // 0x20
    CStrId logic;                // 0x28
    CStrId logic_2;              // 0x30
    CStrId finished;             // 0x38
    CFilePathStrId loop_vibration;  // 0x40
    UnkReflType type;            // 0x48
};

extern UnkMagnetSlidingBlockTU g_unk_71727375b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172737528;
extern char g_unk_7101a82b50[];
void fn_71009217a4(UnkProperty* p);
void fn_710091d7d0(void* p);
extern char g_unk_7172737558;

void CMagnetSlidingBlockComponent_InitStatics() {
    UnkMagnetSlidingBlockTU& tu = g_unk_71727375b0;
    InitHeader(tu.header);
    new (&g_unk_7172737528) CStrId("MAGNET_SLIDING_BLOCK", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172737528, &g_unk_7101a19000);
    InitPropertyVtableFirst(&g_unk_7172737530, reinterpret_cast<void**>(g_unk_7101a82b50), g_unk_71726db788,
                            "FinishedMovement", refl_TypeOf<base::reflection::ValueType<bool>>(), fn_71009217a4, fn_710091d7d0);
    fn_710091d84c();
    fn_710009ec00(&g_unk_7172737558, &tu.type);
    new (&tu.magnet) CStrId("magnet", true);
    fn_7100000250(CStrId_Destroy, &tu.magnet, &g_unk_7101a19000);
    new (&tu.logic) CStrId("MagnetSlidingBlockComponent Logic", true);
    fn_7100000250(CStrId_Destroy, &tu.logic, &g_unk_7101a19000);
    new (&tu.logic_2) CStrId("MagnetSlidingBlockComponent Logic", true);
    fn_7100000250(CStrId_Destroy, &tu.logic_2, &g_unk_7101a19000);
    new (&tu.finished) CStrId("finished", true);
    fn_7100000250(CStrId_Destroy, &tu.finished, &g_unk_7101a19000);
    new (&tu.loop_vibration) CFilePathStrId("props/magnetplatform/platformmagnetbig_loop.bnvib", true);
    fn_7100000250(CFilePathStrId_Destroy, &tu.loop_vibration, &g_unk_7101a19000);
}
