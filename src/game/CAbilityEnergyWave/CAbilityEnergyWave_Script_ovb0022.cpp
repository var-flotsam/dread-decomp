// CAbilityEnergyWave's unit (tools/tu_map.py): the reflected wrapper of fn_71003010e0 (select an ability by
// name; src/game/CAbilityEnergyWave/CAbilityEnergyWave_Select_ovb0022.cpp), answering whether it was
// selected.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::UnkReflValue;

struct UnkSelf;
struct UnkObject;
struct UnkComponent;
struct UnkPlayer;
struct UnkWorld;
struct UnkLifeComponent;
struct UnkSamusGunComponent;
struct UnkScriptCaller;
struct UnkSmLockon_A1_b64;
struct UnkSmAbility3_A2_b63;
struct UnkAbilityC_A2_b69;
struct UnkStateObject;
struct UnkEnergyWaveCompA_b49;
struct UnkEnergyWaveCompB_b49;
struct UnkEnergyWaveObject_b49;
struct UnkEnergyWaveFxComp_b49;

bool fn_71003010e0(CAbilityComponent* self, const CStrId* id, bool notify, bool);

// A pointer argument's value: null without a type.
template <class T>
static inline const T* ArgPtr(UnkReflValue* arg) {
    return arg->type ? base::reflection::refl_ArgValue<T>(arg) : nullptr;
}

static inline UnkReflValue BoolValue(bool value) {
    const base::reflection::CType* type = base::reflection::ValueType<bool>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

UnkReflValue fn_7100302c14(void*, char* obj, UnkReflValue* const* args) {
    UnkReflValue* a = args[0];
    CAbilityComponent* self =
        static_cast<CAbilityComponent*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    return BoolValue(fn_71003010e0(self, ArgPtr<CStrId>(&a[0]), *base::reflection::refl_ArgValue<u8>(&a[1]) != 0,
                                   *base::reflection::refl_ArgValue<bool>(&a[2])));
}
