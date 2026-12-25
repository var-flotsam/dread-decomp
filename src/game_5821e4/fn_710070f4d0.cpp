// Static initialiser of the unit of the CAnimationPrefix::SPrefix::Enum enum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkStaticInit.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_710070f4d0 {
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
    StrIdBase field_0x80;
    StrIdBase field_0x88;
    StrIdBase field_0x90;
    StrIdBase field_0x98;
    StrIdBase field_0xa0;
    StrIdBase field_0xa8;
    StrIdBase field_0xb0;
};
extern UnkStatics_710070f4d0 g_unk_717270e130 __attribute__((visibility("hidden")));
namespace CAnimationPrefix::SPrefix { enum class Enum : u32; }
template <> UnkEnumType base::reflection::TypeObject<CAnimationPrefix::SPrefix::Enum, UnkEnumType>::object asm("g_type_CAnimationPrefix_SPrefix_Enum");
void fn_710070ef18(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_710070e70c();
extern char g_unk_717270e0e8[];
extern TypeConverter g_unk_717270e0f0;
extern TypeConverter g_unk_717270e110;
void fn_710070f32c(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_710070f338(void* dst, const void* src) __attribute__((visibility("hidden")));

void InitAnimationPrefixEnumStatics() {
    InitHeaderIds(&g_unk_717270e130.ids);
    InitEnum(&base::reflection::TypeObject<CAnimationPrefix::SPrefix::Enum, UnkEnumType>::object, "CAnimationPrefix::SPrefix::Enum", fn_710070ef18, fn_710070e70c,
             g_unk_717270e0e8, &g_unk_717270e0f0, fn_710070f32c, &g_unk_717270e110, fn_710070f338);
    InitId(&g_unk_717270e130.field_0x18, "water");
    InitId(&g_unk_717270e130.field_0x20, "speedbooster");
    InitId(&g_unk_717270e130.field_0x28, "speedbooster45up");
    InitId(&g_unk_717270e130.field_0x30, "left");
    InitId(&g_unk_717270e130.field_0x38, "right");
    InitId(&g_unk_717270e130.field_0x40, "patrol");
    InitId(&g_unk_717270e130.field_0x48, "search");
    InitId(&g_unk_717270e130.field_0x50, "chase");
    InitId(&g_unk_717270e130.field_0x58, "chase2");
    InitId(&g_unk_717270e130.field_0x60, "chasereachable");
    InitId(&g_unk_717270e130.field_0x68, "combat");
    InitId(&g_unk_717270e130.field_0x70, "flee");
    InitId(&g_unk_717270e130.field_0x78, "brokenshield");
    InitId(&g_unk_717270e130.field_0x80, "grab2");
    InitId(&g_unk_717270e130.field_0x88, "grabwater");
    InitId(&g_unk_717270e130.field_0x90, "protoemmytuto");
    InitId(&g_unk_717270e130.field_0x98, "preseta");
    InitId(&g_unk_717270e130.field_0xa0, "presetb");
    InitId(&g_unk_717270e130.field_0xa8, "presetc");
    InitId(&g_unk_717270e130.field_0xb0, "");
}
