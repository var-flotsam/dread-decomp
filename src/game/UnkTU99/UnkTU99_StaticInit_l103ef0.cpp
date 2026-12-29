// Unit 99 (tools/tu_map.py): the static initialiser of the sound system's unit: its path ids, the
// ESoundSystemImGuiTabs enum, the CSoundSystemATK class and tunable, the atkprj resource type, the
// engine heaps and the nn::atk objects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/UnkAtkHeap.h"
#include "base/UnkResType.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/TypeConverter.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/snd/UnkAtkStatics_7108b6abc8.h"
#include "game/UnkTU99.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;

// The unit's source and binary path ids.
struct UnkTU99Paths {
    CStrId sources;
    CStrId binaries;
};
extern UnkTU99Paths g_unk_7108b6ab68 __attribute__((visibility("hidden")));

// base::snd::ESoundSystemImGuiTabs.
extern base::reflection::CType g_unk_7101d682e0;
void fn_71000f5500(CType* self, const CStrId& name, void (*init)(void*), void* extra);  // refl_InitType
void fn_71000f53b4(void* e);
extern char g_unk_7101d683f8[];
extern base::reflection::TypeConverter g_unk_7101d68400;
extern base::reflection::TypeConverter g_unk_7101d68420;
void fn_7100103828(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100103834(void* dst, const void* src) __attribute__((visibility("hidden")));

// base::snd::CSoundSystemATK's class descriptor.
DREAD_REFL_TAG(71000f56d4);
extern template CClass::CClass(const CStrId&, const CClass*, base::reflection::ClassSetupFn,
                               base::reflection::ClassSetupFn, UnkRefl_fn_71000f56d4*);
extern char g_unk_7101d68440[];
void fn_71000f5680(CClass* cls);
extern char g_unk_7101d68578[];
extern char g_unk_7101d68579[];
extern char g_unk_7101a1bb20[];

// The unit's static data (the sound archive player's block and what follows it).
extern u8 g_unk_7108b69120[] __attribute__((visibility("hidden")));

// The engine heaps' allocator and its two heaps' vtables (the heap's own and its allocator base's).
extern void* g_unk_7101a1bc98[];
extern void* g_unk_7101a1bb50[];
char* fn_71000f639c(char* p0);

// The nn::atk objects' constructors and destructors.
struct UnkUnit2771Obj;
void fn_71012046c0(UnkUnit2771Obj* self);
void fn_7101204714(void* self);
void fn_7101207468(void* self);
void fn_71012074e8(void* self);
void fn_7101208cd4(void* self);
void fn_7101208d2c(void* self);
void fn_710120603c(void* self);
char* fn_71000f35d0(char* p0);
void fn_71000f3600();
void fn_71012345e8(void* self);
void fn_7101234690(void* self);
void fn_7101233f8c(void* self);
void fn_7101234040(void* self);
void fn_71012337c0(void* self);
void fn_7101233858(void* self);
void fn_7101205ec8(void* self);

static inline void InitAtkHeap(UnkAtkHeap* heap) {
    heap->field_0x0 = reinterpret_cast<u64>(g_unk_7101a1bc98 + 2);
    new (&heap->allocator) base::UnkSubAllocator();
    heap->field_0x0 = reinterpret_cast<u64>(g_unk_7101a1bb50 + 2);
    *reinterpret_cast<void***>(&heap->allocator) = g_unk_7101a1bb50 + 13;
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71000f639c), heap, &g_unk_7101a19000);
}

void fn_7100103ef0() {
    new (&g_unk_7108b6ab68.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7108b6ab68.sources, &g_unk_7101a19000);
    new (&g_unk_7108b6ab68.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7108b6ab68.binaries, &g_unk_7101a19000);

    {
        CStrId name("base::snd::ESoundSystemImGuiTabs", true);
        fn_71000f5500(&g_unk_7101d682e0, name, fn_71000f53b4, nullptr);
    }
    fn_7100000250(CEnumType_Destroy, &g_unk_7101d682e0, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d683f8, &g_unk_7101d682e0);
    InitEnumConverters(reinterpret_cast<UnkReflType*>(&g_unk_7101d682e0), g_unk_7101d68400, fn_7100103828,
                       g_unk_7101d68420, fn_7100103834);

    {
        CStrId name("base::snd::CSoundSystemATK", true);
        new (g_unk_7101d68440) CClass(name, nullptr, nullptr, &fn_71000f5680, static_cast<UnkRefl_fn_71000f56d4*>(nullptr));
    }
    fn_7100000250(fn_7100096604, g_unk_7101d68440, &g_unk_7101a19000);
    fn_710009ec00(g_unk_7101d68578, g_unk_7101d68440);
    fn_71000f583c();

    auto* data = reinterpret_cast<UnkAtkStatics_7108b6abc8*>(g_unk_7108b6abc8);
    auto* manager = reinterpret_cast<UnkArchiveManager_7108b6acd0*>(data->field_0x108.manager);
    fn_710009ec00(g_unk_7101d68579, manager->field_0x3c0);
    InitTunable(&g_tunable_sound_system_atk, fn_7100136ecc, reinterpret_cast<void**>(g_unk_7101a1bb20), fn_7100075104);

    {
        UnkResFormat format;
        const char* sources[] = {".fspj"};
        fn_7100004578(&format, "base::snd::CSoundSystemATK", ".bfsar", sources, 1);
        fn_7100004698(manager->field_0x60, "atkprj", &format, 1);
        fn_7100004a44(&format);
    }
    fn_7100000250(fn_7100004b94, manager->field_0x60, &g_unk_7101a19000);

    new (&g_unk_7108b69000) base::UnkSubAllocator();
    fn_7100000250(base::UnkSubAllocator::Destructor(), &g_unk_7108b69000, &g_unk_7101a19000);
    InitAtkHeap(&g_unk_7108b69038);
    InitAtkHeap(&g_unk_7108b690a8);

    __builtin_memset(manager->field_0x6dc, 0, 0x14);
    fn_71012046c0(reinterpret_cast<UnkUnit2771Obj*>(g_unk_7108b6bd10));
    fn_7100000250(fn_7101204714, g_unk_7108b6bd10, &g_unk_7101a19000);
    fn_7101207468(data->field_0x108.player);
    fn_7100000250(fn_71012074e8, data->field_0x108.player, &g_unk_7101a19000);
    fn_7101208cd4(data->field_0x108.data_manager);
    fn_7100000250(fn_7101208d2c, data->field_0x108.data_manager, &g_unk_7101a19000);
    fn_710120603c(manager);
    fn_71000f35d0(reinterpret_cast<char*>(data));
    fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71000f3600), data, &g_unk_7101a19000);
    fn_71012345e8(manager->field_0x280);
    fn_7100000250(fn_7101234690, manager->field_0x280, &g_unk_7101a19000);
    fn_7101233f8c(manager->field_0x318);
    fn_7100000250(fn_7101234040, manager->field_0x318, &g_unk_7101a19000);
    fn_71012337c0(manager->field_0xe0);
    fn_7100000250(fn_7101233858, manager->field_0xe0, &g_unk_7101a19000);
    fn_71012337c0(manager->field_0x168);
    fn_7100000250(fn_7101233858, manager->field_0x168, &g_unk_7101a19000);
    fn_7101205ec8(manager->field_0x1f0);

    __builtin_memset(g_unk_7108b69120, 0, 0x70);
    __builtin_memset(g_unk_7108b69120 + 0x90, 0, 0xc10);
}
