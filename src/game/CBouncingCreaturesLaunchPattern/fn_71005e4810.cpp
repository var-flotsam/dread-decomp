// Static initialiser of the unit of the base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>> reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/CBouncingCreaturesLaunchPattern.h"
#include "game/UnkTUProperty.h"

using namespace unk_static_init;

struct UnkStatics_71005e4810 {
    HeaderIds ids;
    u8 pad_0x18[0x18];
    u8 field_0x30[8];
    u8 pad_0x38[0x130];
    u8 field_0x168[8];
    u8 pad_0x170[0x130];
    u8 field_0x2a0[8];
};
extern UnkStatics_71005e4810 g_unk_71726efec0 __attribute__((visibility("hidden")));
extern char g_unk_71726eebd0[];
extern char g_unk_71726eebd1[];
UnkEnumType* fn_71005dd104();
extern char g_unk_71726eebd2[];
UnkEnumType* fn_71005dd1e0();  // base::reflection::refl_GetType<std::unique_ptr<CBouncingCreaturesLaunchPattern>>
extern char g_unk_71726eebd3[];
UnkEnumType* fn_71005dd2bc();
extern char g_unk_71726eebd4[];
UnkEnumType* fn_71005dd398();
void fn_71005dd474();
extern UnkEnumType g_unk_71726eebd8;
void fn_71005dd7f8(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726eed10[];
extern char g_unk_71726eed11[];
UnkEnumType* fn_71005dd97c();
void fn_71005dda58();
extern UnkEnumType g_unk_71726eed18;
void fn_71005ddddc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726eee50[];
extern char g_unk_71726eee51[];
UnkEnumType* fn_71005ddf60();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern;
void fn_71005de03c(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726eefc8[];
extern char g_unk_71726eefc9[];
UnkEnumType* fn_71005de21c();
extern char g_unk_71726eefca[];
UnkEnumType* fn_71005de2f8();
void fn_71005de3d4();
extern UnkEnumType g_unk_71726eefd0;
void fn_71005de758(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ef108[];
extern char g_unk_71726ef109[];
UnkEnumType* fn_71005de8dc();
void fn_71005de9b8();
extern UnkEnumType g_unk_71726ef110;
void fn_71005ded3c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ef248[];
extern char g_unk_71726ef249[];
UnkEnumType* fn_71005deec0();
extern UnkEnumType g_type_CRntVector_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern;
void fn_71005def9c(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726ef3c0[];
extern TypeConverter g_unk_71726ef3c8;
void fn_71005e2034(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726ef3e8[];
extern void* g_unk_7101a53690[];
extern char g_unk_71726ef419[];

void CBouncingCreaturesLaunchPattern_InitStatics() {
    InitHeaderIds(&g_unk_71726efec0.ids);
    fn_71005dcbcc();
    fn_710009ec00(g_unk_71726eebd0, g_unk_71726efec0.field_0x30);
    fn_710009ec00(g_unk_71726eebd1, fn_71005dd104());
    fn_710009ec00(g_unk_71726eebd2, fn_71005dd1e0());
    fn_710009ec00(g_unk_71726eebd3, fn_71005dd2bc());
    fn_710009ec00(g_unk_71726eebd4, fn_71005dd398());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>::TKeyElementIterator::value_type", true);
        fn_71005dd7f8(&g_unk_71726eebd8, n, &g_unk_7101d5e2e0, nullptr, fn_71005dd474, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726eebd8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726eed10, &g_unk_71726eebd8);
    fn_710009ec00(g_unk_71726eed11, fn_71005dd97c());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>::TKeyElementConstIterator::value_type", true);
        fn_71005ddddc(&g_unk_71726eed18, n, &g_unk_7101d5e2e0, nullptr, fn_71005dda58, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726eed18, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726eee50, &g_unk_71726eed18);
    fn_710009ec00(g_unk_71726eee51, fn_71005ddf60());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>", true);
        fn_71005de03c(&g_type_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726eefc8, &g_type_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern);
    fn_710009ec00(g_unk_71726eefc9, fn_71005de21c());
    fn_710009ec00(g_unk_71726eefca, fn_71005de2f8());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>>::TKeyElementIterator::value_type", true);
        fn_71005de758(&g_unk_71726eefd0, n, &g_unk_7101d5e2e0, nullptr, fn_71005de3d4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726eefd0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ef108, &g_unk_71726eefd0);
    fn_710009ec00(g_unk_71726ef109, fn_71005de8dc());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>>::TKeyElementConstIterator::value_type", true);
        fn_71005ded3c(&g_unk_71726ef110, n, &g_unk_7101d5e2e0, nullptr, fn_71005de9b8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726ef110, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ef248, &g_unk_71726ef110);
    fn_710009ec00(g_unk_71726ef249, fn_71005deec0());
    {
        CStrId n("base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CBouncingCreaturesLaunchPattern>>>", true);
        fn_71005def9c(&g_type_CRntVector_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ef3c0, &g_type_CRntVector_CRntVector_std_unique_ptr_CBouncingCreaturesLaunchPattern);
    InitConversion(&g_unk_71726ef3c8, fn_71005dd1e0, fn_71005dd104, fn_71005e2034);
    fn_71005df184();
    fn_710009ec00(g_unk_71726ef3e8, g_unk_71726efec0.field_0x168);
    InitTunable(&g_tunable_char_class_kraid_bouncing_creatures_attack, fn_7100136ecc, g_unk_7101a53690, fn_7100075104);
    fn_71005df894();
    fn_710009ec00(g_unk_71726ef419, g_unk_71726efec0.field_0x2a0);
}
