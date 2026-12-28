// More per-TU static initialisers (helpers in game/UnkTUInit.h; see also fn_7100b04900.cpp):
// some TUs' data has function records after the header, and collection and vector types are
// registered for the reflected containers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkArray_71729ce018.h"
#include "base/UnkPair16.h"
#include "base/UnkStrIdRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CArenaManager/CTunableArenaManager.h"
#include "game/CBTObserverComponent.h"
#include "game/CBreakableTileManager/CTunableBreakableTileManager.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CGameBlackboard.h"
#include "game/CLightManager.h"
#include "game/CLightsDef.h"
#include "game/CLogicShapeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CWeightActivablePropComponent.h"
#include "game/GUI/CDisplayObjectDef.h"
#include "game/UnkElem188.h"
#include "game/UnkTU1629.h"
#include "game/UnkTU1632.h"
#include "game/UnkTU1670.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU2177.h"
#include "game/UnkTU2200.h"
#include "game/UnkTU2535.h"
#include "game/UnkTU2541.h"
#include "game/UnkTU2565.h"
#include "game/UnkTU2567.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "game/logic/collision/CShape.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

// The reflected types UnkReflTypeGlobals.h declares are the generated sources' CType; the registration
// helpers see a type through the placeholder layout (UnkReflType).
static inline UnkReflType* AsUnk(const base::reflection::CType* t) {
    return reinterpret_cast<UnkReflType*>(const_cast<base::reflection::CType*>(t));
}

UnkReflType* fn_7100adc1d8();  // base::reflection::refl_GetType<gameeditor::TPropertyId>

void fn_7100adcf10() {
    InitHeaderFns(g_unk_71727585d8);

    fn_710009ec00(&g_unk_7172758254, fn_7100adc1d8());
    fn_710009ec00(&g_unk_7172758255, fn_7100adc2b4());
    fn_710009ec00(&g_unk_7172758256, fn_7100adc390());

    InitConverter(g_unk_7172758258, fn_7100adc1d8, refl_TypeOf<base::reflection::ValueType<u32>>, fn_7100adc470);
    InitConverter(g_unk_7172758278, fn_7100adc1d8, refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>, reinterpret_cast<base::reflection::TypeConverter::Function>(&fn_7100adc4c0));

    new (&g_unk_7172758298) UnkValue(static_cast<u32>(-1), refl_TypeOf<base::reflection::ValueType<u32>>);
    fn_7100000250(fn_710010c424, &g_unk_7172758298, &g_unk_7101a19000);
}

void fn_7100ad28e0() {
    InitHeader(g_unk_71727568f8);
    InitClass(&g_type_SWorldGraphNode, "SWorldGraphNode", fn_7100ace28c, fn_7100acd79c);
    fn_710009ec00(&g_unk_7172755fa8, &g_type_SWorldGraphNode);
    fn_710009ec00(&g_unk_7172755fa9, fn_7100ace884());
    fn_710009ec00(&g_unk_7172755faa, fn_7100ace960());
    InitClass(&g_unk_7172755fb0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<SWorldGraphNode>>::TKeyElementIterator::"
              "value_type",
              fn_7100acedc0, fn_7100acea3c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727560e8, &g_unk_7172755fb0);
    fn_710009ec00(&g_unk_71727560e9, fn_7100acef44());
    InitClass(&g_unk_71727560f0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<SWorldGraphNode>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100acf3a4, fn_7100acf020, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172756228, &g_unk_71727560f0);
    fn_710009ec00(&g_unk_7172756229, fn_7100acf528());
    InitCollection(&g_type_CRntVector_SWorldGraphNode, "base::global::CRntVector<SWorldGraphNode>",
                   fn_7100acf604);
    fn_710009ec00(&g_unk_71727563a0, &g_type_CRntVector_SWorldGraphNode);
    fn_710009ec00(&g_unk_71727563a1, fn_7100acf7f8());
}

void fn_7100aef910() {
    InitHeader(g_unk_717275bf40);
    InitClass(&g_type_CGameBBPropID, "CGameBBPropID", fn_7100ae96e8, fn_7100ae963c);
    fn_710009ec00(&g_unk_717275b6b8, &g_type_CGameBBPropID);
    InitConverterTo(g_unk_717275b6c0, &g_type_CGameBBPropID, refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>, fn_7100aebf80);
    InitConverterFrom(g_unk_717275b6e0, &g_type_CGameBBPropID, refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>, reinterpret_cast<base::reflection::TypeConverter::Function>(&fn_7100aec000));
    fn_7100ae9e7c();
    fn_710009ec00(&g_unk_717275b700, &g_unk_717275bf60);
    fn_710009ec00(&g_unk_717275b701, fn_7100aea26c());
    fn_710009ec00(&g_unk_717275b702, fn_7100aea348());
    InitClass(&g_unk_717275b708,
              "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary< base::global::CStrId, "
              "CGameBlackboard::TPropDeltaValues >>::TKeyElementIterator::value_type",
              fn_7100aea7a8, fn_7100aea424, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275b840, &g_unk_717275b708);
    fn_710009ec00(&g_unk_717275b841, fn_7100aea92c());
    InitClass(&g_unk_717275b848,
              "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary< base::global::CStrId, "
              "CGameBlackboard::TPropDeltaValues >>::TKeyElementConstIterator::value_type",
              fn_7100aead8c, fn_7100aeaa08, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275b980, &g_unk_717275b848);
    fn_710009ec00(&g_unk_717275b981, fn_7100aeaf10());
    InitCollection(&g_type_CRntSmallDictionary_CStrId_CGameBlackboard_TPropDeltaValues,
               "base::global::CRntSmallDictionary< base::global::CStrId, CGameBlackboard::TPropDeltaValues >",
               fn_7100aeafec);
    fn_710009ec00(&g_unk_717275baf8, &g_type_CRntSmallDictionary_CStrId_CGameBlackboard_TPropDeltaValues);
}

