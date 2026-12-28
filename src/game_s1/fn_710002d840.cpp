// Static initialiser of an enum-type registration: builds the enum info object for
// "gameeditor::EEditorModeDataFlow", registers its destructor with atexit and adds it to the registry, then
// fills two handler records (value pairs taken from the enum info and the first enum's info)
// and registers both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTU36.h"
#include "game/UnkTUInit.h"
#include "base/UnkEnumInfo.h"
#include "base/reflection/TypeObject.h"
namespace gameeditor { enum class EEditorModeDataFlow : s32; }
template <> base::reflection::CType base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object asm("g_type_gameeditor_EEditorModeDataFlow");

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

// The reflected int and unsigned types (base/reflection/ReflectedAttributes.h), seen through the
// placeholder.
template <const base::reflection::CType* (*Getter)()>
static inline UnkEnumInfo* TypeOf() {
    return reinterpret_cast<UnkEnumInfo*>(const_cast<base::reflection::CType*>(Getter()));
}

extern u8 g_unk_7101d55120[];
extern base::reflection::TypeConverter g_unk_7101d55128;
extern base::reflection::TypeConverter g_unk_7101d55148;

void fn_710002d420();
void fn_710002d7ac(void* dst, const void* src) HIDDEN;
void fn_710002d7b8(void* dst, const void* src) HIDDEN;
void fn_710002d62c(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);

void RegisterEEditorModeDataFlowEnum() {
    {
        CStrId name("gameeditor::EEditorModeDataFlow", true);
        fn_710002d62c(&reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object), &name, fn_710002d420, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object), &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d55120, &reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object));
    u64 a = reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object).desc_0x8->field_0x30;
    u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    g_unk_7101d55128.from = a;
    g_unk_7101d55128.to = b;
    g_unk_7101d55128.convert = fn_710002d7ac;
    g_unk_7101d55128.next = nullptr;
    fn_71000a16c4(&g_unk_7101d55128);
    u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    u64 d = reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object).desc_0x8->field_0x30;
    g_unk_7101d55148.from = c;
    g_unk_7101d55148.to = d;
    g_unk_7101d55148.convert = fn_710002d7b8;
    g_unk_7101d55148.next = nullptr;
    fn_71000a16c4(&g_unk_7101d55148);
}
