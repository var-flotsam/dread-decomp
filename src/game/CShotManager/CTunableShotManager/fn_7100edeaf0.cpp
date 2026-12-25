// Static initialiser of the unit of EWeaponType, EWeaponState,
// base::global::CArray<base::global::CFilePathStrId, EnumClass<EWeaponState>::Count, EWeaponState>
// and others: the header ids, then the unit's own statics and registrations (helpers in
// UnkStaticInitS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTUInit.h"
#include "base/reflection/TypeObject.h"

using namespace unk_static_init;

struct UnkStatics_7100edeaf0 {
    HeaderIds ids;
    u8 pad_0x18[0x10];
    f32 field_0x28;
    f32 field_0x2c;
    bool field_0x30;
    u8 pad_0x31[0xf];
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    u64 field_0x50;
    u64 field_0x58;
    f32 field_0x60;
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    u64 field_0x70;
    u64 field_0x78;
    f32 field_0x80;
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;
    u64 field_0x90;
    u64 field_0x98;
    f32 field_0xa0;
    f32 field_0xa4;
    f32 field_0xa8;
    f32 field_0xac;
    u64 field_0xb0;
    u64 field_0xb8;
    f32 field_0xc0;
    f32 field_0xc4;
    f32 field_0xc8;
    f32 field_0xcc;
    u64 field_0xd0;
    u64 field_0xd8;
    f32 field_0xe0;
    f32 field_0xe4;
    f32 field_0xe8;
    f32 field_0xec;
    u64 field_0xf0;
    u64 field_0xf8;
    u64 field_0x100;
    u64 field_0x108;
    u64 field_0x110;
    void (*field_0x118)();
    u64 field_0x120;
    u64 field_0x128;
    u64 field_0x130;
    u64 field_0x138;
    u64 field_0x140;
    void (*field_0x148)();
    u64 field_0x150;
    u64 field_0x158;
    u64 field_0x160;
    u64 field_0x168;
    u64 field_0x170;
    void (*field_0x178)();
    u64 field_0x180;
    u64 field_0x188;
    u8 field_0x190[8];
};
extern UnkStatics_7100edeaf0 g_unk_71729da448 __attribute__((visibility("hidden")));
struct UnkStruct_71729cf280;
extern TypeConverter g_unk_71729ce4a8;
extern TypeConverter g_unk_71729ce4c8;
void fn_7100ed7904(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100ed7910(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EWeaponType : u32;
template <> UnkEnumType base::reflection::TypeObject<EWeaponType, UnkEnumType>::object asm("g_unk_71729ce388");
extern char g_unk_71729ce4a0[];
void fn_7100ed0188(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100ecfb5c();
extern TypeConverter g_unk_71729ce4e8;
void fn_7100ed791c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern TypeConverter g_unk_71729ce508;
void fn_7100ed7928(void* dst, const void* src) __attribute__((visibility("hidden")));
extern TypeConverter g_unk_71729ce648;
extern TypeConverter g_unk_71729ce668;
void fn_7100ed7934(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100ed7940(void* dst, const void* src) __attribute__((visibility("hidden")));
enum class EWeaponState : u32;
template <> UnkEnumType base::reflection::TypeObject<EWeaponState, UnkEnumType>::object asm("g_unk_71729ce528");
extern char g_unk_71729ce640[];
void fn_7100ed0694(UnkEnumType* type, const CStrId& name, void (*factory)(), void* arg);
void fn_7100ed0308();
extern TypeConverter g_unk_71729ce688;
void fn_7100ed794c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern TypeConverter g_unk_71729ce6a8;
void fn_7100ed7958(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71729ce6c8[];
UnkEnumType* fn_7100ed0814();
extern char g_unk_71729ce6c9[];
UnkEnumType* fn_7100ed08f0();
extern UnkEnumType g_unk_71729ce6d0;
void fn_7100ed0d50(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100ed09cc();
extern char g_unk_71729ce808[];
extern char g_unk_71729ce809[];
UnkEnumType* fn_7100ed0ed4();
extern UnkEnumType g_unk_71729ce810;
void fn_7100ed1334(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100ed0fb0();
extern char g_unk_71729ce948[];
extern char g_unk_71729ce949[];
UnkEnumType* fn_7100ed14b8();
extern UnkEnumType g_unk_71729ce950;
void fn_7100ed1594(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729ceac0[];
extern char g_unk_71729ceac1[];
UnkEnumType* fn_7100ed1788();
extern char g_unk_71729ceac2[];
UnkEnumType* fn_7100ed1864();
extern UnkEnumType g_type_CShotAudioWeaponStates;
void fn_7100ed1a48(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100ed1940();
extern char g_unk_71729cec00[];
extern char g_unk_71729cec01[];
UnkEnumType* fn_7100ed1bcc();
extern char g_unk_71729cec02[];
UnkEnumType* fn_7100ed1ca8();
extern char g_unk_71729cec03[];
UnkEnumType* fn_7100ed1d84();
extern UnkEnumType g_unk_71729cec08;
void fn_7100ed21e4(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100ed1e60();
extern char g_unk_71729ced40[];
extern char g_unk_71729ced41[];
UnkEnumType* fn_7100ed2368();
extern UnkEnumType g_unk_71729ced48;
void fn_7100ed27c8(UnkEnumType* type, const CStrId& name, const base::reflection::CType*, void*, void (*)(), void*);
void fn_7100ed2444();
extern char g_unk_71729cee80[];
extern char g_unk_71729cee81[];
UnkEnumType* fn_7100ed294c();
extern UnkEnumType g_unk_71729cee88;
void fn_7100ed2a28(UnkEnumType* type, const CStrId& name, void*, void*);
extern char g_unk_71729ceff8[];
extern char g_unk_71729ceff9[];
UnkEnumType* fn_7100ed2c20();
extern char g_unk_71729ceffa[];
UnkEnumType* fn_7100ed2cfc();
extern UnkEnumType g_type_CShotAudioWeaponPresets;
void fn_7100ed2ee4(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100ed2dd8();
extern char g_unk_71729cf138[];
extern char g_unk_71729cf139[];
UnkEnumType* fn_7100ed3068();
extern UnkEnumType g_unk_71729cf140;
void fn_7100ed3388(UnkEnumType* type, const CStrId& name, void*, void*, void (*)(), void*);
void fn_7100ed3144();
extern char g_unk_71729cf278[];
extern char g_unk_71729cf279[];
UnkEnumType* fn_7100ad648c();
extern char g_unk_71729cf27a[];
extern UnkStruct_71729cf280 g_tunable_shot_manager;
void fn_7100ed4024(UnkStruct_71729cf280* self);  // its constructor
void fn_7100ed40dc(void* self);  // its destructor, as registered

void CShotManager_InitStatics() {
    InitHeaderIds(&g_unk_71729da448.ids);
    g_unk_71729da448.field_0x100 = 0;
    g_unk_71729da448.field_0x108 = 0;
    g_unk_71729da448.field_0x110 = 0;
    g_unk_71729da448.field_0x118 = fn_710000cf00;
    g_unk_71729da448.field_0x120 = 0;
    g_unk_71729da448.field_0x128 = 0;
    g_unk_71729da448.field_0x130 = 0;
    g_unk_71729da448.field_0x138 = 0;
    g_unk_71729da448.field_0x140 = 0;
    g_unk_71729da448.field_0x148 = fn_710000d470;
    g_unk_71729da448.field_0x150 = 0;
    g_unk_71729da448.field_0x158 = 0;
    g_unk_71729da448.field_0x160 = 0;
    g_unk_71729da448.field_0x168 = 0;
    g_unk_71729da448.field_0x170 = 0;
    g_unk_71729da448.field_0x178 = fn_710000d4f4;
    g_unk_71729da448.field_0x180 = 0;
    g_unk_71729da448.field_0x188 = 0;
    g_unk_71729da448.field_0x28 = -1.0f;
    g_unk_71729da448.field_0x2c = -1.0f;
    g_unk_71729da448.field_0x30 = true;
    InitEnum(&base::reflection::TypeObject<EWeaponType, UnkEnumType>::object, "EWeaponType", fn_7100ed0188, fn_7100ecfb5c, g_unk_71729ce4a0, &g_unk_71729ce4a8, fn_7100ed7904, &g_unk_71729ce4c8, fn_7100ed7910);
    InitConversion(&g_unk_71729ce4e8, &base::reflection::TypeObject<EWeaponType, UnkEnumType>::object, TypeOf<base::reflection::ValueType<u32>>, fn_7100ed791c);
    InitConversion(&g_unk_71729ce508, TypeOf<base::reflection::ValueType<u32>>, &base::reflection::TypeObject<EWeaponType, UnkEnumType>::object, fn_7100ed7928);
    InitEnum(&base::reflection::TypeObject<EWeaponState, UnkEnumType>::object, "EWeaponState", fn_7100ed0694, fn_7100ed0308, g_unk_71729ce640, &g_unk_71729ce648, fn_7100ed7934, &g_unk_71729ce668, fn_7100ed7940);
    InitConversion(&g_unk_71729ce688, &base::reflection::TypeObject<EWeaponState, UnkEnumType>::object, TypeOf<base::reflection::ValueType<u32>>, fn_7100ed794c);
    InitConversion(&g_unk_71729ce6a8, TypeOf<base::reflection::ValueType<u32>>, &base::reflection::TypeObject<EWeaponState, UnkEnumType>::object, fn_7100ed7958);
    fn_710009ec00(g_unk_71729ce6c8, fn_7100ed0814());
    fn_710009ec00(g_unk_71729ce6c9, fn_7100ed08f0());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CArray<base::global::CFilePathStrId, EnumClass<EWeaponState>::Count, EWeaponState>>::TKeyElementIterator::value_type", true);
        fn_7100ed0d50(&g_unk_71729ce6d0, n, &g_unk_7101d5e2e0, nullptr, fn_7100ed09cc, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729ce6d0, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ce808, &g_unk_71729ce6d0);
    fn_710009ec00(g_unk_71729ce809, fn_7100ed0ed4());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CArray<base::global::CFilePathStrId, EnumClass<EWeaponState>::Count, EWeaponState>>::TKeyElementConstIterator::value_type", true);
        fn_7100ed1334(&g_unk_71729ce810, n, &g_unk_7101d5e2e0, nullptr, fn_7100ed0fb0, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729ce810, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ce948, &g_unk_71729ce810);
    fn_710009ec00(g_unk_71729ce949, fn_7100ed14b8());
    {
        CStrId n("base::global::CArray<base::global::CFilePathStrId, EnumClass<EWeaponState>::Count, EWeaponState>", true);
        fn_7100ed1594(&g_unk_71729ce950, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729ce950, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ceac0, &g_unk_71729ce950);
    fn_710009ec00(g_unk_71729ceac1, fn_7100ed1788());
    fn_710009ec00(g_unk_71729ceac2, fn_7100ed1864());
    {
        CStrId n("CShotAudioWeaponStates", true);
        fn_7100ed1a48(&g_type_CShotAudioWeaponStates, n, nullptr, nullptr, fn_7100ed1940, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_CShotAudioWeaponStates, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729cec00, &g_type_CShotAudioWeaponStates);
    fn_710009ec00(g_unk_71729cec01, fn_7100ed1bcc());
    fn_710009ec00(g_unk_71729cec02, fn_7100ed1ca8());
    fn_710009ec00(g_unk_71729cec03, fn_7100ed1d84());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CArray<CShotAudioWeaponStates, EnumClass<EWeaponType>::Count, EWeaponType>>::TKeyElementIterator::value_type", true);
        fn_7100ed21e4(&g_unk_71729cec08, n, &g_unk_7101d5e2e0, nullptr, fn_7100ed1e60, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729cec08, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ced40, &g_unk_71729cec08);
    fn_710009ec00(g_unk_71729ced41, fn_7100ed2368());
    {
        CStrId n("base::reflection::CollectionTypeMapper<base::global::CArray<CShotAudioWeaponStates, EnumClass<EWeaponType>::Count, EWeaponType>>::TKeyElementConstIterator::value_type", true);
        fn_7100ed27c8(&g_unk_71729ced48, n, &g_unk_7101d5e2e0, nullptr, fn_7100ed2444, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729ced48, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729cee80, &g_unk_71729ced48);
    fn_710009ec00(g_unk_71729cee81, fn_7100ed294c());
    {
        CStrId n("base::global::CArray<CShotAudioWeaponStates, EnumClass<EWeaponType>::Count, EWeaponType>", true);
        fn_7100ed2a28(&g_unk_71729cee88, n, nullptr, nullptr);
    }
    __cxa_atexit(fn_710009891c, &g_unk_71729cee88, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729ceff8, &g_unk_71729cee88);
    fn_710009ec00(g_unk_71729ceff9, fn_7100ed2c20());
    fn_710009ec00(g_unk_71729ceffa, fn_7100ed2cfc());
    {
        CStrId n("CShotAudioWeaponPresets", true);
        fn_7100ed2ee4(&g_type_CShotAudioWeaponPresets, n, nullptr, nullptr, fn_7100ed2dd8, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_type_CShotAudioWeaponPresets, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729cf138, &g_type_CShotAudioWeaponPresets);
    fn_710009ec00(g_unk_71729cf139, fn_7100ed3068());
    {
        CStrId n("CShotManager", true);
        fn_7100ed3388(&g_unk_71729cf140, n, nullptr, nullptr, fn_7100ed3144, nullptr);
    }
    __cxa_atexit(fn_7100096604, &g_unk_71729cf140, g_unk_7101a19000);
    fn_710009ec00(g_unk_71729cf278, &g_unk_71729cf140);
    fn_710009ec00(g_unk_71729cf279, fn_7100ad648c());
    fn_7100ed365c();
    fn_710009ec00(g_unk_71729cf27a, g_unk_71729da448.field_0x190);
    fn_7100ed4024(&g_tunable_shot_manager);
    __cxa_atexit(fn_7100ed40dc, &g_tunable_shot_manager, g_unk_7101a19000);
    g_unk_71729da448.field_0x40 = 1.0f;
    g_unk_71729da448.field_0x44 = 0.5f;
    g_unk_71729da448.field_0x48 = 0.0f;
    g_unk_71729da448.field_0x4c = 1.0f;
    g_unk_71729da448.field_0x50 = 4848124999984742400;
    g_unk_71729da448.field_0x58 = 4611686019533635584;
    g_unk_71729da448.field_0x60 = 0.2f;
    g_unk_71729da448.field_0x64 = 1.0f;
    g_unk_71729da448.field_0x68 = 0.2f;
    g_unk_71729da448.field_0x6c = 1.0f;
    g_unk_71729da448.field_0x70 = 4848124999984742400;
    g_unk_71729da448.field_0x78 = 4611686019533635584;
    g_unk_71729da448.field_0x80 = 1.0f;
    g_unk_71729da448.field_0x84 = 0.0f;
    g_unk_71729da448.field_0x88 = 0.5f;
    g_unk_71729da448.field_0x8c = 1.0f;
    g_unk_71729da448.field_0x90 = 4848124999984742400;
    g_unk_71729da448.field_0x98 = 4611686019533635584;
    g_unk_71729da448.field_0xa0 = 1.0f;
    g_unk_71729da448.field_0xa4 = 0.0f;
    g_unk_71729da448.field_0xa8 = 0.0f;
    g_unk_71729da448.field_0xac = 1.0f;
    g_unk_71729da448.field_0xb0 = 4848124999984742400;
    g_unk_71729da448.field_0xb8 = 4611686019533635584;
    g_unk_71729da448.field_0xc0 = 0.2f;
    g_unk_71729da448.field_0xc4 = 0.2f;
    g_unk_71729da448.field_0xc8 = 1.0f;
    g_unk_71729da448.field_0xcc = 1.0f;
    g_unk_71729da448.field_0xd0 = 4848124999984742400;
    g_unk_71729da448.field_0xd8 = 4611686019533635584;
    g_unk_71729da448.field_0xe0 = 1.0f;
    g_unk_71729da448.field_0xe4 = 1.0f;
    g_unk_71729da448.field_0xe8 = 1.0f;
    g_unk_71729da448.field_0xec = 1.0f;
    g_unk_71729da448.field_0xf0 = 4870080048173285376;
    g_unk_71729da448.field_0xf8 = 4647714816575143936;
}