void fn_7100b0a100() {
    InitHeaderFns(g_unk_717275ed68);
    fn_7100b04a5c();
    fn_710009ec00(&g_unk_717275e1f8, TUType<0xb0>(g_unk_717275ed68));
    fn_710009ec00(&g_unk_717275e1f9, fn_7100b05394());
    fn_710009ec00(&g_unk_717275e1fa, fn_7100b05470());
    fn_710009ec00(&g_unk_717275e1fb, fn_7100b0554c());
    fn_710009ec00(&g_unk_717275e1fc, fn_7100b05628());
    InitClass(&g_unk_717275e200,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectDef*>>::"
              "TKeyElementIterator::value_type",
              fn_7100b05a88, fn_7100b05704, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275e338, &g_unk_717275e200);
    fn_710009ec00(&g_unk_717275e339, fn_7100b05c0c());
    InitClass(&g_unk_717275e340,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectDef*>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100b0606c, fn_7100b05ce8, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275e478, &g_unk_717275e340);
    fn_710009ec00(&g_unk_717275e479, fn_7100b061f0());
    InitCollection(&g_type_CRntVector_GUI_CDisplayObjectDef_ptr,
                   "base::global::CRntVector<GUI::CDisplayObjectDef*>", fn_7100b062cc);
    fn_710009ec00(&g_unk_717275e5f0, &g_type_CRntVector_GUI_CDisplayObjectDef_ptr);
}

extern UnkReflType g_unk_717275ef50;

void fn_7100b0d6c0() {
    InitHeader(g_unk_717275f8c8);
    InitClass(&g_unk_717275ef50, "GUI::CDisplayObjectStateDef", fn_7100b0a6cc, fn_7100b0a450);
    fn_710009ec00(&g_unk_717275f088, &g_unk_717275ef50);
    fn_710009ec00(&g_unk_717275f089, fn_7100b08378());
    fn_710009ec00(&g_unk_717275f08a, fn_7100b0a9a8());
    fn_710009ec00(&g_unk_717275f08b, fn_7100b0aa84());
    InitClass(&g_unk_717275f090,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectStateDef*>>::"
              "TKeyElementIterator::value_type",
              fn_7100b0aee4, fn_7100b0ab60, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275f1c8, &g_unk_717275f090);
    fn_710009ec00(&g_unk_717275f1c9, fn_7100b0b068());
    InitClass(&g_unk_717275f1d0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectStateDef*>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100b0b4c8, fn_7100b0b144, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_717275f308, &g_unk_717275f1d0);
    fn_710009ec00(&g_unk_717275f309, fn_7100b0b64c());
    InitCollection(&g_type_CRntVector_GUI_CDisplayObjectStateDef_ptr,
                   "base::global::CRntVector<GUI::CDisplayObjectStateDef*>", fn_7100b0b728);
    fn_710009ec00(&g_unk_717275f480, &g_type_CRntVector_GUI_CDisplayObjectStateDef_ptr);
}

void fn_7100b797e0() {
    InitHeader(g_unk_7172766bb8);
    InitClass(&g_unk_7172766130, "GUI::CSkin", fn_7100b7612c, fn_7100b75ea8);
    fn_710009ec00(&g_unk_7172766268, &g_unk_7172766130);
    fn_710009ec00(&g_unk_7172766269, fn_7100b762b0());
    fn_710009ec00(&g_unk_717276626a, fn_7100b7638c());
    fn_710009ec00(&g_unk_717276626b, fn_7100b76468());
    InitClass(&g_unk_7172766270,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CSkin*>>::TKeyElementIterator::"
              "value_type",
              fn_7100b768c8, fn_7100b76544, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727663a8, &g_unk_7172766270);
    fn_710009ec00(&g_unk_71727663a9, fn_7100b76a4c());
    InitClass(&g_unk_71727663b0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CSkin*>>::TKeyElementConstIterator:"
              ":value_type",
              fn_7100b76eac, fn_7100b76b28, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727664e8, &g_unk_71727663b0);
    fn_710009ec00(&g_unk_71727664e9, fn_7100b77030());
    InitCollection(&g_type_CRntVector_GUI_CSkin_ptr, "base::global::CRntVector<GUI::CSkin*>", fn_7100b7710c);
    fn_710009ec00(&g_unk_7172766660, &g_type_CRntVector_GUI_CSkin_ptr);
}

