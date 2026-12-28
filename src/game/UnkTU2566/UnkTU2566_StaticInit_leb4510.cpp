// Static initialiser of unit 2566 (CMinimapManager): the header ids, the map's saved properties, the unit's
// reflected types (its classes, enums and collections), its string ids, the lists the map's quads are gathered in,
// how each kind of icon pulses and the fade times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_s7/UnkStaticInitS7.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkIdProperty.h"
#include "game/UnkMinimapCallback.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU106.h"
#include "game/UnkTU2566.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using namespace unk_static_init;
using base::global::CRntVector;
using base::reflection::CType;
using base::reflection::ValueType;

// A colour with its alpha, copied word by word.
struct UnkQuadColor_leb4510 {
    f32 r;
    f32 g;
    f32 b;
    f32 a;

    UnkQuadColor_leb4510(const UnkQuadColor_leb4510& o) {
        reinterpret_cast<a_u32&>(r) = reinterpret_cast<const a_u32&>(o.r);
        reinterpret_cast<a_u32&>(g) = reinterpret_cast<const a_u32&>(o.g);
        reinterpret_cast<a_u32&>(b) = reinterpret_cast<const a_u32&>(o.b);
        reinterpret_cast<a_u32&>(a) = reinterpret_cast<const a_u32&>(o.a);
    }
};

// Fade times: built by fn_71001d81bc, then given the unit's values.
struct UnkFadeTimes_leb4510 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
};

// The unit's statics, which the compiler merged into one block (UnkMinimapStatics is another view of it).
struct UnkStatics_leb4510 {
    HeaderIds2 ids;
    u8 pad_0x20[0x8];
    UnkFilePathStrIdBase definition_path;  // 0x28
    StrIdBase manager_name;                // 0x30
    StrIdBase marker_prefix;               // 0x38
    StrIdBase block_label;                 // 0x40
    StrIdBase item_label;                  // 0x48
    StrIdBase second_block_label;          // 0x50
    StrIdBase device_label;                // 0x58
    StrIdBase frozen_door_label;           // 0x60
    StrIdBase menu_name;                   // 0x68
    u8 pad_0x70[0x30];
    f32 field_0xa0;
    f32 field_0xa4;
    bool field_0xa8;
    UnkFadeTimes_leb4510 fades[3];            // 0xac
    CRntVector<UnkMinimapVec3> positions;     // 0x100
    CRntVector<UnkQuadColor_leb4510> colors;  // 0x128
    CRntVector<UnkMinimapVec2> uvs;           // 0x150
    CRntVector<u16> indices;                  // 0x178
    u8 tunable_class[8];                      // 0x1a0
};
static_assert(__builtin_offsetof(UnkStatics_leb4510, fades) == 0xac, "layout");
static_assert(__builtin_offsetof(UnkStatics_leb4510, tunable_class) == 0x1a0, "layout");

// The properties and their handlers.
extern void* g_unk_7101ca9ea0[];
extern void* g_unk_7101a9caf0[];
extern UnkPropertyEx<0x160> g_unk_71727c9af0;
extern UnkPropertyEx<> g_unk_71727ca110;
extern UnkPropertyEx<> g_unk_71727ca150;
extern UnkPropertyEx<> g_unk_71727ca1d0;
extern UnkPropertyEx<> g_unk_71727ca250;
extern UnkPropertyEx<> g_unk_71727ca290;
void fn_7100b481b8(UnkPropertyEx<>* p);
void fn_7100b37360(void* p);
using UnkIdProperty2 = UnkIdPropertyT<g_unk_7101ca9ea0>;
void fn_7100e7cdfc(UnkIdProperty2* self);

extern CStrId g_unk_71727c9960;

