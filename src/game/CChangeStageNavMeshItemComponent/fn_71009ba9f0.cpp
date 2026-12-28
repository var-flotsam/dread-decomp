// Copies of fn_7100acd5d0 (src/base/reflection/fn_7100adcf10.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_71009ba9f0.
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

UnkReflType* fn_7100adc1d8();  // base::reflection::refl_GetType<gameeditor::TPropertyId>

extern UnkReflType g_unk_717275ef50;

struct CType;

struct UnkCharMap;

extern UnkReflType g_unk_7172797480 __attribute__((visibility("hidden")));
extern UnkPropertyEx<0x160> g_unk_7172796390;
extern UnkPropertyEx<0x160> g_unk_7172796518;
void fn_7100ca9504(UnkPropertyEx<0x160>* p);

extern UnkTUHeader g_unk_717273d710 __attribute__((visibility("hidden")));
extern CStrId g_unk_717273d728 __attribute__((visibility("hidden")));
extern char g_unk_717273d6f8;

// The id lives in an inline function: its guard and object are reached through the GOT.
inline const CStrId& ChangeStageNavmeshItemId() {
    static CStrId s_id("CHANGE_STAGE_NAVMESH_ITEM", true);
    return s_id;
}

void CChangeStageNavMeshItemComponent_InitStatics() {
    InitHeader(g_unk_717273d710);
    new (&g_unk_717273d728) CStrId(fn_7100de8f78(ChangeStageNavmeshItemId()));
    fn_7100000250(CStrId_Destroy, &g_unk_717273d728, &g_unk_7101a19000);
    fn_71009b9654();
    fn_710009ec00(&g_unk_717273d6f8, TUType<0x10>(g_unk_717273d728));
}

extern const char g_unk_710164b8ab[];
extern const char g_unk_710164b8ad[];
extern const char g_unk_710164b8af[];

extern void* g_unk_7101aa9278[];