void fn_7100b81290() {
    InitHeader(g_unk_7172767b98);
    InitClass(&g_unk_7172767000, "GUI::CSpriteSheet", fn_7100b7d580, fn_7100b7d05c);
    fn_710009ec00(&g_unk_7172767138, &g_unk_7172767000);
    fn_710009ec00(&g_unk_7172767139, fn_7100b7d880());
    fn_710009ec00(&g_unk_717276713a, fn_7100b7d95c());
    fn_710009ec00(&g_unk_717276713b, fn_7100b7da38());
    InitClass(&g_unk_7172767140,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "GUI::CSpriteSheet*>>::TKeyElementIterator::value_type",
              fn_7100b7de98, fn_7100b7db14, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172767278, &g_unk_7172767140);
    fn_710009ec00(&g_unk_7172767279, fn_7100b7e01c());
    InitClass(&g_unk_7172767280,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "GUI::CSpriteSheet*>>::TKeyElementConstIterator::value_type",
              fn_7100b7e47c, fn_7100b7e0f8, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727673b8, &g_unk_7172767280);
    fn_710009ec00(&g_unk_71727673b9, fn_7100b7e600());
    InitCollection(&g_type_CRntDictionary_CStrId_GUI_CSpriteSheet_ptr,
                   "base::global::CRntDictionary<base::global::CStrId, GUI::CSpriteSheet*>",
               fn_7100b7e6dc);
    fn_710009ec00(&g_unk_7172767530, &g_type_CRntDictionary_CStrId_GUI_CSpriteSheet_ptr);
}

void fn_7100b84970() {
    InitHeader(g_unk_7172768668);
    InitClass(&g_unk_7172767bb0, "GUI::CSpriteSheetItem::STexUV", fn_7100b8172c, fn_7100b81620);
    fn_710009ec00(&g_unk_7172767ce8, &g_unk_7172767bb0);
    InitClass(&g_unk_7172767cf0, "GUI::CSpriteSheetItem", fn_7100b819bc, fn_7100b818b0);
    fn_710009ec00(&g_unk_7172767e28, &g_unk_7172767cf0);
    fn_710009ec00(&g_unk_7172767e29, fn_7100b80034());
    fn_710009ec00(&g_unk_7172767e2a, fn_7100b81b40());
    fn_710009ec00(&g_unk_7172767e2b, fn_7100b81c1c());
    InitClass(&g_unk_7172767e30,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CSpriteSheetItem*>>::"
              "TKeyElementIterator::value_type",
              fn_7100b8207c, fn_7100b81cf8, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172767f68, &g_unk_7172767e30);
    fn_710009ec00(&g_unk_7172767f69, fn_7100b82200());
    InitClass(&g_unk_7172767f70,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CSpriteSheetItem*>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100b82660, fn_7100b822dc, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727680a8, &g_unk_7172767f70);
    fn_710009ec00(&g_unk_71727680a9, fn_7100b827e4());
    InitCollection(&g_type_CRntVector_GUI_CSpriteSheetItem_ptr,
                   "base::global::CRntVector<GUI::CSpriteSheetItem*>", fn_7100b828c0);
    fn_710009ec00(&g_unk_7172768220, &g_type_CRntVector_GUI_CSpriteSheetItem_ptr);
}

void fn_7100c92b10() {
    InitHeader(g_unk_7172794a98);
    fn_7100c81418();
    fn_710009ec00(&g_unk_71727930c8, TUType<0x38>(g_unk_7172794a98));
    fn_7100c828a4();
    fn_710009ec00(&g_unk_71727930c9, TUType<0x170>(g_unk_7172794a98));
    fn_710009ec00(&g_unk_71727930ca, fn_7100c837d4());
    fn_710009ec00(&g_unk_71727930cb, fn_7100c838b0());
    InitClass(&g_unk_71727930d0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<CCutSceneDef::CActorDef>>::"
              "TKeyElementIterator::value_type",
              fn_7100c83d1c, fn_7100c8398c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172793208, &g_unk_71727930d0);
    fn_710009ec00(&g_unk_7172793209, fn_7100c83ea0());
    InitClass(&g_unk_7172793210,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<CCutSceneDef::CActorDef>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100c8430c, fn_7100c83f7c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172793348, &g_unk_7172793210);
    fn_710009ec00(&g_unk_7172793349, fn_7100c84490());
    InitCollection(&g_type_CRntVector_CCutSceneDef_CActorDef,
                   "base::global::CRntVector<CCutSceneDef::CActorDef>", fn_7100c8456c);
    fn_710009ec00(&g_unk_71727934c0, &g_type_CRntVector_CCutSceneDef_CActorDef);
    fn_7100c84768();
    fn_710009ec00(&g_unk_71727934c1, const_cast<base::reflection::CType*>(&g_unk_7172794d40));
    fn_710009ec00(&g_unk_71727934c2, fn_7100c84da4());
    fn_710009ec00(&g_unk_71727934c3, fn_7100c84e80());
    InitClass(&g_unk_71727934c8,
              "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary<base::global::CStrId, "
              "CCutSceneDef::CAnimationLayerDef>>::TKeyElementIterator::value_type",
              fn_7100c852ec, fn_7100c84f5c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172793600, &g_unk_71727934c8);
    fn_710009ec00(&g_unk_7172793601, fn_7100c85470());
    InitClass(&g_unk_7172793608,
              "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary<base::global::CStrId, "
              "CCutSceneDef::CAnimationLayerDef>>::TKeyElementConstIterator::value_type",
              fn_7100c858dc, fn_7100c8554c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172793740, &g_unk_7172793608);
    fn_710009ec00(&g_unk_7172793741, fn_7100c85a60());
    InitCollection(&g_type_CRntSmallDictionary_CStrId_CCutSceneDef_CAnimationLayerDef,
               "base::global::CRntSmallDictionary<base::global::CStrId, CCutSceneDef::CAnimationLayerDef>",
               fn_7100c85b3c);
    fn_710009ec00(&g_unk_71727938b8, &g_type_CRntSmallDictionary_CStrId_CCutSceneDef_CAnimationLayerDef);
    fn_7100c85d3c();
    fn_710009ec00(&g_unk_71727938b9, AsUnk(&g_unk_7172794e78));
    fn_710009ec00(&g_unk_71727938ba, fn_7100c868ec());
    fn_710009ec00(&g_unk_71727938bb, fn_7100c869c8());
    InitClass(&g_unk_71727938c0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<CCutSceneDef::CTakeDef>>::"
              "TKeyElementIterator::value_type",
              fn_7100c86e34, fn_7100c86aa4, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727939f8, &g_unk_71727938c0);
    fn_710009ec00(&g_unk_71727939f9, fn_7100c86fb8());
    InitClass(&g_unk_7172793a00,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<CCutSceneDef::CTakeDef>>::"
              "TKeyElementConstIterator::value_type",
              fn_7100c87424, fn_7100c87094, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172793b38, &g_unk_7172793a00);
    fn_710009ec00(&g_unk_7172793b39, fn_7100c875a8());
    InitCollection(&g_type_CRntVector_CCutSceneDef_CTakeDef,
                   "base::global::CRntVector<CCutSceneDef::CTakeDef>", fn_7100c87684);
    fn_710009ec00(&g_unk_7172793cb0, &g_type_CRntVector_CCutSceneDef_CTakeDef);
    fn_710009ec00(&g_unk_7172793cb1, fn_7100c8787c());
}

