// Static initialiser of the unit of the base::reflection::CollectionTypeMapper<base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>>::TKeyElementIterator::value_type, base::reflection::CollectionTypeMapper<base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>>::TKeyElementConstIterator::value_type, base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStatics_71002db4a0.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "../../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;

extern UnkStatics_71002db4a0 g_unk_71726a9d20 __attribute__((visibility("hidden")));
extern char g_unk_71726a93d0[];
extern char g_unk_71726a93d1[];
UnkEnumType* fn_71002d6b20();
extern char g_unk_71726a93d2[];
UnkEnumType* fn_71002d6bfc();
extern UnkEnumType g_unk_71726a93d8;
void fn_71002d6cd8();
void fn_71002d7068(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a9510[];
extern char g_unk_71726a9511[];
UnkEnumType* fn_71002d71ec();
extern UnkEnumType g_unk_71726a9518;
void fn_71002d72c8();
void fn_71002d7658(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
extern char g_unk_71726a9650[];
extern char g_unk_71726a9651[];
UnkEnumType* fn_71002d77dc();
extern UnkEnumType g_type_CRntVector_animtree_CAnimTreeDef_TAnimTreeLinkDef;
void fn_71002d78b8(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71726a97c8[];
extern char g_unk_71726a97c9[];

void CAnimTreeDef_InitStatics() {
    InitHeaderIds(&g_unk_71726a9d20.ids);
    fn_71002d6464();
    fn_710009ec00(g_unk_71726a93d0, g_unk_71726a9d20.field_0x28);
    fn_710009ec00(g_unk_71726a93d1, fn_71002d6b20());
    fn_710009ec00(g_unk_71726a93d2, fn_71002d6bfc());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>>::TKeyElementIterator::value_type", true);
        fn_71002d7068(&g_unk_71726a93d8, n, &g_unk_7101d5e2e0, nullptr, fn_71002d6cd8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a93d8, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a9510, &g_unk_71726a93d8);
    fn_710009ec00(g_unk_71726a9511, fn_71002d71ec());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>>::TKeyElementConstIterator::value_type", true);
        fn_71002d7658(&g_unk_71726a9518, n, &g_unk_7101d5e2e0, nullptr, fn_71002d72c8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71726a9518, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a9650, &g_unk_71726a9518);
    fn_710009ec00(g_unk_71726a9651, fn_71002d77dc());
    {
        CStrId n("base::global::CRntVector<animtree::CAnimTreeDef::TAnimTreeLinkDef>", true);
        fn_71002d78b8(&g_type_CRntVector_animtree_CAnimTreeDef_TAnimTreeLinkDef, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_animtree_CAnimTreeDef_TAnimTreeLinkDef, g_unk_7101a19000);
    fn_710009ec00(g_unk_71726a97c8, &g_type_CRntVector_animtree_CAnimTreeDef_TAnimTreeLinkDef);
    fn_71002d7ab4();
    fn_710009ec00(g_unk_71726a97c9, g_unk_71726a9d20.field_0x160);
}
