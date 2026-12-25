// Static initialiser of an enum-type registration: builds the enum info object for
// "base::serialization::EDeserializeCollectionElementMode", registers its destructor with atexit and adds it to the registry, then
// fills two handler records (value pairs taken from the enum info and the first enum's info)
// and registers both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/TypeConverter.h"
#include "game/UnkTU92.h"
#include "game/UnkTUInit.h"
#include "base/UnkEnumInfo.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::CStrId;

// The reflected int and unsigned types (base/reflection/ReflectedAttributes.h), seen through the
// placeholder.
template <const base::reflection::CType* (*Getter)()>
static inline UnkEnumInfo* TypeOf() {
    return reinterpret_cast<UnkEnumInfo*>(const_cast<base::reflection::CType*>(Getter()));
}

extern u8 g_unk_7101d67d28[];
extern base::reflection::TypeConverter g_unk_7101d67d30;
extern base::reflection::TypeConverter g_unk_7101d67d50;

void fn_71000ef058();
void fn_71000ef384(void* dst, const void* src) HIDDEN;
void fn_71000ef390(void* dst, const void* src) HIDDEN;
void fn_71000ef204(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);

void RegisterEDeserializeCollectionElementModeEnum() {
    {
        CStrId name("base::serialization::EDeserializeCollectionElementMode", true);
        fn_71000ef204(&base::reflection::TypeObject<base::serialization::EDeserializeCollectionElementMode, UnkEnumInfo>::object, &name, fn_71000ef058, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::serialization::EDeserializeCollectionElementMode, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d67d28, &base::reflection::TypeObject<base::serialization::EDeserializeCollectionElementMode, UnkEnumInfo>::object);
    u64 a = base::reflection::TypeObject<base::serialization::EDeserializeCollectionElementMode, UnkEnumInfo>::object.desc_0x8->field_0x30;
    u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    g_unk_7101d67d30.from = a;
    g_unk_7101d67d30.to = b;
    g_unk_7101d67d30.convert = fn_71000ef384;
    g_unk_7101d67d30.next = nullptr;
    fn_71000a16c4(&g_unk_7101d67d30);
    u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
    u64 d = base::reflection::TypeObject<base::serialization::EDeserializeCollectionElementMode, UnkEnumInfo>::object.desc_0x8->field_0x30;
    g_unk_7101d67d50.from = c;
    g_unk_7101d67d50.to = d;
    g_unk_7101d67d50.convert = fn_71000ef390;
    g_unk_7101d67d50.next = nullptr;
    fn_71000a16c4(&g_unk_7101d67d50);
}
