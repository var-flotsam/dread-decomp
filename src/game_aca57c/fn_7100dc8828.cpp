// Three setters that store `true` under a property of the "USER_DATA" section of the
// singleton's data (unless that data is locked at 0xe8), then tell the singleton (created on
// first use) through fn_7101203854. Three getters read the same properties (false when the
// section is missing).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2768.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

struct UnkUserDataOwner;
struct UnkPropertyName;

static inline UnkUserDataOwner* GetOwner() {
    if (!g_unk_7101d47308) {
        UnkUserDataOwner* owner = static_cast<UnkUserDataOwner*>(AllocateObject(0x2b8, 0x3f));
        fn_710120320c(owner);
        g_unk_7101d47308 = owner;
    }
    return g_unk_7101d47308;
}

template <UnkPropertyName* Name>
static inline void SetFlag() {
    CBlackboard* data = fn_710120384c(GetOwner());
    {
        UnkTypedValue v;
        CStrId section_name("USER_DATA", true);
        bool value = true;
        CBlackboard::CSection* section = fn_71010472e0(data, section_name);
        if (section && !data->field_0xe8) {
            v.type = base::reflection::ValueType<bool>();
            v.value = &value;
            fn_7100332c80(section, Name, &v);
        }
    }
    fn_7101203854(GetOwner());
}

void fn_7100dc8828() { SetFlag<&g_unk_71727bd270>(); }
void fn_7100dc8948() { SetFlag<&g_unk_71727bd288>(); }
void fn_7100dc8a68() { SetFlag<&g_unk_71727bd2a0>(); }


template <UnkPropertyName* Name>
static inline bool GetFlag() {
    CBlackboard* data = fn_710120384c(GetOwner());
    bool value = false;
    {
        CStrId section_name("USER_DATA", true);
        if (CBlackboard::CSection* section = fn_7101047270(data, section_name))
            fn_710006d11c(section, reinterpret_cast<const CStrId*>(Name), &value);
    }
    return value;
}

// Asked of the rush manager, which they do not read.
bool fn_7100dc8b88(UnkRush_b0195*) { return GetFlag<&g_unk_71727bd270>(); }
bool fn_7100dc8c5c(UnkRush_b0195*) { return GetFlag<&g_unk_71727bd288>(); }
bool fn_7100dc8d30(UnkRush_b0195*) { return GetFlag<&g_unk_71727bd2a0>(); }