// The unit's classes: CMinimapManager, its tunable, SMarkerData and SAreaIconInfo.
extern void* g_unk_7101ca9ef8[];
extern UnkReflType g_unk_71727ca2d0;
extern char g_unk_71727ca408;
extern char g_unk_71727ca409;
void fn_7100e7e428(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e7ce9c();
UnkReflType* fn_7100e7f5dc();
extern CType g_type_CMinimapManager_SMarkerData;
extern char g_unk_71727ca810;
void fn_7100e86344(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e859b0();
extern CType g_type_CMinimapManager_SAreaIconInfo;
extern char g_unk_71727ca950;
void fn_7100e86d38(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e86c2c();

// Its enums, each with its converters to and from int.
extern CType g_type_EMinimapFowType;
extern char g_unk_71727caa70;
extern TypeConverter g_unk_71727caa78;
extern TypeConverter g_unk_71727caa98;
void fn_7100e87068(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100e86ebc();
__attribute__((visibility("hidden"))) void fn_7100ea6800(void* dst, const void* src);
__attribute__((visibility("hidden"))) void fn_7100ea680c(void* dst, const void* src);
extern CType g_type_EMarkerType;
extern char g_unk_71727cabd0;
extern TypeConverter g_unk_71727cabd8;
extern TypeConverter g_unk_71727cabf8;
void fn_7100e875d4(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100e871e8();
__attribute__((visibility("hidden"))) void fn_7100ea6818(void* dst, const void* src);
__attribute__((visibility("hidden"))) void fn_7100ea6824(void* dst, const void* src);
extern CType g_type_EMapTutoType;
extern char g_unk_71727cad30;
extern TypeConverter g_unk_71727cad38;
extern TypeConverter g_unk_71727cad58;
void fn_7100e87900(UnkReflType* self, const CStrId& name, void (*init)(), void* extra);
void fn_7100e87754();
__attribute__((visibility("hidden"))) void fn_7100ea6830(void* dst, const void* src);
__attribute__((visibility("hidden"))) void fn_7100ea683c(void* dst, const void* src);

// CMinimapManager::TCustomMarkerDataMap and its iterators.
extern char g_unk_71727cad78;
extern char g_unk_71727cad79;
UnkReflType* fn_7100e87a80();
UnkReflType* fn_7100e87b5c();
extern CType g_unk_71727cad80;
extern char g_unk_71727caeb8;
extern char g_unk_71727caeb9;
void fn_7100e87fbc(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e87c38();
UnkReflType* fn_7100e88140();
extern CType g_unk_71727caec0;
extern char g_unk_71727caff8;
extern char g_unk_71727caff9;
void fn_7100e885a0(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e8821c();
UnkReflType* fn_7100e88724();
extern char g_unk_71727cb170;
void fn_7100e88800(UnkReflType* self, const CStrId& name, void* a, void* b);

// CMinimapManager::TAreaMapIcons and its iterators.
extern char g_unk_71727cb171;
extern char g_unk_71727cb172;
UnkReflType* fn_7100e889f8();
UnkReflType* fn_7100e88ad4();
extern CType g_unk_71727cb178;
extern char g_unk_71727cb2b0;
extern char g_unk_71727cb2b1;
void fn_7100e88f34(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e88bb0();
UnkReflType* fn_7100e890b8();
extern CType g_unk_71727cb2b8;
extern char g_unk_71727cb3f0;
extern char g_unk_71727cb3f1;
void fn_7100e89518(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e89194();
UnkReflType* fn_7100e8969c();
extern CType g_type_CMinimapManager_TAreaMapIcons;
extern char g_unk_71727cb568;
void fn_7100e89778(UnkReflType* self, const CStrId& name, void* a, void* b);

// CMinimapManager::TGlobalMapIcons and its iterators.
extern char g_unk_71727cb569;
extern char g_unk_71727cb56a;
UnkReflType* fn_7100e8996c();
UnkReflType* fn_7100e89a48();
extern CType g_unk_71727cb570;
extern char g_unk_71727cb6a8;
extern char g_unk_71727cb6a9;
void fn_7100e89ea8(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e89b24();
UnkReflType* fn_7100e8a02c();
extern CType g_unk_71727cb6b0;
extern char g_unk_71727cb7e8;
extern char g_unk_71727cb7e9;
void fn_7100e8a48c(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e8a108();
UnkReflType* fn_7100e8a610();
extern CType g_unk_71727cb7f0;
extern char g_unk_71727cb960;
void fn_7100e8a6ec(UnkReflType* self, const CStrId& name, void* a, void* b);

// The vector of EMapTutoType and its iterators.
extern char g_unk_71727cb961;
extern char g_unk_71727cb962;
UnkReflType* fn_7100e8a8e4();
UnkReflType* fn_7100e8a9c0();
extern CType g_unk_71727cb968;
extern char g_unk_71727cbaa0;
extern char g_unk_71727cbaa1;
void fn_7100e8ae20(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e8aa9c();
UnkReflType* fn_7100e8afa4();
extern CType g_unk_71727cbaa8;
extern char g_unk_71727cbbe0;
extern char g_unk_71727cbbe1;
void fn_7100e8b404(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100e8b080();
UnkReflType* fn_7100e8b588();
extern CType g_unk_71727cbbe8;
extern char g_unk_71727cbd58;
void fn_7100e8b664(UnkReflType* self, const CStrId& name, void* a, void* b);

// The destructors of the callbacks and of the four lists.
void fn_7100e8b858(void* callback);
void fn_7100e8b88c(void* positions);
void fn_7100e8b8c8(void* colors);
void fn_7100e8b904(void* uvs);
void fn_7100e8b940(void* indices);

// How the icons pulse, by kind, under the views the unit's other files have of them (UnkBufferParam is this file's).
struct UnkIconLook_le8d8c4;
struct UnkFadeStyle_le98a38;
extern UnkIconLook_le8d8c4 g_unk_71727cbd90;
extern UnkIconLook_le8d8c4 g_unk_71727cbe10;
extern UnkIconLook_le8d8c4 g_unk_71727cbe90;
extern const UnkFadeStyle_le98a38 g_unk_71727cbf10;
extern const UnkFadeStyle_le98a38 g_unk_71727cbf90;
extern f32 g_unk_71727cc010[];
extern UnkIconLook_le8d8c4 g_unk_71727cc090;
extern UnkIconLook_le8d8c4 g_unk_71727cc110;
extern UnkIconLook_le8d8c4 g_unk_71727cc190;
extern UnkIconLook_le8d8c4 g_unk_71727cc210;
extern UnkIconLook_le8d8c4 g_unk_71727cc290;
extern UnkIconLook_le8d8c4 g_unk_71727cc310;
extern UnkIconLook_le8d8c4 g_unk_71727cc390;
extern UnkIconLook_le8d8c4 g_unk_71727cc410;
extern UnkIconLook_le8d8c4 g_unk_71727cc490;
extern UnkIconLook_le8d8c4 g_unk_71727cc510;
extern UnkIconLook_le8d8c4 g_unk_71727cc590;
extern UnkBufferParam g_unk_71727cc610;
extern UnkIconLook_le8d8c4 g_unk_71727cc690;
extern UnkIconLook_le8d8c4 g_unk_71727cc710;
extern UnkIconLook_le8d8c4 g_unk_71727cc790;
extern UnkIconLook_le8d8c4 g_unk_71727cc810;
extern UnkIconLook_le8d8c4 g_unk_71727cc890;
extern UnkIconLook_le8d8c4 g_unk_71727cc910;

struct UnkMapFadeTimes;
void fn_71001d81bc(UnkMapFadeTimes* self);

// The shared helpers see a reflected type through the placeholder layout (UnkReflType).
static inline UnkReflType* AsUnk(CType* t) { return reinterpret_cast<UnkReflType*>(t); }

// A property of the current scenario's data (its base's member is 0x160 bytes), and one of the whole save.
static inline void InitScenarioProperty(UnkPropertyEx<0x160>* p, const char* name, void* type) {
    InitPropertyExVtableFirst(p, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101ca9ea0, fn_7100ae9cc8, name, type,
                              reinterpret_cast<void (*)(UnkPropertyEx<0x160>*)>(fn_7100b481b8), fn_7100e7cdfc);
}
static inline void InitSaveProperty(UnkPropertyEx<>* p, const char* name, void* type) {
    InitPropertyExVtableFirst(p, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a9caf0, fn_71002ef5bc, name, type,
                              fn_7100b481b8, fn_7100b37360);
}

// Builds a pulse (const to its readers): the values it goes between, its length, the easing's name and how it
// repeats.
static inline void InitPulse(const void* pulse, f32 from, f32 to, f32 length, const char* easing, u32 repeat) {
    UnkBufferParam* p = static_cast<UnkBufferParam*>(const_cast<void*>(pulse));
    p->field_0x0 = from;
    p->field_0x4 = to;
    p->field_0x8 = length;
    auto* text = reinterpret_cast<base::global::CRntString*>(p->field_0x10);
    CRntString_InitWithAllocator(text, reinterpret_cast<base::IAllocator*>(&p->field_0x40));
    p->field_0x40 = g_unk_7101a1b5a0 + 2;
    p->field_0x68 = 0;
    p->field_0x70 = 0;
    CRntString_AssignCString(text, easing);
    p->field_0x78 = repeat;
    fn_7100000250(fn_7100b228e0, p, g_unk_7101a19000);
}

static inline void InitCallback(UnkMinimapCallback* callback) {
    callback->set = nullptr;
    callback->object = nullptr;
    callback->fn = nullptr;
    fn_7100000250(fn_7100e8b858, callback, g_unk_7101a19000);
}

// A list with room for `capacity` elements.
template <class T>
static inline void InitQuadList(CRntVector<T>* list, u32 capacity, void (*dtor)(void*)) {
    new (list) CRntVector<T>(0xf);
    list->Reserve(capacity);
    fn_7100000250(dtor, list, g_unk_7101a19000);
}

static inline UnkFadeTimes_leb4510* BuildFadeTimes(UnkFadeTimes_leb4510* times) {
    fn_71001d81bc(reinterpret_cast<UnkMapFadeTimes*>(times));
    return times;
}

void fn_7100eb4510() {
    UnkStatics_leb4510& statics = reinterpret_cast<UnkStatics_leb4510&>(g_unk_71729cdaa0);
    InitHeaderIds(&statics.ids);
    statics.field_0xa0 = -1.0f;
    statics.field_0xa4 = -1.0f;
    statics.field_0xa8 = true;
    InitId(&g_unk_71727c9960, "MINIMAP");

    InitScenarioProperty(reinterpret_cast<UnkPropertyEx<0x160>*>(&g_unk_71727c9968), "ForceVisible",
                         refl_TypeOf<ValueType<bool>>());
    InitScenarioProperty(&g_unk_71727c9af0, "IsOccluded", refl_TypeOf<ValueType<bool>>());
    InitScenarioProperty(reinterpret_cast<UnkPropertyEx<0x160>*>(&g_unk_71727c9c78), "ConnDiscovered",
                         refl_TypeOf<ValueType<bool>>());
    InitScenarioProperty(reinterpret_cast<UnkPropertyEx<0x160>*>(&g_unk_71727c9e00), "AreaBox",
                         g_type_base_spatial_CAABox2D);
    InitScenarioProperty(reinterpret_cast<UnkPropertyEx<0x160>*>(&g_unk_71727c9f88), "EmmyDead",
                         refl_TypeOf<ValueType<bool>>());
    InitSaveProperty(&g_unk_71727ca110, "IconLabelsRevealed", &g_type_CRntVector_CStrId);
    InitSaveProperty(&g_unk_71727ca150, "IconLabelsHidden", &g_type_CRntVector_CStrId);
    InitSaveProperty(&g_unk_71727ca190, "CustomMarkers", &g_unk_71727cb000);
    InitSaveProperty(&g_unk_71727ca1d0, "GlobalIcons", &g_unk_71727cb7f0);
    InitSaveProperty(reinterpret_cast<UnkPropertyEx<>*>(&g_unk_71727ca210), "LastPlayerPos",
                     refl_TypeOf<ValueType<base::math::CVector3D>>());
    InitSaveProperty(&g_unk_71727ca250, "DoneMapTutos", &g_unk_71727cbbe8);
    InitSaveProperty(&g_unk_71727ca290, "TestData", fn_710000ffd0());

    InitClass(&g_unk_71727ca2d0, "CMinimapManager", fn_7100e7e428, fn_7100e7ce9c);
    fn_710009ec00(&g_unk_71727ca408, &g_unk_71727ca2d0);
    fn_7100e7f5dc();
    fn_710009ec00(&g_unk_71727ca409, statics.tunable_class);
    InitTunableZeroed<0x24, 0x270>(&g_tunable_minimap_manager, fn_7100136ecc, g_unk_7101ca9ef8, fn_7100075104);
    InitClass(AsUnk(&g_type_CMinimapManager_SMarkerData), "CMinimapManager::SMarkerData", fn_7100e86344,
              fn_7100e859b0);
    fn_710009ec00(&g_unk_71727ca810, &g_type_CMinimapManager_SMarkerData);
    InitClass(AsUnk(&g_type_CMinimapManager_SAreaIconInfo), "CMinimapManager::SAreaIconInfo", fn_7100e86d38,
              fn_7100e86c2c);
    fn_710009ec00(&g_unk_71727ca950, &g_type_CMinimapManager_SAreaIconInfo);

    InitEnum(AsUnk(&g_type_EMinimapFowType), "EMinimapFowType", fn_7100e87068, fn_7100e86ebc);
    fn_710009ec00(&g_unk_71727caa70, &g_type_EMinimapFowType);
    InitEnumConverters(AsUnk(&g_type_EMinimapFowType), g_unk_71727caa78, fn_7100ea6800, g_unk_71727caa98,
                       fn_7100ea680c);
    InitEnum(AsUnk(&g_type_EMarkerType), "EMarkerType", fn_7100e875d4, fn_7100e871e8);
    fn_710009ec00(&g_unk_71727cabd0, &g_type_EMarkerType);
    InitEnumConverters(AsUnk(&g_type_EMarkerType), g_unk_71727cabd8, fn_7100ea6818, g_unk_71727cabf8, fn_7100ea6824);
    InitEnum(AsUnk(&g_type_EMapTutoType), "EMapTutoType", fn_7100e87900, fn_7100e87754);
    fn_710009ec00(&g_unk_71727cad30, &g_type_EMapTutoType);
    InitEnumConverters(AsUnk(&g_type_EMapTutoType), g_unk_71727cad38, fn_7100ea6830, g_unk_71727cad58, fn_7100ea683c);

    fn_710009ec00(&g_unk_71727cad78, fn_7100e87a80());
    fn_710009ec00(&g_unk_71727cad79, fn_7100e87b5c());
    InitClass(AsUnk(&g_unk_71727cad80),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TCustomMarkerDataMap>::TKeyElementIterator::"
              "value_type",
              fn_7100e87fbc, fn_7100e87c38, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727caeb8, &g_unk_71727cad80);
    fn_710009ec00(&g_unk_71727caeb9, fn_7100e88140());
    InitClass(AsUnk(&g_unk_71727caec0),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TCustomMarkerDataMap>::"
              "TKeyElementConstIterator::value_type",
              fn_7100e885a0, fn_7100e8821c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727caff8, &g_unk_71727caec0);
    fn_710009ec00(&g_unk_71727caff9, fn_7100e88724());
    InitCollection(AsUnk(&g_unk_71727cb000), "CMinimapManager::TCustomMarkerDataMap", fn_7100e88800);
    fn_710009ec00(&g_unk_71727cb170, &g_unk_71727cb000);

    fn_710009ec00(&g_unk_71727cb171, fn_7100e889f8());
    fn_710009ec00(&g_unk_71727cb172, fn_7100e88ad4());
    InitClass(AsUnk(&g_unk_71727cb178),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TAreaMapIcons>::TKeyElementIterator::value_type",
              fn_7100e88f34, fn_7100e88bb0, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cb2b0, &g_unk_71727cb178);
    fn_710009ec00(&g_unk_71727cb2b1, fn_7100e890b8());
    InitClass(AsUnk(&g_unk_71727cb2b8),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TAreaMapIcons>::TKeyElementConstIterator::"
              "value_type",
              fn_7100e89518, fn_7100e89194, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cb3f0, &g_unk_71727cb2b8);
    fn_710009ec00(&g_unk_71727cb3f1, fn_7100e8969c());
    InitCollection(AsUnk(&g_type_CMinimapManager_TAreaMapIcons), "CMinimapManager::TAreaMapIcons",
                   fn_7100e89778);
    fn_710009ec00(&g_unk_71727cb568, &g_type_CMinimapManager_TAreaMapIcons);

    fn_710009ec00(&g_unk_71727cb569, fn_7100e8996c());
    fn_710009ec00(&g_unk_71727cb56a, fn_7100e89a48());
    InitClass(AsUnk(&g_unk_71727cb570),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TGlobalMapIcons>::TKeyElementIterator::"
              "value_type",
              fn_7100e89ea8, fn_7100e89b24, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cb6a8, &g_unk_71727cb570);
    fn_710009ec00(&g_unk_71727cb6a9, fn_7100e8a02c());
    InitClass(AsUnk(&g_unk_71727cb6b0),
              "base::reflection::CollectionTypeMapper<CMinimapManager::TGlobalMapIcons>::TKeyElementConstIterator::"
              "value_type",
              fn_7100e8a48c, fn_7100e8a108, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cb7e8, &g_unk_71727cb6b0);
    fn_710009ec00(&g_unk_71727cb7e9, fn_7100e8a610());
    InitCollection(AsUnk(&g_unk_71727cb7f0), "CMinimapManager::TGlobalMapIcons", fn_7100e8a6ec);
    fn_710009ec00(&g_unk_71727cb960, &g_unk_71727cb7f0);

    fn_710009ec00(&g_unk_71727cb961, fn_7100e8a8e4());
    fn_710009ec00(&g_unk_71727cb962, fn_7100e8a9c0());
    InitClass(AsUnk(&g_unk_71727cb968),
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<EMapTutoType>>::TKeyElementIterator::"
              "value_type",
              fn_7100e8ae20, fn_7100e8aa9c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cbaa0, &g_unk_71727cb968);
    fn_710009ec00(&g_unk_71727cbaa1, fn_7100e8afa4());
    InitClass(AsUnk(&g_unk_71727cbaa8),
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<EMapTutoType>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100e8b404, fn_7100e8b080, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727cbbe0, &g_unk_71727cbaa8);
    fn_710009ec00(&g_unk_71727cbbe1, fn_7100e8b588());
    InitCollection(AsUnk(&g_unk_71727cbbe8), "base::global::CRntVector<EMapTutoType>", fn_7100e8b664);
    fn_710009ec00(&g_unk_71727cbd58, &g_unk_71727cbbe8);

    InitPathId(&statics.definition_path, "system/minimap/minimap.bmmdef");
    InitId(&statics.manager_name, "minimap_mamager");
    InitId(&statics.marker_prefix, "_MARKER_");
    InitId(&statics.block_label, "#MAP_ICON_BLOCK_DESTROYED");
    InitId(&statics.item_label, "#MAP_ICON_ACQUIRED_ITEM");
    InitId(&statics.second_block_label, "#MAP_ICON_BLOCK_DESTROYED");
    InitId(&statics.device_label, "#MAP_ICON_DEVICE_USED");
    InitId(&statics.frozen_door_label, "#MAP_ICON_DOOR_FROZEN");
    InitId(&statics.menu_name, "IngameMenu");
    InitCallback(&g_unk_71727cbd60);
    InitCallback(&g_unk_71727cbd78);

    InitQuadList(&statics.positions, 0x28000, fn_7100e8b88c);
    InitQuadList(&statics.colors, 0x28000, fn_7100e8b8c8);
    InitQuadList(&statics.uvs, 0x28000, fn_7100e8b904);
    InitQuadList(&statics.indices, 0x3c000, fn_7100e8b940);

    InitPulse(&g_unk_71727cbd90, 0.0f, 1.0f, 1.0f, "s", 0);
    InitPulse(&g_unk_71727cbe10, 0.0f, 1.0f, 1.0f, "s", 0);
    InitPulse(&g_unk_71727cbe90, 1.0f, 0.4f, 0.4f, "aac", 2);
    InitPulse(&g_unk_71727cbf10, 0.0f, 1.0f, 1.5f, "aa2", 2);
    InitPulse(&g_unk_71727cbf90, 0.0f, 1.1f, 3.0f, "", 0);
    InitPulse(g_unk_71727cc010, 0.0f, 1.0f, 0.3f, "a", 0);
    InitPulse(&g_unk_71727cc090, 0.0f, 1.0f, 1.0f, "s", 2);
    InitPulse(&g_unk_71727cc110, 1.0f, 1.3f, 1.0f, "s", 2);
    InitPulse(&g_unk_71727cc190, 0.0f, 1.0f, 1.0f, "as", 2);
    InitPulse(&g_unk_71727cc210, 1.0f, 2.0f, 1.0f, "qaaq", 2);
    InitPulse(&g_unk_71727cc290, 0.5f, 1.0f, 1.0f, "s", 2);
    InitPulse(&g_unk_71727cc310, 2.0f, 4.0f, 1.0f, "s", 2);
    InitPulse(&g_unk_71727cc390, 1.0f, 1.0f, 1.0f, "", 0);
    InitPulse(&g_unk_71727cc410, 2.0f, 1.3f, 1.0f, "ic", 2);
    InitPulse(&g_unk_71727cc490, 1.4f, 1.0f, 1.0f, "ic", 2);
    InitPulse(&g_unk_71727cc510, 1.0f, 0.5f, 0.4f, "s", 0);
    InitPulse(&g_unk_71727cc590, 1.0f, 0.0f, 0.4f, "s", 0);
    InitPulse(&g_unk_71727cc610, 1.0f, 0.0f, 0.5f, "s", 0);
    InitPulse(&g_unk_71727cc690, 0.0f, 1.0f, 0.3f, "s", 0);
    InitPulse(&g_unk_71727cc710, 8.0f, 1.8f, 1.0f, "qsq", 0);
    InitPulse(&g_unk_71727cc790, 0.2f, 1.0f, 0.5f, "s", 2);
    InitPulse(&g_unk_71727cc810, 1.8f, 3.0f, 0.5f, "as", 2);
    InitPulse(&g_unk_71727cc890, 0.0f, 1.0f, 0.5f, "s", 2);
    InitPulse(&g_unk_71727cc910, 1.0f, 1.0f, 0.0f, "", 2);

    UnkFadeTimes_leb4510* fade = BuildFadeTimes(&statics.fades[0]);
    fade->field_0x4 = 0.015f;
    fade->field_0x8 = 0.75f;
    fade->field_0xc = 0.1f;
    fade->field_0x10 = 0.08f;
    fade->field_0x14 = 0.005f;
    BuildFadeTimes(&statics.fades[1]);
    fade = BuildFadeTimes(&statics.fades[2]);
    fade->field_0x0 = 0.3f;
    fade->field_0x4 = 0.02f;
    fade->field_0x8 = 1.0f;
    fade->field_0xc = 0.02f;
    fade->field_0x10 = 0.7f;
    fade->field_0x18 = 0.08f;
    InitId(&g_unk_71727cc990, "MINIMAP");
}
