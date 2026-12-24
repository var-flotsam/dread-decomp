// Static initialiser of the unit of CChozoWarriorAIComponent and its ETransformationType enum.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710049d630 {
    HeaderIds ids;
    StrIdBase field_0x18;
    StrIdBase field_0x20;
    StrIdBase field_0x28;
    StrIdBase field_0x30;
    StrIdBase field_0x38;
    StrIdBase field_0x40;
    StrIdBase field_0x48;
    StrIdBase field_0x50;
    StrIdBase field_0x58;
    u8 pad_0x60[0x28];
    u8 field_0x88[8];
    u8 pad_0x90[0x10];
    u8 field_0xa0[8];
};
extern UnkStatics_710049d630 g_unk_71726d1248 __attribute__((visibility("hidden")));
void fn_7100497b38(void* self, const StrIdBase* ids, u64 count);
void fn_7100497e30(void* self);  // its destructor, as registered
extern char g_unk_71726d10e0[];
namespace CChozoWarriorAIComponent { enum class ETransformationType : s32; }
template <> UnkEnumType base::reflection::TypeObject<CChozoWarriorAIComponent::ETransformationType, UnkEnumType>::object asm("g_type_CChozoWarriorAIComponent_ETransformationType");
void fn_7100498514(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100498308();
extern char g_unk_71726d1200[];
extern TypeConverter g_unk_71726d1208;
extern TypeConverter g_unk_71726d1228;
void fn_710049d3d4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710049d3e0(void* dst, const void* src) __attribute__((visibility("hidden")));

void CChozoWarriorAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_71726d1248.ids);
    InitId(&g_unk_71726d1248.field_0x18, "shield");
    InitId(&g_unk_71726d1248.field_0x20, "shieldgrapple");
    InitId(&g_unk_71726d1248.field_0x28, "block_ghost_aura");
    InitId(&g_unk_71726d1248.field_0x30, "attack_walljump_init");
    InitId(&g_unk_71726d1248.field_0x38, "transformation");
    InitId(&g_unk_71726d1248.field_0x40, "transformation_quick_init");
    InitId(&g_unk_71726d1248.field_0x48, "transformation_quick");
    InitId(&g_unk_71726d1248.field_0x50, "chozowarrior_transformation");
    InitId(&g_unk_71726d1248.field_0x58, "CChozoWarriorAIComponent");
    [] {
        UnkStrIdTmp ids[] = {UnkStrIdTmp("attack_walljump_end1", true), UnkStrIdTmp("attack_walljump_end2", true), UnkStrIdTmp("attack_walljump_end3", true)};
        fn_7100497b38(g_unk_71726d1248.field_0x88, ids, 3);
    }();
    __cxa_atexit(fn_7100497e30, g_unk_71726d1248.field_0x88, g_unk_7101a19000);
    fn_7100497f2c();
    fn_710009ec00(g_unk_71726d10e0, g_unk_71726d1248.field_0xa0);
    InitEnum(&base::reflection::TypeObject<CChozoWarriorAIComponent::ETransformationType, UnkEnumType>::object, "CChozoWarriorAIComponent::ETransformationType", fn_7100498514, fn_7100498308,
             g_unk_71726d1200, &g_unk_71726d1208, fn_710049d3d4, &g_unk_71726d1228, fn_710049d3e0);
}