void fn_7100d6ff80() {
    InitHeader(g_unk_71727b4f88);
    fn_7100d69690();
    fn_710009ec00(&g_unk_71727b3dd8, TUType<0x20>(g_unk_71727b4f88));
    fn_710009ec00(&g_unk_71727b3dd9, fn_71009155a8());
    fn_710009ec00(&g_unk_71727b3dda, fn_7100d6a05c());
    fn_710009ec00(&g_unk_71727b3ddb, fn_7100913068());
    InitConverter(g_unk_71727b3de0, fn_71009155a8, fn_7100913068, fn_7100d6e22c);
    fn_710009ec00(&g_unk_71727b3e00, fn_7100d6a138());
    fn_710009ec00(&g_unk_71727b3e01, fn_7100d6a214());
    InitClass(&g_unk_71727b3e08,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "game::logic::collision::CShape*>>::TKeyElementIterator::value_type",
              fn_7100d6a674, fn_7100d6a2f0, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727b3f40, &g_unk_71727b3e08);
    fn_710009ec00(&g_unk_71727b3f41, fn_7100d6a7f8());
    InitClass(&g_unk_71727b3f48,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "game::logic::collision::CShape*>>::TKeyElementConstIterator::value_type",
              fn_7100d6ac58, fn_7100d6a8d4, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727b4080, &g_unk_71727b3f48);
    fn_710009ec00(&g_unk_71727b4081, fn_7100d6addc());
    InitCollection(&g_unk_71727b4088,
                   "base::global::CRntDictionary<base::global::CStrId, game::logic::collision::CShape*>",
               fn_7100d6aeb8);
    fn_710009ec00(&g_unk_71727b41f8, &g_unk_71727b4088);
    fn_710009ec00(&g_unk_71727b41f9, fn_7100d6b088());
    fn_710009ec00(&g_unk_71727b41fa, fn_7100d6b164());
    InitClass(&g_unk_71727b4200,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "game::logic::collision::CShape const*>>::TKeyElementIterator::value_type",
              fn_7100d6b5c4, fn_7100d6b240, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727b4338, &g_unk_71727b4200);
    fn_710009ec00(&g_unk_71727b4339, fn_7100d6b748());
    InitClass(&g_unk_71727b4340,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CStrId, "
              "game::logic::collision::CShape const*>>::TKeyElementConstIterator::value_type",
              fn_7100d6bba8, fn_7100d6b824, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727b4478, &g_unk_71727b4340);
    fn_710009ec00(&g_unk_71727b4479, fn_7100d6bd2c());
    InitCollection(&g_unk_71727b4480,
               "base::global::CRntDictionary<base::global::CStrId, game::logic::collision::CShape const*>",
               fn_7100d6be08);
    fn_710009ec00(&g_unk_71727b45f0, &g_unk_71727b4480);
}

void fn_7100da1ce0() {
    InitHeader(g_unk_71727bb618);
    fn_7100d9cf20();
    fn_710009ec00(&g_unk_71727ba998, TUType<0x20>(g_unk_71727bb618));
    fn_710009ec00(&g_unk_71727ba999, fn_7100d9d978());
    fn_710009ec00(&g_unk_71727ba99a, fn_7100d9da54());
    fn_710009ec00(&g_unk_71727ba99b, fn_7100d9db30());
    fn_710009ec00(&g_unk_71727ba99c, fn_7100d9dc0c());
    InitClass(
        &g_unk_71727ba9a0,
        "base::reflection::CollectionTypeMapper<base::global::CRntVector<CLightInfo>>::TKeyElementIterator::value_type",
        fn_7100d9e06c, fn_7100d9dce8, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727baad8, &g_unk_71727ba9a0);
    fn_710009ec00(&g_unk_71727baad9, fn_7100d9e1f0());
    InitClass(&g_unk_71727baae0,
              "base::reflection::CollectionTypeMapper<base::global::CRntVector<CLightInfo>>::TKeyElementConstIterator::"
              "value_type",
              fn_7100d9e650, fn_7100d9e2cc, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727bac18, &g_unk_71727baae0);
    fn_710009ec00(&g_unk_71727bac19, fn_7100d9e7d4());
    InitCollection(&g_type_CRntVector_CLightInfo, "base::global::CRntVector<CLightInfo>", fn_7100d9e8b0);
    fn_710009ec00(&g_unk_71727bad90, &g_type_CRntVector_CLightInfo);
    fn_710009ec00(&g_unk_71727bad91, fn_7100d9eaa4());
    fn_710009ec00(&g_unk_71727bad92, fn_7100d9eb80());
}

