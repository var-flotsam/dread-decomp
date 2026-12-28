// Static initialiser of the unit of the SLaunchPatternStep, base::reflection::CollectionTypeMapper<TLaunchPattern>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<TLaunchPattern>::TKeyElementConstIterator::value_type, TLaunchPattern, SLaunchConfig, base::reflection::CollectionTypeMapper<TLaunchConfigs>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<TLaunchConfigs>::TKeyElementConstIterator::value_type, TLaunchConfigs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;

struct UnkStatics_71002ce520 {
    HeaderIds ids;
};
extern UnkStatics_71002ce520 g_unk_71726a8900 __attribute__((visibility("hidden")));
extern UnkEnumType g_type_SLaunchPatternStep;
void fn_71002c717c();
void fn_71002c74e0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a7748[];
extern char g_unk_71726a7749[];
UnkEnumType* fn_71002c7664();
extern char g_unk_71726a774a[];
UnkEnumType* fn_71002c7740();
extern UnkEnumType g_unk_71726a7750;
void fn_71002c781c();
void fn_71002c7ba0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a7888[];
extern char g_unk_71726a7889[];
UnkEnumType* fn_71002c7d24();
extern UnkEnumType g_unk_71726a7890;
void fn_71002c7e00();
void fn_71002c8184(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a79c8[];
extern char g_unk_71726a79c9[];
UnkEnumType* fn_71002c8308();
extern UnkEnumType g_type_TLaunchPattern;
void fn_71002c83e4(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726a7b40[];
extern UnkEnumType g_type_SLaunchConfig;
void fn_71002c85d8();
void fn_71002c8b4c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a7c80[];
extern char g_unk_71726a7c81[];
UnkEnumType* fn_71002c8cd0();
extern char g_unk_71726a7c82[];
UnkEnumType* fn_71002c8dac();
extern UnkEnumType g_unk_71726a7c88;
void fn_71002c8e88();
void fn_71002c920c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a7dc0[];
extern char g_unk_71726a7dc1[];
UnkEnumType* fn_71002c9390();
extern UnkEnumType g_unk_71726a7dc8;
void fn_71002c946c();
void fn_71002c97f0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a7f00[];
extern char g_unk_71726a7f01[];
UnkEnumType* fn_71002c9974();
extern UnkEnumType g_type_TLaunchConfigs;
void fn_71002c9a50(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726a8078[];

void InitLaunchPatternAndConfigStatics() {
    InitHeaderIds(&g_unk_71726a8900.ids);
    {
        CStrId n("SLaunchPatternStep", true);
        fn_71002c74e0(&g_type_SLaunchPatternStep, n, nullptr, nullptr, fn_71002c717c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_SLaunchPatternStep, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7748, &g_type_SLaunchPatternStep);
    fn_710009ec00(g_unk_71726a7749, fn_71002c7664());
    fn_710009ec00(g_unk_71726a774a, fn_71002c7740());
    {
        CStrId n("base::reflection::CollectionTypeMapper<TLaunchPattern>::TKeyElementIterator::value_type", true);
        fn_71002c7ba0(&g_unk_71726a7750, n, &g_unk_7101d5e2e0, nullptr, fn_71002c781c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a7750, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7888, &g_unk_71726a7750);
    fn_710009ec00(g_unk_71726a7889, fn_71002c7d24());
    {
        CStrId n("base::reflection::CollectionTypeMapper<TLaunchPattern>::TKeyElementConstIterator::value_type", true);
        fn_71002c8184(&g_unk_71726a7890, n, &g_unk_7101d5e2e0, nullptr, fn_71002c7e00, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a7890, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a79c8, &g_unk_71726a7890);
    fn_710009ec00(g_unk_71726a79c9, fn_71002c8308());
    {
        CStrId n("TLaunchPattern", true);
        fn_71002c83e4(&g_type_TLaunchPattern, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_TLaunchPattern, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7b40, &g_type_TLaunchPattern);
    {
        CStrId n("SLaunchConfig", true);
        fn_71002c8b4c(&g_type_SLaunchConfig, n, nullptr, nullptr, fn_71002c85d8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_SLaunchConfig, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7c80, &g_type_SLaunchConfig);
    fn_710009ec00(g_unk_71726a7c81, fn_71002c8cd0());
    fn_710009ec00(g_unk_71726a7c82, fn_71002c8dac());
    {
        CStrId n("base::reflection::CollectionTypeMapper<TLaunchConfigs>::TKeyElementIterator::value_type", true);
        fn_71002c920c(&g_unk_71726a7c88, n, &g_unk_7101d5e2e0, nullptr, fn_71002c8e88, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a7c88, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7dc0, &g_unk_71726a7c88);
    fn_710009ec00(g_unk_71726a7dc1, fn_71002c9390());
    {
        CStrId n("base::reflection::CollectionTypeMapper<TLaunchConfigs>::TKeyElementConstIterator::value_type", true);
        fn_71002c97f0(&g_unk_71726a7dc8, n, &g_unk_7101d5e2e0, nullptr, fn_71002c946c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a7dc8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a7f00, &g_unk_71726a7dc8);
    fn_710009ec00(g_unk_71726a7f01, fn_71002c9974());
    {
        CStrId n("TLaunchConfigs", true);
        fn_71002c9a50(&g_type_TLaunchConfigs, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_TLaunchConfigs, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a8078, &g_type_TLaunchConfigs);
}
