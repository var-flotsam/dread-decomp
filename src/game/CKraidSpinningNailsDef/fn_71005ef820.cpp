// Static initialiser of the unit of the ESpinningNailsState, ESpinningNailsSpeed, base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>> reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/CKraidSpinningNailsDef.h"
#include "game/UnkTUProperty.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_71005ef820 {
    HeaderIds ids;
    u8 pad_0x18[0x18];
    u8 field_0x30[8];
    u8 pad_0x38[0x130];
    u8 field_0x168[8];
    u8 pad_0x170[0x130];
    u8 field_0x2a0[8];
};
extern UnkStatics_71005ef820 g_unk_71726f20c0 __attribute__((visibility("hidden")));
extern char g_unk_71726f0b08[];
extern void* g_unk_7101a53958[];
enum class ESpinningNailsState : s32;
template <> UnkEnumType base::reflection::TypeObject<ESpinningNailsState, UnkEnumType>::object asm("g_type_ESpinningNailsState");
void fn_71005e7e04(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005e7b38();
extern char g_unk_71726f0c58[];
extern TypeConverter g_unk_71726f0c60;
extern TypeConverter g_unk_71726f0c80;
void fn_71005eae18(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005eae24(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class ESpinningNailsSpeed : s32;
template <> UnkEnumType base::reflection::TypeObject<ESpinningNailsSpeed, UnkEnumType>::object asm("g_type_ESpinningNailsSpeed");
void fn_71005e8130(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_71005e7f84();
extern char g_unk_71726f0db8[];
extern TypeConverter g_unk_71726f0dc0;
extern TypeConverter g_unk_71726f0de0;
void fn_71005eae30(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_71005eae3c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726f0e00[];
extern char g_unk_71726f0e01[];
UnkEnumType* fn_71005e871c();
extern char g_unk_71726f0e02[];
UnkEnumType* fn_71005e87f8();  // base::reflection::refl_GetType<std::unique_ptr<CKraidSpinningNailsDef>>
extern char g_unk_71726f0e03[];
UnkEnumType* fn_71005e88d4();
extern char g_unk_71726f0e04[];
UnkEnumType* fn_71005e89b0();
void fn_71005e8a8c();
extern UnkEnumType g_unk_71726f0e08;
void fn_71005e8e10(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726f0f40[];
extern char g_unk_71726f0f41[];
UnkEnumType* fn_71005e8f94();
void fn_71005e9070();
extern UnkEnumType g_unk_71726f0f48;
void fn_71005e93f4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726f1080[];
extern char g_unk_71726f1081[];
UnkEnumType* fn_71005e9578();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CKraidSpinningNailsDef;
void fn_71005e9654(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726f11f8[];
extern char g_unk_71726f11f9[];
UnkEnumType* fn_71005e9834();
extern char g_unk_71726f11fa[];
UnkEnumType* fn_71005e9910();
void fn_71005e99ec();
extern UnkEnumType g_unk_71726f1200;
void fn_71005e9d70(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726f1338[];
extern char g_unk_71726f1339[];
UnkEnumType* fn_71005e9ef4();
void fn_71005e9fd0();
extern UnkEnumType g_unk_71726f1340;
void fn_71005ea354(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726f1478[];
extern char g_unk_71726f1479[];
UnkEnumType* fn_71005ea4d8();
extern UnkEnumType g_type_CRntVector_CRntVector_std_unique_ptr_CKraidSpinningNailsDef;
void fn_71005ea5b4(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726f15f0[];
extern TypeConverter g_unk_71726f15f8;
void fn_71005ecf00(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726f1618[];

void CKraidSpinningNailsDef_InitStatics() {
    InitHeaderIds(&g_unk_71726f20c0.ids);
    fn_71005e742c();
    fn_710009ec00(g_unk_71726f0b08, g_unk_71726f20c0.field_0x30);
    InitTunable(&g_tunable_char_class_kraid_spinning_nails_attack, fn_7100136ecc, g_unk_7101a53958, fn_7100075104);
    InitEnum(&base::reflection::TypeObject<ESpinningNailsState, UnkEnumType>::object, "ESpinningNailsState", fn_71005e7e04, fn_71005e7b38,
             g_unk_71726f0c58, &g_unk_71726f0c60, fn_71005eae18, &g_unk_71726f0c80, fn_71005eae24);
    InitEnum(&base::reflection::TypeObject<ESpinningNailsSpeed, UnkEnumType>::object, "ESpinningNailsSpeed", fn_71005e8130, fn_71005e7f84,
             g_unk_71726f0db8, &g_unk_71726f0dc0, fn_71005eae30, &g_unk_71726f0de0, fn_71005eae3c);
    fn_71005e82b4();
    fn_710009ec00(g_unk_71726f0e00, g_unk_71726f20c0.field_0x168);
    fn_710009ec00(g_unk_71726f0e01, fn_71005e871c());
    fn_710009ec00(g_unk_71726f0e02, fn_71005e87f8());
    fn_710009ec00(g_unk_71726f0e03, fn_71005e88d4());
    fn_710009ec00(g_unk_71726f0e04, fn_71005e89b0());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>::TKeyElementIterator::value_type", true);
        fn_71005e8e10(&g_unk_71726f0e08, n, &g_unk_7101d5e2e0, nullptr, fn_71005e8a8c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726f0e08, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f0f40, &g_unk_71726f0e08);
    fn_710009ec00(g_unk_71726f0f41, fn_71005e8f94());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>::TKeyElementConstIterator::value_type", true);
        fn_71005e93f4(&g_unk_71726f0f48, n, &g_unk_7101d5e2e0, nullptr, fn_71005e9070, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726f0f48, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f1080, &g_unk_71726f0f48);
    fn_710009ec00(g_unk_71726f1081, fn_71005e9578());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>", true);
        fn_71005e9654(&g_type_CRntVector_std_unique_ptr_CKraidSpinningNailsDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CKraidSpinningNailsDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f11f8, &g_type_CRntVector_std_unique_ptr_CKraidSpinningNailsDef);
    fn_710009ec00(g_unk_71726f11f9, fn_71005e9834());
    fn_710009ec00(g_unk_71726f11fa, fn_71005e9910());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>>::TKeyElementIterator::value_type", true);
        fn_71005e9d70(&g_unk_71726f1200, n, &g_unk_7101d5e2e0, nullptr, fn_71005e99ec, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726f1200, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f1338, &g_unk_71726f1200);
    fn_710009ec00(g_unk_71726f1339, fn_71005e9ef4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>>::TKeyElementConstIterator::value_type", true);
        fn_71005ea354(&g_unk_71726f1340, n, &g_unk_7101d5e2e0, nullptr, fn_71005e9fd0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726f1340, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f1478, &g_unk_71726f1340);
    fn_710009ec00(g_unk_71726f1479, fn_71005ea4d8());
    {
        CStrId n("base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CKraidSpinningNailsDef>>>", true);
        fn_71005ea5b4(&g_type_CRntVector_CRntVector_std_unique_ptr_CKraidSpinningNailsDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_CRntVector_std_unique_ptr_CKraidSpinningNailsDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726f15f0, &g_type_CRntVector_CRntVector_std_unique_ptr_CKraidSpinningNailsDef);
    InitConversion(&g_unk_71726f15f8, fn_71005e87f8, fn_71005e871c, fn_71005ecf00);
    fn_71005ea79c();
    fn_710009ec00(g_unk_71726f1618, g_unk_71726f20c0.field_0x2a0);
}
