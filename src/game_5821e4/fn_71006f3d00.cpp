// Static initialiser of the unit of the ENavigablePathType enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "game/UnkTU1112.h"

using namespace unk_static_init;
#include "base/reflection/TypeObject.h"
enum class ENavigablePathType : s32;
template <> base::reflection::CType base::reflection::TypeObject<ENavigablePathType>::object asm("g_unk_717270c618");

struct UnkStatics_71006f3d00 {
    HeaderIds ids;
};
extern UnkStatics_71006f3d00 g_unk_717270c778 __attribute__((visibility("hidden")));
void fn_71006f3ae8(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006f393c();
extern char g_unk_717270c730[];
extern TypeConverter g_unk_717270c738;
extern TypeConverter g_unk_717270c758;
void fn_71006f3c68(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006f3c74(void* dst, const void* src) __attribute__((visibility("hidden")));

void InitENavigablePathTypeStatics() {
    InitHeaderIds(&g_unk_717270c778.ids);
    InitEnum(&reinterpret_cast<UnkEnumType&>(base::reflection::TypeObject<ENavigablePathType>::object), "ENavigablePathType", fn_71006f3ae8, fn_71006f393c,
             g_unk_717270c730, &g_unk_717270c738, fn_71006f3c68, &g_unk_717270c758, fn_71006f3c74);
}