void fn_7100db21d0() {
    InitHeader(g_unk_71727bc9d0);
    new (TUAt<CStrId, 0x18>(g_unk_71727bc9d0)) CStrId("ITEM_WEAPON_MISSILE_MAX", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x18>(g_unk_71727bc9d0), &g_unk_7101a19000);
    new (TUAt<CStrId, 0x20>(g_unk_71727bc9d0)) CStrId("ITEM_WEAPON_MISSILE_CURRENT", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x20>(g_unk_71727bc9d0), &g_unk_7101a19000);
    InitEnum(&base::reflection::TypeObject<EAmiibo, UnkReflType>::object, "EAmiibo", fn_7100daf558, fn_7100daf1cc);
    fn_710009ec00(&g_unk_71727bc988, &base::reflection::TypeObject<EAmiibo, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<EAmiibo, UnkReflType>::object, g_unk_71727bc990, fn_7100db2038, g_unk_71727bc9b0, fn_7100db2044);
}

void fn_7100e0ecb0() {
    InitHeaderFns(g_unk_71727c0520);
    fn_7100e07bb8();
    fn_710009ec00(&g_unk_71727bf9b0, TUType<0xb0>(g_unk_71727c0520));
    fn_710009ec00(&g_unk_71727bf9b1, fn_7100e085b0());
    fn_710009ec00(&g_unk_71727bf9b2, fn_7100e0868c());
    InitClass(&g_unk_71727bf9b8,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CFilePathStrId, "
              "CLightsDef>>::TKeyElementIterator::value_type",
              fn_7100e08aec, fn_7100e08768, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727bfaf0, &g_unk_71727bf9b8);
    fn_710009ec00(&g_unk_71727bfaf1, fn_7100e08c70());
    InitClass(&g_unk_71727bfaf8,
              "base::reflection::CollectionTypeMapper<base::global::CRntDictionary<base::global::CFilePathStrId, "
              "CLightsDef>>::TKeyElementConstIterator::value_type",
              fn_7100e090d0, fn_7100e08d4c, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727bfc30, &g_unk_71727bfaf8);
    fn_710009ec00(&g_unk_71727bfc31, fn_7100e09254());
    InitCollection(&g_type_CRntDictionary_CFilePathStrId_CLightsDef,
                   "base::global::CRntDictionary<base::global::CFilePathStrId, CLightsDef>",
               fn_7100e09330);
    fn_710009ec00(&g_unk_71727bfda8, &g_type_CRntDictionary_CFilePathStrId_CLightsDef);
    fn_710009ec00(&g_unk_71727bfda9, AsUnk(fn_7100ad6568()));
    fn_710009ec00(&g_unk_71727bfdaa, fn_7100e09500());
    fn_710009ec00(&g_unk_71727bfdab, fn_7100e095dc());
    fn_710009ec00(&g_unk_71727bfdac, fn_7100e096b8());
}

struct UnkCharMap;

void fn_7100e7c980() {
    InitHeader(g_unk_71727c9948);
    {
        char chars[7];
        chars[0] = ' ';
        chars[1] = '-';
        chars[2] = '=';
        chars[3] = '+';
        chars[4] = 'o';
        chars[5] = 'O';
        chars[6] = '@';
        fn_7100e768b0(&g_unk_71727c8f58, chars, sizeof(chars), 10, nullptr, 15);
    }
    fn_7100000250(fn_7100e76a5c, &g_unk_71727c8f58, &g_unk_7101a19000);
    fn_710009ec00(&g_unk_71727c8f80, fn_7100e76a98());
    fn_710009ec00(&g_unk_71727c8f81, fn_7100e76b74());
    InitClass(&g_unk_71727c8f88, "base::reflection::CollectionTypeMapper<minimapGrid::TMinimapVisMap>::TKeyElementIterator::value_type", fn_7100e76fd4, fn_7100e76c50, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727c90c0, &g_unk_71727c8f88);
    fn_710009ec00(&g_unk_71727c90c1, fn_7100e77158());
    InitClass(&g_unk_71727c90c8, "base::reflection::CollectionTypeMapper<minimapGrid::TMinimapVisMap>::TKeyElementConstIterator::value_type", fn_7100e775b8, fn_7100e77234, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_71727c9200, &g_unk_71727c90c8);
    fn_710009ec00(&g_unk_71727c9201, fn_7100e7773c());
    InitCollection(&g_unk_71727c9208, "minimapGrid::TMinimapVisMap", fn_7100e77818);
    fn_710009ec00(&g_unk_71727c9378, &g_unk_71727c9208);
    InitClass(&g_type_CMinimapGrid_SGridDef, "CMinimapGrid::SGridDef", fn_7100e77d68, fn_7100e77a0c);
    fn_710009ec00(&g_unk_71727c94b8, &g_type_CMinimapGrid_SGridDef);
    InitPropertyExVtableFirst(&g_unk_71727c94c0, g_unk_7101a45fe8, g_unk_71726db788, g_unk_7101a45f90, fn_71002ef5bc,
                   "MINIMAP_VISIBILITY", &g_unk_71727c9208,
                   reinterpret_cast<void (*)(UnkPropertyEx<>*)>(fn_71004fd2cc), fn_71004fa3b8);
}



