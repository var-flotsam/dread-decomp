// Static initialiser registering 3 enum types: for each, builds the enum info object, registers
// its destructor with atexit, adds it to the registry, then fills two handler records and
// registers both. Enums: base::curves::EKeysType, base::curves::ETimeType, base::curves::EInterpMode.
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

namespace base::curves { enum class EKeysType : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object asm("g_unk_7101d4ef10");
namespace base::curves { enum class ETimeType : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object asm("g_unk_7101d4f070");
namespace base::curves { enum class EInterpMode : s32; }
template <> UnkEnumInfo base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object asm("g_unk_7101d4f1d0");
extern base::reflection::TypeConverter g_unk_7101d4f030;
extern base::reflection::TypeConverter g_unk_7101d4f050;
extern base::reflection::TypeConverter g_unk_7101d4f190;
extern base::reflection::TypeConverter g_unk_7101d4f1b0;
extern base::reflection::TypeConverter g_unk_7101d4f2f0;
extern base::reflection::TypeConverter g_unk_7101d4f310;
extern u8 g_unk_7101d4f028[];
extern u8 g_unk_7101d4f188[];
extern u8 g_unk_7101d4f2e8[];
void fn_7100028aec();
void fn_7100028d58(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);
void fn_7100028ed8();
void fn_7100029084(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);
void fn_7100029204();
void fn_71000293b0(UnkEnumInfo* obj, CStrId* name, void (*fn)(), void* a);
void fn_7100029530(void* dst, const void* src) HIDDEN;
void fn_710002953c(void* dst, const void* src) HIDDEN;
void fn_7100029548(void* dst, const void* src) HIDDEN;
void fn_7100029554(void* dst, const void* src) HIDDEN;
void fn_7100029560(void* dst, const void* src) HIDDEN;
void fn_710002956c(void* dst, const void* src) HIDDEN;
void RegisterBaseCurvesEnumTypes() {
    {
        CStrId name("base::curves::EKeysType", true);
        fn_7100028d58(&base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object, &name, fn_7100028aec, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d4f028, &base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        g_unk_7101d4f030.from = a;
        g_unk_7101d4f030.to = b;
        g_unk_7101d4f030.convert = fn_7100029530;
        g_unk_7101d4f030.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f030);
        u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<base::curves::EKeysType, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d4f050.from = c;
        g_unk_7101d4f050.to = d;
        g_unk_7101d4f050.convert = fn_710002953c;
        g_unk_7101d4f050.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f050);
    }
    {
        CStrId name("base::curves::ETimeType", true);
        fn_7100029084(&base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object, &name, fn_7100028ed8, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d4f188, &base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        g_unk_7101d4f190.from = a;
        g_unk_7101d4f190.to = b;
        g_unk_7101d4f190.convert = fn_7100029548;
        g_unk_7101d4f190.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f190);
        u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<base::curves::ETimeType, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d4f1b0.from = c;
        g_unk_7101d4f1b0.to = d;
        g_unk_7101d4f1b0.convert = fn_7100029554;
        g_unk_7101d4f1b0.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f1b0);
    }
    {
        CStrId name("base::curves::EInterpMode", true);
        fn_71000293b0(&base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object, &name, fn_7100029204, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d4f2e8, &base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object);
    {
        u64 a = base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object.desc_0x8->field_0x30;
        u64 b = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        g_unk_7101d4f2f0.from = a;
        g_unk_7101d4f2f0.to = b;
        g_unk_7101d4f2f0.convert = fn_7100029560;
        g_unk_7101d4f2f0.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f2f0);
        u64 c = TypeOf<base::reflection::ValueType<s32>>()->desc_0x8->field_0x30;
        u64 d = base::reflection::TypeObject<base::curves::EInterpMode, UnkEnumInfo>::object.desc_0x8->field_0x30;
        g_unk_7101d4f310.from = c;
        g_unk_7101d4f310.to = d;
        g_unk_7101d4f310.convert = fn_710002956c;
        g_unk_7101d4f310.next = nullptr;
        fn_71000a16c4(&g_unk_7101d4f310);
    }
}
