// Static initialiser of the CGrabComponent unit: its string ids, the class registration, the
// CGrabComponent::ELinkMode enum and the registry of grabbing components (an empty list).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/UnkSList.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CGrabComponent.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

extern char g_unk_7172a08f50[];
namespace CGrabComponent { enum class ELinkMode : s32; }
template <> UnkEnumType base::reflection::TypeObject<CGrabComponent::ELinkMode, UnkEnumType>::object asm("g_type_CGrabComponent_ELinkMode");
void fn_710113a9ec(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710113a840();
extern char g_unk_7172a09070[];
extern TypeConverter g_unk_7172a09078;
extern TypeConverter g_unk_7172a09098;
void fn_710113f520(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710113f52c(void* dst, const void* src) __attribute__((visibility("hidden")));

extern char g_unk_7101cb33a8[];
void fn_710113ad50(void* list);

void CGrabComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172a090e8.ids);
    InitId(&g_unk_7172a090e8.field_0x18, "grab");
    InitId(&g_unk_7172a090e8.field_0x20, "Grab");
    fn_710113a334();
    fn_710009ec00(g_unk_7172a08f50, g_unk_7172a090e8.field_0x40);
    InitEnum(&base::reflection::TypeObject<CGrabComponent::ELinkMode, UnkEnumType>::object, "CGrabComponent::ELinkMode", fn_710113a9ec, fn_710113a840,
             g_unk_7172a09070, &g_unk_7172a09078, fn_710113f520, &g_unk_7172a09098, fn_710113f52c);

    UnkGrabList_ovb0057& list = g_unk_7172a090b8;
    list.field_0x0 = reinterpret_cast<u64>(g_unk_7101cb33a8 + 0x10);
    list.count = 0;
    list.head = nullptr;
    list.tail = nullptr;
    list.allocator = GetDefaultAllocator();
    list.flags = 0x13;
    fn_7100000250(fn_710113ad50, &list, g_unk_7101a19000);
}