void fn_7100acb290() {
    InitHeader(g_unk_7172755b78);
    new (&g_unk_7172755b00) CStrId("ACTIVABLE", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172755b00, &g_unk_7101a19000);
    InitPropertyVtableFirst(&g_unk_7172755b08, g_unk_7101a97370, g_unk_71726db788, "Opened", refl_TypeOf<base::reflection::ValueType<bool>>(), fn_7100acacf8,
                 fn_7100ac8db0);
    new (TUAt<CStrId, 0x0>(g_unk_7172755b90)) CStrId("collision_close", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x0>(g_unk_7172755b90), &g_unk_7101a19000);
    new (TUAt<CStrId, 0x8>(g_unk_7172755b90)) CStrId("player_detector", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x8>(g_unk_7172755b90), &g_unk_7101a19000);
    new (TUAt<CStrId, 0x10>(g_unk_7172755b90)) CStrId("closed", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x10>(g_unk_7172755b90), &g_unk_7101a19000);
    new (TUAt<CStrId, 0x18>(g_unk_7172755b90)) CStrId("opened", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x18>(g_unk_7172755b90), &g_unk_7101a19000);
    fn_7100ac8e2c();
    fn_710009ec00(&g_unk_7172755b30, TUType<0x28>(g_unk_7172755b90));
}

extern UnkReflType g_unk_7172797480 __attribute__((visibility("hidden")));
extern UnkPropertyEx<0x160> g_unk_7172796390;
extern UnkPropertyEx<0x160> g_unk_7172796518;
void fn_7100ca9504(UnkPropertyEx<0x160>* p);

void fn_7100ca6150() {
    InitHeader(g_unk_7172797460);
    new (&g_unk_7172796388) CStrId("BLEAKABLE", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172796388, &g_unk_7101a19000);
    InitPropertyExVtableFirst(&g_unk_7172796390, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101aa52d0, fn_7100ae9cc8,
                   "PB_AND_SM", refl_TypeOf<base::reflection::ValueType<u32>>(), fn_7100ca9504, fn_7100ca3be4);
    InitPropertyExVtableFirst(&g_unk_7172796518, g_unk_7101a889c8, g_unk_71726db788, g_unk_7101aa52d0, fn_7100ae9cc8,
                   "VIGNETTE", refl_TypeOf<base::reflection::ValueType<u32>>(), fn_7100ca9504, fn_7100ca3be4);
    InitClass(&g_unk_71727966a0, "CBreakableTileManager", fn_7100ca3e50, fn_7100ca3c84);
    fn_710009ec00(&g_unk_71727967d8, &g_unk_71727966a0);
    fn_710009ec00(&g_unk_71727967d9, fn_7100ca3fb0());
    InitClass(&g_type_CBreakableTileManager_STileGroupGroup, "CBreakableTileManager::STileGroupGroup", fn_7100ca4090, fn_7100ca408c);
    fn_710009ec00(&g_unk_7172796918, &g_type_CBreakableTileManager_STileGroupGroup);
    fn_710009ec00(&g_unk_7172796919, fn_7100ca4214());
    fn_7100ca42f4();
    fn_710009ec00(&g_unk_717279691a, &g_unk_7172797480);
    InitTunable(&g_tunable_breakable_tile_manager, fn_7100136ecc, g_unk_7101aa5328, fn_7100075104);
    fn_710009ec00(&g_unk_7172796971, fn_7100ca4f04());
    fn_710009ec00(&g_unk_7172796972, fn_7100ca4fe0());
    InitClass(&g_unk_7172796978, "base::reflection::CollectionTypeMapper<base::global::CRntPooledDictionary<base::global::CStrId, CBreakableTileManager::STileGroupGroup>>::TKeyElementIterator::value_type", fn_7100ca5440, fn_7100ca50bc, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172796ab0, &g_unk_7172796978);
    fn_710009ec00(&g_unk_7172796ab1, fn_7100ca55c4());
    InitClass(&g_unk_7172796ab8, "base::reflection::CollectionTypeMapper<base::global::CRntPooledDictionary<base::global::CStrId, CBreakableTileManager::STileGroupGroup>>::TKeyElementConstIterator::value_type", fn_7100ca5a24, fn_7100ca56a0, AsUnk(&g_unk_7101d5e2e0));
    fn_710009ec00(&g_unk_7172796bf0, &g_unk_7172796ab8);
    fn_710009ec00(&g_unk_7172796bf1, fn_7100ca5ba8());
    InitCollection(&g_type_CRntPooledDictionary_CStrId_CBreakableTileManager_STileGroupGroup,
                   "base::global::CRntPooledDictionary<base::global::CStrId, CBreakableTileManager::STileGroupGroup>", fn_7100ca5c84);
    fn_710009ec00(&g_unk_7172796d68, &g_type_CRntPooledDictionary_CStrId_CBreakableTileManager_STileGroupGroup);
    new (&g_unk_7172796d70[0]) CFilePathStrId("maps/blocks/breakable_block_undefined/breakable_block_undefined.bcmdl", true);
    new (&g_unk_7172796d70[1]) CFilePathStrId("maps/blocks/breakable_block_powerbeam/breakable_block_powerbeam.bcmdl", true);
    new (&g_unk_7172796d70[2]) CFilePathStrId("maps/blocks/breakable_block_bomb/breakable_block_bomb.bcmdl", true);
    new (&g_unk_7172796d70[3]) CFilePathStrId("maps/blocks/breakable_block_missile/breakable_block_missile.bcmdl", true);
    new (&g_unk_7172796d70[4]) CFilePathStrId("maps/blocks/breakable_block_supermissile/breakable_block_supermissile.bcmdl", true);
    new (&g_unk_7172796d70[5]) CFilePathStrId("maps/blocks/breakable_block_powerbomb/breakable_block_powerbomb.bcmdl", true);
    new (&g_unk_7172796d70[6]) CFilePathStrId("maps/blocks/breakable_block_screwattack/breakable_block_screwattack.bcmdl", true);
    new (&g_unk_7172796d70[7]) CFilePathStrId("maps/blocks/breakable_block_weight/breakable_block_weight.bcmdl", true);
    new (&g_unk_7172796d70[8]) CFilePathStrId("maps/blocks/breakable_block_baby/breakable_block_baby.bcmdl", true);
    new (&g_unk_7172796d70[9]) CFilePathStrId("maps/blocks/breakable_block_speedbuster/breakable_block_speedbuster.bcmdl", true);
    fn_7100000250(fn_7100ca5e60, nullptr, &g_unk_7101a19000);
}

