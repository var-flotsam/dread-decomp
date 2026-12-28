// Static initialiser of the unit of the base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>>::TKeyElementConstIterator::value_type, base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>> reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/UnkTUProperty.h"

using namespace unk_static_init;

struct UnkStatics_71005db590 {
    HeaderIds ids;
    u8 pad_0x18[0x18];
    u8 field_0x30[8];
    u8 pad_0x38[0x130];
    u8 field_0x168[8];
    u8 pad_0x170[0x130];
    u8 field_0x2a0[8];
};
extern UnkStatics_71005db590 g_unk_71726ee3c8 __attribute__((visibility("hidden")));
extern char g_unk_71726ed0d8[];
extern char g_unk_71726ed0d9[];
UnkEnumType* fn_71005d3ba0();
extern char g_unk_71726ed0da[];
UnkEnumType* fn_71005d3c7c();  // base::reflection::refl_GetType<std::unique_ptr<CAcidBlobsLaunchPattern>>
extern char g_unk_71726ed0db[];
UnkEnumType* fn_71005d3d58();
extern char g_unk_71726ed0dc[];
UnkEnumType* fn_71005d3e34();
void fn_71005d3f10();
extern UnkEnumType g_unk_71726ed0e0;
void fn_71005d4294(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ed218[];
extern char g_unk_71726ed219[];
UnkEnumType* fn_71005d4418();
void fn_71005d44f4();
extern UnkEnumType g_unk_71726ed220;
void fn_71005d4878(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ed358[];
extern char g_unk_71726ed359[];
UnkEnumType* fn_71005d49fc();
extern UnkEnumType g_type_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern;
void fn_71005d4ad8(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726ed4d0[];
extern char g_unk_71726ed4d1[];
UnkEnumType* fn_71005d4cb8();
extern char g_unk_71726ed4d2[];
UnkEnumType* fn_71005d4d94();
void fn_71005d4e70();
extern UnkEnumType g_unk_71726ed4d8;
void fn_71005d51f4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ed610[];
extern char g_unk_71726ed611[];
UnkEnumType* fn_71005d5378();
void fn_71005d5454();
extern UnkEnumType g_unk_71726ed618;
void fn_71005d57d8(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726ed750[];
extern char g_unk_71726ed751[];
UnkEnumType* fn_71005d595c();
extern UnkEnumType g_type_CRntVector_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern;
void fn_71005d5a38(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726ed8c8[];
extern TypeConverter g_unk_71726ed8d0;
void fn_71005d8fb4(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71726ed8f0[];
extern UnkTunable g_tunable_char_class_kraid_acid_blobs_attack;
extern void* g_unk_7101a534a0[];
extern char g_unk_71726ed921[];

void fn_71005db590() {
    InitHeaderIds(&g_unk_71726ee3c8.ids);
    fn_71005d3704();
    fn_710009ec00(g_unk_71726ed0d8, g_unk_71726ee3c8.field_0x30);
    fn_710009ec00(g_unk_71726ed0d9, fn_71005d3ba0());
    fn_710009ec00(g_unk_71726ed0da, fn_71005d3c7c());
    fn_710009ec00(g_unk_71726ed0db, fn_71005d3d58());
    fn_710009ec00(g_unk_71726ed0dc, fn_71005d3e34());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>::TKeyElementIterator::value_type", true);
        fn_71005d4294(&g_unk_71726ed0e0, n, &g_unk_7101d5e2e0, nullptr, fn_71005d3f10, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726ed0e0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed218, &g_unk_71726ed0e0);
    fn_710009ec00(g_unk_71726ed219, fn_71005d4418());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>::TKeyElementConstIterator::value_type", true);
        fn_71005d4878(&g_unk_71726ed220, n, &g_unk_7101d5e2e0, nullptr, fn_71005d44f4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726ed220, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed358, &g_unk_71726ed220);
    fn_710009ec00(g_unk_71726ed359, fn_71005d49fc());
    {
        CStrId n("base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>", true);
        fn_71005d4ad8(&g_type_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed4d0, &g_type_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern);
    fn_710009ec00(g_unk_71726ed4d1, fn_71005d4cb8());
    fn_710009ec00(g_unk_71726ed4d2, fn_71005d4d94());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>>::TKeyElementIterator::value_type", true);
        fn_71005d51f4(&g_unk_71726ed4d8, n, &g_unk_7101d5e2e0, nullptr, fn_71005d4e70, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726ed4d8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed610, &g_unk_71726ed4d8);
    fn_710009ec00(g_unk_71726ed611, fn_71005d5378());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>>::TKeyElementConstIterator::value_type", true);
        fn_71005d57d8(&g_unk_71726ed618, n, &g_unk_7101d5e2e0, nullptr, fn_71005d5454, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726ed618, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed750, &g_unk_71726ed618);
    fn_710009ec00(g_unk_71726ed751, fn_71005d595c());
    {
        CStrId n("base::global::CRntVector<base::global::CRntVector<std::unique_ptr<CAcidBlobsLaunchPattern>>>", true);
        fn_71005d5a38(&g_type_CRntVector_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726ed8c8, &g_type_CRntVector_CRntVector_std_unique_ptr_CAcidBlobsLaunchPattern);
    InitConversion(&g_unk_71726ed8d0, fn_71005d3c7c, fn_71005d3ba0, fn_71005d8fb4);
    fn_71005d5c20();
    fn_710009ec00(g_unk_71726ed8f0, g_unk_71726ee3c8.field_0x168);
    InitTunable(&g_tunable_char_class_kraid_acid_blobs_attack, fn_7100136ecc, g_unk_7101a534a0, fn_7100075104);
    fn_71005d6288();
    fn_710009ec00(g_unk_71726ed921, g_unk_71726ee3c8.field_0x2a0);
}
