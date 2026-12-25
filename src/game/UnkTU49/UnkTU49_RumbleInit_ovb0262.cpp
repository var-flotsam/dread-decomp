// Unit 49's static initialiser (helpers in game/UnkTUInit.h): the TU's "sources" and "binaries" ids, the
// enum base::input::ERumbleType with its converters to and from the integer type, and the class
// base::input::TRumbleFileData.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"
namespace base::input { enum class ERumbleType : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::input::ERumbleType>::object asm("g_type_base_input_ERumbleType");

struct UnkRumbleHeader_ovb0262w {
    CStrId sources;
    CStrId binaries;
};

extern UnkRumbleHeader_ovb0262w g_unk_7101d586b0 __attribute__((visibility("hidden")));
extern char g_unk_7101d58528;
extern base::reflection::TypeConverter g_unk_7101d58530;
extern base::reflection::TypeConverter g_unk_7101d58550;
extern UnkReflType g_unk_7101d58570;
extern char g_unk_7101d586a8;
void fn_710007131c(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_71000710b0();
void fn_71000716a0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71000716ac(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71000714f0(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_710007149c();

void InitRumbleReflectionStatics() {
    new (&g_unk_7101d586b0.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7101d586b0.sources, &g_unk_7101a19000);
    new (&g_unk_7101d586b0.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7101d586b0.binaries, &g_unk_7101a19000);
    UnkReflType* rumble_type = reinterpret_cast<UnkReflType*>(&base::reflection::TypeObject<base::input::ERumbleType>::object);
    InitEnum(rumble_type, "base::input::ERumbleType", fn_710007131c, fn_71000710b0);
    fn_710009ec00(&g_unk_7101d58528, &base::reflection::TypeObject<base::input::ERumbleType>::object);
    InitEnumConverters(rumble_type, g_unk_7101d58530, fn_71000716a0, g_unk_7101d58550, fn_71000716ac);
    InitClass(&g_unk_7101d58570, "base::input::TRumbleFileData", fn_71000714f0, fn_710007149c);
    fn_710009ec00(&g_unk_7101d586a8, &g_unk_7101d58570);
}