void fn_7100e16af0() {
    InitHeader(g_unk_71727c0a38);
    new (&g_unk_71727c0918) CStrId("ARENA", true);
    fn_7100000250(CStrId_Destroy, &g_unk_71727c0918, &g_unk_7101a19000);
    InitPropertyVtableFirst(&g_unk_71727c0920, g_unk_7101aa9c38, g_unk_71726db788, "PrevSG", refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>(), fn_7100e165e8,
                 fn_7100e140c0);
    InitPropertyVtableFirst(&g_unk_71727c0948, g_unk_7101aa9c38, g_unk_71726db788, "SG", refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>(), fn_7100e165e8,
                 fn_7100e140c0);
    InitPropertyVtableFirst(&g_unk_71727c0970, g_unk_7101aa9c38, g_unk_71726db788, "AllDead", refl_TypeOf<base::reflection::ValueType<bool>>(), fn_7100e165e8,
                 fn_7100e140c0);
    InitPropertyVtableFirst(&g_unk_71727c0998, g_unk_7101aa9c38, g_unk_71726db788, "UseIntro", refl_TypeOf<base::reflection::ValueType<bool>>(), fn_7100e165e8,
                 fn_7100e140c0);
    fn_7100e1413c();
    fn_710009ec00(&g_unk_71727c09c0, TUType<0x30>(g_unk_71727c0a58));
    InitTunable(&g_tunable_arena_manager, fn_7100136ecc, g_unk_7101aa9c90, fn_7100075104);
    new (&g_unk_71727c0a58) CRntString("Intro");
    fn_7100000250(reinterpret_cast<void (*)(void*)>(CRntString_Destroy), &g_unk_71727c0a58, &g_unk_7101a19000);
}


extern UnkTUHeader g_unk_7172755cf8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172755d10 __attribute__((visibility("hidden")));
extern char g_unk_7172755cf0;

// The id lives in an inline function: its guard and object are reached through the GOT.
inline const CStrId& WorldGraphId() {
    static CStrId s_id("WORLDGRAPH", true);
    return s_id;
}

void fn_7100acd5d0() {
    InitHeader(g_unk_7172755cf8);
    new (&g_unk_7172755d10) CStrId(fn_7100de8f78(WorldGraphId()));
    fn_7100000250(CStrId_Destroy, &g_unk_7172755d10, &g_unk_7101a19000);
    fn_7100acb4ac();
    fn_710009ec00(&g_unk_7172755cf0, TUType<0x10>(g_unk_7172755d10));
}

extern const char g_unk_710164b8ab[];
extern const char g_unk_710164b8ad[];
extern const char g_unk_710164b8af[];

void fn_7100ad39e0() {
    InitHeader(g_unk_7172756998);
    fn_710009ec00(&g_unk_7172756940, fn_710025d654());
    InitConverter(g_unk_7172756948, fn_710025d654, refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>, reinterpret_cast<base::reflection::TypeConverter::Function>(&fn_7100ad37c0));
    new (&g_unk_7172756968) UnkValue(CStrId(g_unk_710164b8ab, true), refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>);
    fn_7100000250(fn_710010c424, &g_unk_7172756968, &g_unk_7101a19000);
    new (&g_unk_7172756978) UnkValue(CStrId(g_unk_710164b8ad, true), refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>);
    fn_7100000250(fn_710010c424, &g_unk_7172756978, &g_unk_7101a19000);
    new (&g_unk_7172756988) UnkValue(CStrId(g_unk_710164b8af, true), refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>);
    fn_7100000250(fn_710010c424, &g_unk_7172756988, &g_unk_7101a19000);
}

extern void* g_unk_7101aa9278[];

