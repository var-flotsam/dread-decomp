// Static initialiser of the unit of base::global::CRntVector<GUI::IDisplayObjectTrack*>,
// GUI::CDisplayObjectTrackFloat::SKey,
// base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey> and others: the header ids, then
// the unit's own statics and registrations (helpers in UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;

struct UnkStatics_7100b1b990 {
    HeaderIds ids;
    u8 pad_0x18[0x20];
    u8 field_0x38[8];
    u8 pad_0x40[0x130];
    u8 field_0x170[8];
    u8 pad_0x178[0x130];
    u8 field_0x2a8[8];
    u8 pad_0x2b0[0x130];
    u8 field_0x3e0[8];
};
extern UnkStatics_7100b1b990 g_unk_7172761e98 __attribute__((visibility("hidden")));
extern char g_unk_717275f8e0[];
extern char g_unk_717275f8e1[];
UnkEnumType* fn_7100b0dcb4();
extern char g_unk_717275f8e2[];
UnkEnumType* fn_7100b0dd90();
extern char g_unk_717275f8e3[];
UnkEnumType* fn_7100b0de6c();
extern UnkEnumType g_unk_717275f8e8;
void fn_7100b0e2cc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b0df48();
extern char g_unk_717275fa20[];
extern char g_unk_717275fa21[];
UnkEnumType* fn_7100b0e450();
extern UnkEnumType g_unk_717275fa28;
void fn_7100b0e8b0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b0e52c();
extern char g_unk_717275fb60[];
extern char g_unk_717275fb61[];
UnkEnumType* fn_7100b0ea34();
extern UnkEnumType g_type_CRntVector_GUI_IDisplayObjectTrack_ptr;
void fn_7100b0eb10(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_717275fcd8[];
extern char g_unk_717275fcd9[];
extern UnkEnumType g_type_GUI_CDisplayObjectTrackFloat_SKey;
void fn_7100b0f204(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100b0f0f8();
extern char g_unk_717275fe18[];
extern char g_unk_717275fe19[];
UnkEnumType* fn_7100b0f388();
extern char g_unk_717275fe1a[];
UnkEnumType* fn_7100b0f464();
extern UnkEnumType g_unk_717275fe20;
void fn_7100b0f8c4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b0f540();
extern char g_unk_717275ff58[];
extern char g_unk_717275ff59[];
UnkEnumType* fn_7100b0fa48();
extern UnkEnumType g_unk_717275ff60;
void fn_7100b0fea8(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b0fb24();
extern char g_unk_7172760098[];
extern char g_unk_7172760099[];
UnkEnumType* fn_7100b1002c();
extern UnkEnumType g_type_CRntVector_GUI_CDisplayObjectTrack_float_SKey;
void fn_7100b10108(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172760210[];
extern char g_unk_7172760211[];
extern UnkEnumType g_type_GUI_CDisplayObjectTrackBool_SKey;
void fn_7100b10800(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100b106f4();
extern char g_unk_7172760350[];
extern char g_unk_7172760351[];
UnkEnumType* fn_7100b10984();
extern char g_unk_7172760352[];
UnkEnumType* fn_7100b10a60();
extern UnkEnumType g_unk_7172760358;
void fn_7100b10ec0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b10b3c();
extern char g_unk_7172760490[];
extern char g_unk_7172760491[];
UnkEnumType* fn_7100b11044();
extern UnkEnumType g_unk_7172760498;
void fn_7100b114a4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b11120();
extern char g_unk_71727605d0[];
extern char g_unk_71727605d1[];
UnkEnumType* fn_7100b11628();
extern UnkEnumType g_type_CRntVector_GUI_CDisplayObjectTrack_bool_SKey;
void fn_7100b11704(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172760748[];
extern char g_unk_7172760749[];
extern UnkEnumType g_type_GUI_CDisplayObjectTrackString_SKey;
void fn_7100b11dfc(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100b11cf0();
extern char g_unk_7172760888[];
extern char g_unk_7172760889[];
UnkEnumType* fn_7100b11f80();
extern char g_unk_717276088a[];
UnkEnumType* fn_7100b1205c();
extern UnkEnumType g_unk_7172760890;
void fn_7100b124bc(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b12138();
extern char g_unk_71727609c8[];
extern char g_unk_71727609c9[];
UnkEnumType* fn_7100b12640();
extern UnkEnumType g_unk_71727609d0;
void fn_7100b12aa0(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100b1271c();
extern char g_unk_7172760b08[];
extern char g_unk_7172760b09[];
UnkEnumType* fn_7100b12c24();
extern UnkEnumType g_type_CRntVector_GUI_CDisplayObjectTrack_CRntString_SKey;
void fn_7100b12d00(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_7172760c80[];

void fn_7100b1b990() {
    InitHeaderIds(&g_unk_7172761e98.ids);
    fn_7100b0da54();
    fn_710009ec00(g_unk_717275f8e0, g_unk_7172761e98.field_0x38);
    fn_710009ec00(g_unk_717275f8e1, fn_7100b0dcb4());
    fn_710009ec00(g_unk_717275f8e2, fn_7100b0dd90());
    fn_710009ec00(g_unk_717275f8e3, fn_7100b0de6c());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::IDisplayObjectTrack*>>::TKeyElementIterator::value_type", true);
        fn_7100b0e2cc(&g_unk_717275f8e8, n, &g_unk_7101d5e2e0, nullptr, fn_7100b0df48, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_717275f8e8, g_unk_7101a19000);
    fn_710009ec00(g_unk_717275fa20, &g_unk_717275f8e8);
    fn_710009ec00(g_unk_717275fa21, fn_7100b0e450());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::IDisplayObjectTrack*>>::TKeyElementConstIterator::value_type", true);
        fn_7100b0e8b0(&g_unk_717275fa28, n, &g_unk_7101d5e2e0, nullptr, fn_7100b0e52c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_717275fa28, g_unk_7101a19000);
    fn_710009ec00(g_unk_717275fb60, &g_unk_717275fa28);
    fn_710009ec00(g_unk_717275fb61, fn_7100b0ea34());
    {
        CStrId n("base::global::CRntVector<GUI::IDisplayObjectTrack*>", true);
        fn_7100b0eb10(&g_type_CRntVector_GUI_IDisplayObjectTrack_ptr, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_GUI_IDisplayObjectTrack_ptr, g_unk_7101a19000);
    fn_710009ec00(g_unk_717275fcd8, &g_type_CRntVector_GUI_IDisplayObjectTrack_ptr);
    fn_7100b0ed04();
    fn_710009ec00(g_unk_717275fcd9, g_unk_7172761e98.field_0x170);
    {
        CStrId n("GUI::CDisplayObjectTrackFloat::SKey", true);
        fn_7100b0f204(&g_type_GUI_CDisplayObjectTrackFloat_SKey, n, nullptr, nullptr, fn_7100b0f0f8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_GUI_CDisplayObjectTrackFloat_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_717275fe18, &g_type_GUI_CDisplayObjectTrackFloat_SKey);
    fn_710009ec00(g_unk_717275fe19, fn_7100b0f388());
    fn_710009ec00(g_unk_717275fe1a, fn_7100b0f464());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey>>::TKeyElementIterator::value_type", true);
        fn_7100b0f8c4(&g_unk_717275fe20, n, &g_unk_7101d5e2e0, nullptr, fn_7100b0f540, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_717275fe20, g_unk_7101a19000);
    fn_710009ec00(g_unk_717275ff58, &g_unk_717275fe20);
    fn_710009ec00(g_unk_717275ff59, fn_7100b0fa48());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey>>::TKeyElementConstIterator::value_type", true);
        fn_7100b0fea8(&g_unk_717275ff60, n, &g_unk_7101d5e2e0, nullptr, fn_7100b0fb24, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_717275ff60, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760098, &g_unk_717275ff60);
    fn_710009ec00(g_unk_7172760099, fn_7100b1002c());
    {
        CStrId n("base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey>", true);
        fn_7100b10108(&g_type_CRntVector_GUI_CDisplayObjectTrack_float_SKey, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_GUI_CDisplayObjectTrack_float_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760210, &g_type_CRntVector_GUI_CDisplayObjectTrack_float_SKey);
    fn_7100b10300();
    fn_710009ec00(g_unk_7172760211, g_unk_7172761e98.field_0x2a8);
    {
        CStrId n("GUI::CDisplayObjectTrackBool::SKey", true);
        fn_7100b10800(&g_type_GUI_CDisplayObjectTrackBool_SKey, n, nullptr, nullptr, fn_7100b106f4, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_GUI_CDisplayObjectTrackBool_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760350, &g_type_GUI_CDisplayObjectTrackBool_SKey);
    fn_710009ec00(g_unk_7172760351, fn_7100b10984());
    fn_710009ec00(g_unk_7172760352, fn_7100b10a60());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<bool>::SKey>>::TKeyElementIterator::value_type", true);
        fn_7100b10ec0(&g_unk_7172760358, n, &g_unk_7101d5e2e0, nullptr, fn_7100b10b3c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172760358, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760490, &g_unk_7172760358);
    fn_710009ec00(g_unk_7172760491, fn_7100b11044());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<bool>::SKey>>::TKeyElementConstIterator::value_type", true);
        fn_7100b114a4(&g_unk_7172760498, n, &g_unk_7101d5e2e0, nullptr, fn_7100b11120, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172760498, g_unk_7101a19000);
    fn_710009ec00(g_unk_71727605d0, &g_unk_7172760498);
    fn_710009ec00(g_unk_71727605d1, fn_7100b11628());
    {
        CStrId n("base::global::CRntVector<GUI::CDisplayObjectTrack<bool>::SKey>", true);
        fn_7100b11704(&g_type_CRntVector_GUI_CDisplayObjectTrack_bool_SKey, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_GUI_CDisplayObjectTrack_bool_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760748, &g_type_CRntVector_GUI_CDisplayObjectTrack_bool_SKey);
    fn_7100b118fc();
    fn_710009ec00(g_unk_7172760749, g_unk_7172761e98.field_0x3e0);
    {
        CStrId n("GUI::CDisplayObjectTrackString::SKey", true);
        fn_7100b11dfc(&g_type_GUI_CDisplayObjectTrackString_SKey, n, nullptr, nullptr, fn_7100b11cf0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_GUI_CDisplayObjectTrackString_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760888, &g_type_GUI_CDisplayObjectTrackString_SKey);
    fn_710009ec00(g_unk_7172760889, fn_7100b11f80());
    fn_710009ec00(g_unk_717276088a, fn_7100b1205c());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<base::global::CRntString>::SKey>>::TKeyElementIterator::value_type", true);
        fn_7100b124bc(&g_unk_7172760890, n, &g_unk_7101d5e2e0, nullptr, fn_7100b12138, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_7172760890, g_unk_7101a19000);
    fn_710009ec00(g_unk_71727609c8, &g_unk_7172760890);
    fn_710009ec00(g_unk_71727609c9, fn_7100b12640());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<base::global::CRntString>::SKey>>::TKeyElementConstIterator::value_type", true);
        fn_7100b12aa0(&g_unk_71727609d0, n, &g_unk_7101d5e2e0, nullptr, fn_7100b1271c, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71727609d0, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760b08, &g_unk_71727609d0);
    fn_710009ec00(g_unk_7172760b09, fn_7100b12c24());
    {
        CStrId n("base::global::CRntVector<GUI::CDisplayObjectTrack<base::global::CRntString>::SKey>", true);
        fn_7100b12d00(&g_type_CRntVector_GUI_CDisplayObjectTrack_CRntString_SKey, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_type_CRntVector_GUI_CDisplayObjectTrack_CRntString_SKey, g_unk_7101a19000);
    fn_710009ec00(g_unk_7172760c80, &g_type_CRntVector_GUI_CDisplayObjectTrack_CRntString_SKey);
}
