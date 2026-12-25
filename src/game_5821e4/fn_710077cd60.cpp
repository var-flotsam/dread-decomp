// Static initialiser of the unit of the darkness::EDarknessPreset enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710077cd60 {
    HeaderIds ids;
};
extern UnkStatics_710077cd60 g_unk_7172715900 __attribute__((visibility("hidden")));
void fn_710077ca20();
namespace darkness { enum class EDarknessPreset : u32; }
template <> UnkEnumType base::reflection::TypeObject<darkness::EDarknessPreset, UnkEnumType>::object asm("g_unk_71727157e0");
void fn_710077cb6c(UnkEnumType* type, const CStrId& name, void (*)(), void*);
extern char g_unk_71727158f8[];

void InitEDarknessPresetStatics() {
    InitHeaderIds(&g_unk_7172715900.ids);
    {
        CStrId n("darkness::EDarknessPreset", true);
        fn_710077cb6c(&base::reflection::TypeObject<darkness::EDarknessPreset, UnkEnumType>::object, n, fn_710077ca20, nullptr);
    }
    __cxa_atexit(CEnumType_Destroy, &base::reflection::TypeObject<darkness::EDarknessPreset, UnkEnumType>::object, g_unk_7101a19000);
    fn_710009ec00(g_unk_71727158f8, &base::reflection::TypeObject<darkness::EDarknessPreset, UnkEnumType>::object);
}