void fn_7100da7050() {
    InitHeader(g_unk_71727bc598);
    InitEnum(&base::reflection::TypeObject<CAIManager::EAIGroup, UnkReflType>::object, "CAIManager::EAIGroup", fn_7100da6938, fn_7100da684c);
    fn_710009ec00(&g_unk_71727bc3a8, &base::reflection::TypeObject<CAIManager::EAIGroup, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CAIManager::EAIGroup, UnkReflType>::object, g_unk_71727bc3b0, fn_7100dab9bc, g_unk_71727bc3d0, fn_7100dab9c8);
    InitEnum(&base::reflection::TypeObject<CAIManager::EBumpMode, UnkReflType>::object, "CAIManager::EBumpMode", fn_7100da6cc4, fn_7100da6ab8);
    fn_710009ec00(&g_unk_71727bc508, &base::reflection::TypeObject<CAIManager::EBumpMode, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<CAIManager::EBumpMode, UnkReflType>::object, g_unk_71727bc510, fn_7100dab9d4, g_unk_71727bc530, fn_7100dab9e0);
    new (TUAt<CFilePathStrId, 0x30>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice00_weak.bcmdl", true);
    new (TUAt<CFilePathStrId, 0x38>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice01_weak.bcmdl", true);
    new (TUAt<CFilePathStrId, 0x40>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice02_weak.bcmdl", true);
    fn_7100000250(fn_7100da6e50, nullptr, &g_unk_7101a19000);
    new (TUAt<CFilePathStrId, 0x48>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice00_strong.bcmdl", true);
    new (TUAt<CFilePathStrId, 0x50>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice01_strong.bcmdl", true);
    new (TUAt<CFilePathStrId, 0x58>(g_unk_71727bc5b0)) CFilePathStrId("actors/props/barelyice/models/barelyice02_strong.bcmdl", true);
    fn_7100000250(fn_7100da6f50, nullptr, &g_unk_7101a19000);
    new (TUAt<CStrId, 0x0>(g_unk_71727bc5b0)) CStrId("ITEM_OPTIC_CAMOUFLAGE", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x0>(g_unk_71727bc5b0), &g_unk_7101a19000);
    fn_7100da7408();
    fn_710009ec00(&g_unk_71727bc550, TUType<0xb8>(g_unk_71727bc5b0));
    InitTunable(&g_tunable_ai_manager, fn_7100136ecc, g_unk_7101aa9278, fn_7100075104);
}


void fn_7100c77cd0() {
    InitHeader(g_unk_7172791e70);
    new (&g_unk_7172791e48) base::global::CRntVector<UnkElem188>(0xf);
    g_unk_7172791e48.Reserve(50);
    fn_7100000250(fn_7100c66ab0, &g_unk_7172791e48, &g_unk_7101a19000);
    new (&g_unk_7172791e88) CStrId("ConeCollisionScene", true);
    fn_7100000250(CStrId_Destroy, &g_unk_7172791e88, &g_unk_7101a19000);
}

void fn_7100da54b0() {
    InitHeader(g_unk_71727bc0f8);
    InitClass(AsUnk(&g_unk_71727bbe68), "CBaseGameLink", fn_7100da4a08, fn_7100da4720);
    fn_710009ec00(&g_unk_71727bbfa0, AsUnk(&g_unk_71727bbe68));
    fn_710009ec00(&g_unk_71727bbfa1, fn_7100da4cf0());
    InitConverterTo(g_unk_71727bbfa8, AsUnk(&g_unk_71727bbe68), refl_TypeOf<base::reflection::ValueType<base::global::CStrId>>, reinterpret_cast<base::reflection::TypeConverter::Function>(&fn_7100da5184));
    new (&g_unk_71727bbfc8) CStrId("{EMPTY}", true);
    fn_7100000250(CStrId_Destroy, &g_unk_71727bbfc8, &g_unk_7101a19000);
    new (&g_unk_71727bbfd0) CStrId("{BROKEN}", true);
    fn_7100000250(CStrId_Destroy, &g_unk_71727bbfd0, &g_unk_7101a19000);
    g_unk_71727bbfd8.field_0x0 = 0;
    g_unk_71727bbfd8.field_0x8 = 0;
}


void fn_7100ebefd0() {
    InitHeader(g_unk_71729ce040);
    InitClass(&g_unk_71729cdd78, "minimap::CAnimatedValue::SAnimConfig", fn_7100eb6b48, fn_7100eb695c);
    fn_710009ec00(&g_unk_71729cdeb0, &g_unk_71729cdd78);
    InitEnum(&base::reflection::TypeObject<minimap::EIconAnimID, UnkReflType>::object, "minimap::EIconAnimID", fn_7100eb71d8, fn_7100eb6ccc);
    fn_710009ec00(&g_unk_71729cdfd0, &base::reflection::TypeObject<minimap::EIconAnimID, UnkReflType>::object);
    InitEnumConverters(&base::reflection::TypeObject<minimap::EIconAnimID, UnkReflType>::object, g_unk_71729cdfd8, fn_7100ebecec, g_unk_71729cdff8, fn_7100ebecf8);
    new (TUAt<CStrId, 0x0>(g_unk_71729ce058)) CStrId("digital_medium", true);
    fn_7100000250(CStrId_Destroy, TUAt<CStrId, 0x0>(g_unk_71729ce058), &g_unk_7101a19000);
    g_unk_71729ce018.field_0x0 = 0;
    g_unk_71729ce018.field_0x8 = 0;
    g_unk_71729ce018.field_0x10 = 0;
    g_unk_71729ce018.field_0x18 = 10;
    g_unk_71729ce018.field_0x1c = 0xe;
    g_unk_71729ce018.allocator = GetDefaultAllocator();
    fn_7100000250(fn_7100eb7590, &g_unk_71729ce018, &g_unk_7101a19000);
}
