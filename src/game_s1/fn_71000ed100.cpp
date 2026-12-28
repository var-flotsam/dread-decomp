// Static initialiser of an enum-type registration: builds the enum info object for
// "base::serialization::EPersistence", registers its destructor with atexit and adds it to the registry, then
// fills two handler records (value pairs taken from the enum info and the first enum's info)
// and registers both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTU89.h"
#include "game/UnkTUInit.h"
#include "base/UnkEnumInfo.h"
#include "base/reflection/TypeObject.h"
namespace base::serialization { enum class EPersistence : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::serialization::EPersistence>::object asm("g_type_base_serialization_EPersistence");

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

// The reflected int and unsigned types (base/reflection/ReflectedAttributes.h), seen through the
// placeholder.
template <const base::reflection::CType* (*Getter)()>
static inline UnkEnumInfo* TypeOf() {
    return reinterpret_cast<UnkEnumInfo*>(const_cast<base::reflection::CType*>(Getter()));
}

extern u8 g_unk_7101d67b08[];
extern base::reflection::TypeConverter g_unk_7101d67b10;
extern base::reflection::TypeConverter g_unk_7101d67b30;

void fn_71000ecda0();
void fn_71000ed06c(void* dst, const void* src) HIDDEN;
void fn_71000ed078(void* dst, const void* src) HIDDEN;
void fn_71000eceec(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);

void RegisterEPersistenceEnumType() {
    {
        CStrId name("base::serialization::EPersistence", true);
        fn_71000eceec(&reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<base::serialization::EPersistence>::object), &name, fn_71000ecda0, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<base::serialization::EPersistence>::object), &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d67b08, &reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<base::serialization::EPersistence>::object));
    u64 a = reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<base::serialization::EPersistence>::object).desc_0x8->field_0x30;
    u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    g_unk_7101d67b10.from = a;
    g_unk_7101d67b10.to = b;
    g_unk_7101d67b10.convert = fn_71000ed06c;
    g_unk_7101d67b10.next = nullptr;
    fn_71000a16c4(&g_unk_7101d67b10);
    u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    u64 d = reinterpret_cast<UnkEnumInfo&>(base::reflection::TypeObject<base::serialization::EPersistence>::object).desc_0x8->field_0x30;
    g_unk_7101d67b30.from = c;
    g_unk_7101d67b30.to = d;
    g_unk_7101d67b30.convert = fn_71000ed078;
    g_unk_7101d67b30.next = nullptr;
    fn_71000a16c4(&g_unk_7101d67b30);
}
