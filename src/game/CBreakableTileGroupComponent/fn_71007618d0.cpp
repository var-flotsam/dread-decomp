// Static initialiser of the unit of the CBreakableTileGroupComponent::STileInfo, CBreakableTileGroupComponent::SMinimapTileState, base::reflection::CollectionTypeMapper<base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>>::TKeyElementConstIterator::value_type, base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>, base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TMinimapTileStates>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TMinimapTileStates>::TKeyElementConstIterator::value_type, CBreakableTileGroupComponent::TMinimapTileStates, base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TActorTileStatesMap>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TActorTileStatesMap>::TKeyElementConstIterator::value_type, CBreakableTileGroupComponent::TActorTileStatesMap reflected types.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../../game_5821e4/UnkStaticInit.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/CEmmyProtoAIComponent.h"

using namespace unk_static_init;

struct UnkStatics_71007618d0 {
    HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
extern UnkStatics_71007618d0 g_unk_7172713268 __attribute__((visibility("hidden")));
extern StrIdBase g_unk_7172711530;
extern void* g_unk_7101a6e558[];
void fn_710075d124(UnkProperty* p);
void fn_71007534a8(void* p);
extern UnkPropertyEx<> g_unk_7172711588;
extern UnkEnumType g_unk_71727122c0;
extern char g_unk_71727115c8[];
void fn_7100754738();
extern UnkEnumType g_type_CBreakableTileGroupComponent_STileInfo;
void fn_7100754c44(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
extern char g_unk_7172711708[];
void fn_7100754f34();
extern UnkEnumType g_type_CBreakableTileGroupComponent_SMinimapTileState;
void fn_71007551f4(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
extern char g_unk_7172711848[];
extern char g_unk_7172711849[];
UnkEnumType* fn_7100755378();
extern char g_unk_717271184a[];
UnkEnumType* fn_7100755454();
void fn_7100755530();
extern UnkEnumType g_unk_7172711850;
void fn_71007558b4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_7172711988[];
extern char g_unk_7172711989[];
UnkEnumType* fn_7100755a38();
void fn_7100755b14();
extern UnkEnumType g_unk_7172711990;
void fn_7100755e98(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_7172711ac8[];
extern char g_unk_7172711ac9[];
UnkEnumType* fn_710075601c();
extern UnkEnumType g_type_CRntVector_CBreakableTileGroupComponent_STileInfo;
void fn_71007560f8(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172711c40[];
extern char g_unk_7172711c41[];
UnkEnumType* fn_71007562dc();
extern char g_unk_7172711c42[];
UnkEnumType* fn_71007563b8();
extern char g_unk_7172711c43[];
UnkEnumType* fn_7100756494();
void fn_7100756570();
extern UnkEnumType g_unk_7172711c48;
void fn_71007568f4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_7172711d80[];
extern char g_unk_7172711d81[];
UnkEnumType* fn_7100756a78();
void fn_7100756b54();
extern UnkEnumType g_unk_7172711d88;
void fn_7100756ed8(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_7172711ec0[];
extern char g_unk_7172711ec1[];
UnkEnumType* fn_710075705c();
extern UnkEnumType g_type_CBreakableTileGroupComponent_TMinimapTileStates;
void fn_7100757138(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172712038[];
extern char g_unk_7172712039[];
UnkEnumType* fn_710075732c();
extern char g_unk_717271203a[];
UnkEnumType* fn_7100757408();
void fn_71007574e4();
extern UnkEnumType g_unk_7172712040;
void fn_7100757868(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_7172712178[];
extern char g_unk_7172712179[];
UnkEnumType* fn_71007579ec();
void fn_7100757ac8();
extern UnkEnumType g_unk_7172712180;
void fn_7100757e4c(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71727122b8[];
extern char g_unk_71727122b9[];
UnkEnumType* fn_7100757fd0();
void fn_71007580ac(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172712430[];

void CBreakableTileGroupComponent_InitStatics() {
    InitHeaderIds(&g_unk_7172713268.ids);
    InitId(&g_unk_7172711530, "TILEGROUP");
    InitProperty(&g_unk_7172711538, g_unk_7101a6e558, g_unk_71726db788, "TileStates", TypeOf<base::reflection::ValueType<base::global::CRntString>>(),
                 fn_710075d124, fn_71007534a8);
    InitProperty(&g_unk_7172711560, g_unk_7101a6e558, g_unk_71726db788, "FakeHusks", TypeOf<base::reflection::ValueType<bool>>(),
                 fn_710075d124, fn_71007534a8);
    InitPropertyEx(&g_unk_7172711588, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc, "MINIMAP_TILES", &g_unk_71727122c0,
                  fn_71004fd2cc, fn_71004fa3b8);
    fn_7100753524();
    fn_710009ec00(g_unk_71727115c8, g_unk_7172713268.field_0x20);
    {
        CStrId n("CBreakableTileGroupComponent::STileInfo", true);
        fn_7100754c44(&g_type_CBreakableTileGroupComponent_STileInfo, n, nullptr, nullptr, fn_7100754738, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_CBreakableTileGroupComponent_STileInfo, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711708, &g_type_CBreakableTileGroupComponent_STileInfo);
    {
        CStrId n("CBreakableTileGroupComponent::SMinimapTileState", true);
        fn_71007551f4(&g_type_CBreakableTileGroupComponent_SMinimapTileState, n, nullptr, nullptr, fn_7100754f34, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_CBreakableTileGroupComponent_SMinimapTileState, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711848, &g_type_CBreakableTileGroupComponent_SMinimapTileState);
    fn_710009ec00(g_unk_7172711849, fn_7100755378());
    fn_710009ec00(g_unk_717271184a, fn_7100755454());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>>::TKeyElementIterator::value_type", true);
        fn_71007558b4(&g_unk_7172711850, n, &g_unk_7101d5e2e0, nullptr, fn_7100755530, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172711850, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711988, &g_unk_7172711850);
    fn_710009ec00(g_unk_7172711989, fn_7100755a38());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>>::TKeyElementConstIterator::value_type", true);
        fn_7100755e98(&g_unk_7172711990, n, &g_unk_7101d5e2e0, nullptr, fn_7100755b14, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172711990, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711ac8, &g_unk_7172711990);
    fn_710009ec00(g_unk_7172711ac9, fn_710075601c());
    {
        CStrId n("base::global::CRntVector<CBreakableTileGroupComponent::STileInfo>", true);
        fn_71007560f8(&g_type_CRntVector_CBreakableTileGroupComponent_STileInfo, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_CBreakableTileGroupComponent_STileInfo, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711c40, &g_type_CRntVector_CBreakableTileGroupComponent_STileInfo);
    fn_710009ec00(g_unk_7172711c41, fn_71007562dc());
    fn_710009ec00(g_unk_7172711c42, fn_71007563b8());
    fn_710009ec00(g_unk_7172711c43, fn_7100756494());
    {
        CStrId n("base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TMinimapTileStates>::TKeyElementIterator::value_type", true);
        fn_71007568f4(&g_unk_7172711c48, n, &g_unk_7101d5e2e0, nullptr, fn_7100756570, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172711c48, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711d80, &g_unk_7172711c48);
    fn_710009ec00(g_unk_7172711d81, fn_7100756a78());
    {
        CStrId n("base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TMinimapTileStates>::TKeyElementConstIterator::value_type", true);
        fn_7100756ed8(&g_unk_7172711d88, n, &g_unk_7101d5e2e0, nullptr, fn_7100756b54, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172711d88, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172711ec0, &g_unk_7172711d88);
    fn_710009ec00(g_unk_7172711ec1, fn_710075705c());
    {
        CStrId n("CBreakableTileGroupComponent::TMinimapTileStates", true);
        fn_7100757138(&g_type_CBreakableTileGroupComponent_TMinimapTileStates, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CBreakableTileGroupComponent_TMinimapTileStates, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172712038, &g_type_CBreakableTileGroupComponent_TMinimapTileStates);
    fn_710009ec00(g_unk_7172712039, fn_710075732c());
    fn_710009ec00(g_unk_717271203a, fn_7100757408());
    {
        CStrId n("base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TActorTileStatesMap>::TKeyElementIterator::value_type", true);
        fn_7100757868(&g_unk_7172712040, n, &g_unk_7101d5e2e0, nullptr, fn_71007574e4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172712040, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172712178, &g_unk_7172712040);
    fn_710009ec00(g_unk_7172712179, fn_71007579ec());
    {
        CStrId n("base::reflection::CollectionTypeMapper<CBreakableTileGroupComponent::TActorTileStatesMap>::TKeyElementConstIterator::value_type", true);
        fn_7100757e4c(&g_unk_7172712180, n, &g_unk_7101d5e2e0, nullptr, fn_7100757ac8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172712180, g_unk_7101a19000);
    fn_710009ec00(g_unk_71727122b8, &g_unk_7172712180);
    fn_710009ec00(g_unk_71727122b9, fn_7100757fd0());
    {
        CStrId n("CBreakableTileGroupComponent::TActorTileStatesMap", true);
        fn_71007580ac(&g_unk_71727122c0, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71727122c0, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172712430, &g_unk_71727122c0);
}
