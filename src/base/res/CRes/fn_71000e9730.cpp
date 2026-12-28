// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkAtExit.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkResType.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/res/CRes.h"
#include "game/UnkTU0.h"

extern u8 g_unk_7101d676d1[];              // the unit's list of reflected types

// The unit's statics after its resource types: its copies of the two header-defined string ids
// and the type object the unit registers.
struct UnkStatics_71000e9730 {
    base::global::CStrId field_0x0;  // 0x0, "sources"
    base::global::CStrId field_0x8;  // 0x8, "binaries"
    u8 pad_0x10[0x68];
    base::reflection::CClass field_0x78;  // 0x78
};
extern UnkStatics_71000e9730 g_unk_7101d677d8 __attribute__((visibility("hidden")));

// The unit's static initialiser: the string ids, the class's registration and the rumble and
// lut resource types.
void fn_71000e9730() {
    CStrId_Construct(&g_unk_7101d677d8.field_0x0, "sources", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7101d677d8.field_0x0, g_unk_7101a19000);
    CStrId_Construct(&g_unk_7101d677d8.field_0x8, "binaries", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7101d677d8.field_0x8, g_unk_7101a19000);

    fn_71000e8a5c();
    fn_710009ec00(g_unk_7101d676d1, &g_unk_7101d677d8.field_0x78);

    {
        UnkResFormat format;
        const char* sources[] = {".vib"};
        fn_7100004578(&format, "base::input::TRumbleFileData", ".bnvib", sources, 1);
        fn_7100004698(const_cast<UnkResType*>(&g_unk_7101d676d8), "rumble", &format, 1);
        fn_7100004a44(&format);
    }
    fn_7100000250(fn_7100004b94, const_cast<UnkResType*>(&g_unk_7101d676d8), g_unk_7101a19000);

    {
        UnkResFormat format;
        const char* sources[] = {".lut"};
        fn_7100004578(&format, "base::global::CLut", ".blut", sources, 1);
        fn_7100004698(const_cast<UnkResType*>(&g_unk_7101d67758), "lut", &format, 1);
        fn_7100004a44(&format);
    }
    fn_7100000250(fn_7100004b94, const_cast<UnkResType*>(&g_unk_7101d67758), g_unk_7101a19000);
}
