// Static initialiser of CXParasiteAIComponent's unit (with the CXParasiteAIComponent::EXParasiteBehaviorType enum).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71006e5b10 {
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
    StrIdBase field_0x60;
    StrIdBase field_0x68;
    StrIdBase field_0x70;
    StrIdBase field_0x78;
    u8 pad_0x80[0x8];
    u8 field_0x88[8];
};
extern UnkStatics_71006e5b10 g_unk_717270b898 __attribute__((visibility("hidden")));
namespace CXParasiteAIComponent { enum class EXParasiteBehaviorType : s32; }
template <> UnkEnumType base::reflection::TypeObject<CXParasiteAIComponent::EXParasiteBehaviorType, UnkEnumType>::object asm("g_type_CXParasiteAIComponent_EXParasiteBehaviorType");
void fn_71006e590c(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71006e5520();
extern char g_unk_717270b828[];
extern TypeConverter g_unk_717270b830;
extern TypeConverter g_unk_717270b850;
void fn_71006ebac8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71006ebad4(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_717270b880[];

void CXParasiteAIComponent_InitStatics() {
    InitHeaderIds(&g_unk_717270b898.ids);
    InitEnum(&base::reflection::TypeObject<CXParasiteAIComponent::EXParasiteBehaviorType, UnkEnumType>::object, "CXParasiteAIComponent::EXParasiteBehaviorType", fn_71006e590c, fn_71006e5520,
             g_unk_717270b828, &g_unk_717270b830, fn_71006ebac8, &g_unk_717270b850, fn_71006ebad4);
    InitClassId(&g_unk_717270b898.field_0x18, "CXParasiteAIComponent");
    InitId(&g_unk_717270b898.field_0x20, "v3StayPos");
    InitId(&g_unk_717270b898.field_0x28, "v3PowerBombPos");
    InitId(&g_unk_717270b898.field_0x30, "fInitTime");
    InitId(&g_unk_717270b898.field_0x38, "fWanderTime");
    InitId(&g_unk_717270b898.field_0x40, "bCanBeAbsorbed");
    InitId(&g_unk_717270b898.field_0x48, "bIsBeingAttracted");
    InitId(&g_unk_717270b898.field_0x50, "sEntityName");
    InitId(&g_unk_717270b898.field_0x58, "bResetWanderCenter");
    InitId(&g_unk_717270b898.field_0x60, "Speed");
    InitId(&g_unk_717270b898.field_0x68, "Angle");
    InitId(&g_unk_717270b898.field_0x70, "AbsorptionAngle");
    InitId(&g_unk_717270b898.field_0x78, "traileffect");
    fn_71006e5f28();
    fn_710009ec00(g_unk_717270b880, g_unk_717270b898.field_0x88);
}
