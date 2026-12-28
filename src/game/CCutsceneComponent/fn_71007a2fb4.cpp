// Reflection fields and functions of CCutsceneComponent. Written from the refl_attrs draft; one
// return-type getter lives in this class's translation unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CCutsceneComponent.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkTU36.h"
#include "game/UnkTU69.h"
#include "game/UnkTU83.h"
#include "game/UnkTU89.h"
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CVariable;
using base::reflection::CFunction;
using base::reflection::UnkTunable;
#include "base/reflection/TypeObject.h"
template <> base::reflection::CType base::reflection::TypeObject<void>::object asm("g_type_void");
namespace gameeditor { enum class EEditorModeDataFlow : s32; }
template <> base::reflection::CType base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object asm("g_type_gameeditor_EEditorModeDataFlow");
namespace base::serialization { enum class EPersistence : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::serialization::EPersistence>::object asm("g_type_base_serialization_EPersistence");
using base::reflection::CTypedValue;
using base::reflection::FunctionArguments;
// The functions' invokers (base::reflection::FunctionInvoker), with the initialisers and attribute adders.
CTypedValue CCutsceneComponent_InvokeCutsceneNameGetter(void* data, void* object, FunctionArguments* args);
void fn_71007a515c(CFunction* fn, const char* name);
CTypedValue fn_71007ad5e8(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad648(void* data, void* object, FunctionArguments* args);
void fn_71007a52d8(CFunction* fn, const char* name);
CTypedValue fn_71007ad78c(void* data, void* object, FunctionArguments* args);
void fn_71007a544c(CFunction* fn, const char* name);
CTypedValue CCutsceneComponent_InvokeSetupCurrentTakePositions(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad8d4(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad8e8(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad91c(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad950(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad984(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad9b8(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007ad9ec(void* data, void* object, FunctionArguments* args);
CTypedValue CCutsceneComponent_InvokeHasCutsceneBeenPlayed(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007adb08(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007adb3c(void* data, void* object, FunctionArguments* args);
extern const base::reflection::CType g_unk_71727199c0 __attribute__((visibility("hidden")));
CTypedValue fn_71007adb50(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007adba0(void* data, void* object, FunctionArguments* args);
CTypedValue fn_71007adbe8(void* data, void* object, FunctionArguments* args);
void fn_71007a55c8(CFunction* fn, const char* name);
CTypedValue fn_71007ade14(void* data, void* object, FunctionArguments* args);
void fn_71007adc7c(CFunction* fn);
void fn_71007a5744(CFunction* fn, const char* name);
CTypedValue fn_71007ae270(void* data, void* object, FunctionArguments* args);
CTypedValue CCutsceneComponent_InvokeSetExtraActorStatus(void* data, void* object, FunctionArguments* args);
void fn_7100302b38(CFunction* fn);
CTypedValue CCutsceneComponent_InvokeOnExtraActorVisibilityPerTakeChanged(void* data, void* object, FunctionArguments* args);
void fn_71007ae40c(CFunction* fn);

void fn_71007a2fb4(CClass* cls) {
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("_m_sCutsceneName_GetterFunction", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("_m_sCutsceneName_GetterFunction", true));
        fn->return_type = base::reflection::ValueType<CStrId>();
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CCutsceneComponent_InvokeCutsceneNameGetter;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("_m_sCutsceneName_SetterFunction", true)))
        fn_71007a515c(fn, "_m_sCutsceneName_SetterFunction");
    CVariable* field0 = AddReflectedField(cls, CStrId("sCutsceneName", true), base::reflection::ValueType<CStrId>(), 0xffffffff, cls->m_functions.size() - 2, cls->m_functions.size() - 1);
    field0->attrs.Add<bool>(base::reflection::attr::EditorVisible(), true);
    CVariable* field1 = AddReflectedField(cls, CStrId("bDisableScenarioEntitiesOnPlay", true), base::reflection::ValueType<bool>(), 0x20e, -1, -1);
    field1->attrs.Add<bool>(base::reflection::attr::DefaultValue(), true);
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("_m_vOriginalPos_GetterFunction", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("_m_vOriginalPos_GetterFunction", true));
        fn->return_type = base::reflection::ValueType<base::math::CVector3D>();
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad5e8;
    }
    CVariable* field2 = AddReflectedField(cls, CStrId("vOriginalPos", true), base::reflection::ValueType<base::math::CVector3D>(), 0xffffffff, cls->m_functions.size() - 1, -1);
    field2->attrs.Add<s32>(base::reflection::attr::PersistenceKey(), &base::reflection::TypeObject<base::serialization::EPersistence>::object, 0);
    field2->attrs.Add<s32>(base::reflection::attr::EditorModeDataFlowKey(), &base::reflection::TypeObject<gameeditor::EEditorModeDataFlow>::object, 1);
    field2->attrs.Add<bool>(base::reflection::attr::EditorVisible(), false);
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("_m_vctCutscenesOffsets_GetterFunction", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("_m_vctCutscenesOffsets_GetterFunction", true));
        fn->return_type = &g_type_CRntVector_base_math_CVector3D;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad648;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("_m_vctCutscenesOffsets_SetterFunction", true)))
        fn_71007a52d8(fn, "_m_vctCutscenesOffsets_SetterFunction");
    CVariable* field3 = AddReflectedField(cls, CStrId("vctCutscenesOffsets", true), &g_type_CRntVector_base_math_CVector3D, 0xffffffff, cls->m_functions.size() - 2, cls->m_functions.size() - 1);
    field3->attrs.Add<bool>(base::reflection::attr::EditorVisible(), false);
    CVariable* field4 = AddReflectedField(cls, CStrId("vctExtraInvolvedSubareas", true), &g_type_CRntVector_CStrId, 0x80, -1, -1);
    CVariable* field5 = AddReflectedField(cls, CStrId("vctExtraInvolvedActors", true), &g_unk_7172719170, 0xd0, -1, -1);
    field5->attrs.Add<CStrId>(base::reflection::attr::CreateElement(), CStrId("CreateExtraActor", true));
    field5->element_attrs.Add<CStrId>(base::reflection::attr::DisplayName(), CStrId("Extra Actor", true));
    CVariable* field6 = AddReflectedField(cls, CStrId("vctOnBeforeCutsceneStartsLA", true), &g_type_CRntVector_std_unique_ptr_CTriggerLogicAction, 0xf8, -1, -1);
    CVariable* field7 = AddReflectedField(cls, CStrId("vctOnAfterCutsceneEndsLA", true), &g_type_CRntVector_std_unique_ptr_CTriggerLogicAction, 0x120, -1, -1);
    CVariable* field8 = AddReflectedField(cls, CStrId("bHasSamusAsExtraActor", true), base::reflection::ValueType<bool>(), 0x210, -1, -1);
    field8->attrs.Add<bool>(base::reflection::attr::EditorVisible(), false);
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetupCutsceneForEditor", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetupCutsceneForEditor", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad78c;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("ChangeToTake", true)))
        fn_71007a544c(fn, "ChangeToTake");
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetupCurrentTakePositions", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetupCurrentTakePositions", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CCutsceneComponent_InvokeSetupCurrentTakePositions;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetGlobalfreeCamera", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetGlobalfreeCamera", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad8d4;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("LoadExtraInvolvedSubareas", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("LoadExtraInvolvedSubareas", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad8e8;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("ShowAllExtraActors", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("ShowAllExtraActors", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad91c;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("HideAllExtraActors", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("HideAllExtraActors", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad950;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("RetrieveExtraActorsVisibleStatus", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("RetrieveExtraActorsVisibleStatus", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad984;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("LaunchCutscene", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("LaunchCutscene", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad9b8;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("LaunchCutsceneImmediate", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("LaunchCutsceneImmediate", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ad9ec;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("HasCutsceneBeenPlayed", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("HasCutsceneBeenPlayed", true));
        fn->return_type = base::reflection::ValueType<bool>();
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CCutsceneComponent_InvokeHasCutsceneBeenPlayed;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("OnTakeChanged", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("OnTakeChanged", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007adb08;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("ResetOffsets", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("ResetOffsets", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007adb3c;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("CreateExtraActor", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("CreateExtraActor", true));
        fn->return_type = (fn_71007a225c(), &g_unk_71727199c0);
        fn->returns_reference = true;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007adb50;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("ContinueCutsceneIfTakeLooped", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("ContinueCutsceneIfTakeLooped", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007adba0;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("TryLaunchCutscene", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("TryLaunchCutscene", true));
        fn->return_type = base::reflection::ValueType<bool>();
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007adbe8;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("QueueCutscenePlayer", true)))
        fn_71007a55c8(fn, "QueueCutscenePlayer");
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetTakePlayMode", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetTakePlayMode", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ade14;
        fn_71007adc7c(fn);
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SkipCutscene", true)))
        fn_71007a5744(fn, "SkipCutscene");
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("GetCutscene", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("GetCutscene", true));
        fn->return_type = fn_71007adf30();
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &fn_71007ae270;
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("SetExtraActorStatus", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("SetExtraActorStatus", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CCutsceneComponent_InvokeSetExtraActorStatus;
        fn_7100302b38(fn);
        ResizeParameterAttributes(fn, fn->params.count);
        fn->ParamAttrs(0)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_sTargetActorId", true));
        fn->ParamAttrs(1)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_bEnabled", true));
        fn->ParamAttrs(2)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_bRestoreVisibility", true));
    }
    if (CFunction* fn = AddReflectedFunction(cls, CStrId("OnExtraActorVisibilityPerTakeChanged", true))) {
        fn->name.ReleaseAndTake(base::global::CStrId("OnExtraActorVisibilityPerTakeChanged", true));
        fn->return_type = &base::reflection::TypeObject<void>::object;
        fn->returns_reference = false;
        fn->returns_const = false;
        fn->invoker_data = nullptr;
        fn->invoker = &CCutsceneComponent_InvokeOnExtraActorVisibilityPerTakeChanged;
        fn_71007ae40c(fn);
        ResizeParameterAttributes(fn, fn->params.count);
        fn->ParamAttrs(0)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_uExtraActorIndex", true));
        fn->ParamAttrs(1)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_uTakeIndex", true));
        fn->ParamAttrs(2)->Add<CStrId>(base::reflection::attr::Name(), CStrId("_bState", true));
    }
}
