// Getters building a value of kind 2 that holds a word of the object at +0x8 of their argument
// (fn_71000a18d4 fills in the rest from the global descriptor of the word's type).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU1601.h"
#include "game/UnkTU2176.h"
#include "game/UnkTU2528.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;
#include "base/reflection/TypeObject.h"
namespace base::snd { enum class EAttenuationCurve : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::EAttenuationCurve>::object asm("g_type_base_snd_EAttenuationCurve");
namespace base::snd { enum class EReverbIntensity : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::EReverbIntensity>::object asm("g_type_base_snd_EReverbIntensity");
namespace base::snd { enum class ELowPassFilter : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::ELowPassFilter>::object asm("g_type_base_snd_ELowPassFilter");
namespace base::snd { enum class EPositionalType : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::EPositionalType>::object asm("g_type_base_snd_EPositionalType");
namespace base::snd { enum class ESndPlayerId : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::ESndPlayerId>::object asm("g_type_base_snd_ESndPlayerId");
namespace base::snd { enum class ESndLogicId : s32; }
template <> base::reflection::CType base::reflection::TypeObject<base::snd::ESndLogicId>::object asm("g_type_base_snd_ESndLogicId");
namespace CThermalDeviceComponent { enum class EPipeGroup : s32; }
template <> base::reflection::CType base::reflection::TypeObject<CThermalDeviceComponent::EPipeGroup>::object asm("g_type_CThermalDeviceComponent_EPipeGroup");
namespace game::logic::collision { enum class EColMat : u32; }
template <> base::reflection::CType base::reflection::TypeObject<game::logic::collision::EColMat>::object asm("g_type_game_logic_collision_EColMat");
enum class ELightType : u32;
template <> base::reflection::CType base::reflection::TypeObject<ELightType>::object asm("g_type_ELightType");
enum class ELightAttachment : u32;
template <> base::reflection::CType base::reflection::TypeObject<ELightAttachment>::object asm("g_type_ELightAttachment");

struct UnkArgument_d9c14c {
    u8 pad_0x0[8];
    u8* field_0x8;
};

template <u32 Offset>
static inline UnkReflValue GetWord(UnkArgument_d9c14c* argument, const void* descriptor) {
    u32 value = *reinterpret_cast<u32*>(argument->field_0x8 + Offset);
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, static_cast<const CType*>(descriptor), &value, 0);
    return result;
}

enum class EMinimapFowType : s32;
template <> const CType base::reflection::TypeObject<EMinimapFowType, const CType>::object asm("g_type_EMinimapFowType");
enum class EMarkerType : s32;
template <> const CType base::reflection::TypeObject<EMarkerType, const CType>::object asm("g_type_EMarkerType");

UnkReflValue fn_7100d9c14c(void* unused,
                           UnkArgument_d9c14c* argument) { return GetWord<0x0>(argument,
                                                                        &base::reflection::TypeObject<ELightType>::object); }
UnkReflValue fn_7100d9c1e0(void* unused,
                           UnkArgument_d9c14c* argument) { return GetWord<0x4>(argument,
                                                                        &base::reflection::TypeObject<ELightAttachment>::object); }
UnkReflValue fn_7100eaa018(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x98>(argument, &base::reflection::TypeObject<EMinimapFowType, const CType>::object); }
UnkReflValue fn_7100eaca98(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x0>(argument, &base::reflection::TypeObject<EMarkerType, const CType>::object); }

// The same getter in other units, each with its own offset and type (as the units declare the types).
#include "../game_s7/UnkStaticInitS7.h"
#include "game/UnkTUInit.h"

using unk_static_init::UnkEnumType;

enum class EDamageStrength : s32;
template <> UnkEnumType base::reflection::TypeObject<EDamageStrength, UnkEnumType>::object asm("g_type_EDamageStrength");
enum class ESwifterSpawnGroupDirection : s32;
template <> UnkEnumType base::reflection::TypeObject<ESwifterSpawnGroupDirection, UnkEnumType>::object asm("g_type_ESwifterSpawnGroupDirection");

UnkReflValue CSoundTrigger_InvokeGetter_m_eReverb(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0xac0>(argument, &base::reflection::TypeObject<base::snd::EReverbIntensity>::object); }
UnkReflValue CSoundTrigger_InvokeGetter_m_iLowPassFilter(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0xac4>(argument, &base::reflection::TypeObject<base::snd::ELowPassFilter>::object); }
UnkReflValue fn_710075d374(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0xf8>(argument, &base::reflection::TypeObject<game::logic::collision::EColMat>::object); }
UnkReflValue CCharClassAttackComponent_InvokeGetter_m_eDamageStrengthOnForcedReaction(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x78>(argument, &base::reflection::TypeObject<EDamageStrength, UnkEnumType>::object); }
UnkReflValue CSwifterSpawnGroupComponent_InvokeGetter_m_eDirection(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x420>(argument, &base::reflection::TypeObject<ESwifterSpawnGroupDirection, UnkEnumType>::object); }
UnkReflValue fn_7100a94804(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x53c>(argument, &base::reflection::TypeObject<CThermalDeviceComponent::EPipeGroup>::object); }
UnkReflValue fn_7100a94890(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x540>(argument, &base::reflection::TypeObject<CThermalDeviceComponent::EPipeGroup>::object); }
UnkReflValue CAudioPreset_InvokeGetter_ePlayerId(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x568>(argument, &base::reflection::TypeObject<base::snd::ESndPlayerId>::object); }
UnkReflValue CAudioPreset_InvokeGetter_eLogicId(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x56c>(argument, &base::reflection::TypeObject<base::snd::ESndLogicId>::object); }
UnkReflValue CAudioPreset_InvokeGetter_eAttCurve(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x570>(argument, &base::reflection::TypeObject<base::snd::EAttenuationCurve>::object); }
UnkReflValue CAudioPreset_InvokeGetter_ePositional(void* unused, UnkArgument_d9c14c* argument) { return GetWord<0x574>(argument, &base::reflection::TypeObject<base::snd::EPositionalType>::object); }
