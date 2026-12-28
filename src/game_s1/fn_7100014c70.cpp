// Static initialiser of an enum-type registration: builds the enum info object for
// "base::animation::EBlendFunction", registers its destructor with atexit and adds it to the registry, then
// fills two handler records (value pairs taken from the enum info and the first enum's info)
// and registers both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTU22.h"
#include "game/UnkTUInit.h"
#include "base/UnkEnumInfo.h"
#include "base/reflection/TypeObject.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

// The reflected int and unsigned types (base/reflection/ReflectedAttributes.h), seen through the
// placeholder.
template <const base::reflection::CType* (*Getter)()>
static inline UnkEnumInfo* TypeOf() {
    return reinterpret_cast<UnkEnumInfo*>(const_cast<base::reflection::CType*>(Getter()));
}

namespace base::animation { enum class EBlendFunction : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object asm("g_unk_7101d4d5d0");
extern u8 g_unk_7101d4d6e8[];
extern base::reflection::TypeConverter g_unk_7101d4d6f0;
extern base::reflection::TypeConverter g_unk_7101d4d710;

void fn_710001449c();
void fn_7100014be4(void* dst, const void* src) HIDDEN;
void fn_7100014bf0(void* dst, const void* src) HIDDEN;

void RegisterEBlendFunctionEnum() {
    {
        CStrId name("base::animation::EBlendFunction", true);
        fn_71000145e8(&base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object, &name, fn_710001449c, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d4d6e8, &base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object);
    u64 a = base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object.desc_0x8->field_0x30;
    u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    g_unk_7101d4d6f0.from = a;
    g_unk_7101d4d6f0.to = b;
    g_unk_7101d4d6f0.convert = fn_7100014be4;
    g_unk_7101d4d6f0.next = nullptr;
    fn_71000a16c4(&g_unk_7101d4d6f0);
    u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    u64 d = base::reflection::TypeObject<base::animation::EBlendFunction, UnkEnumInfo>::object.desc_0x8->field_0x30;
    g_unk_7101d4d710.from = c;
    g_unk_7101d4d710.to = d;
    g_unk_7101d4d710.convert = fn_7100014bf0;
    g_unk_7101d4d710.next = nullptr;
    fn_71000a16c4(&g_unk_7101d4d710);
}
