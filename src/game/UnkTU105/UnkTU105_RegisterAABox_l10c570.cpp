// Unit 105: registers the reflected class base::spatial::CAABox and its two ids, "Min" and "Max".
// Names and layouts are placeholders.
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypeDtors.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/UnkTU105.h"
#include "game/UnkTUInit.h"

using namespace unk_static_init;

extern char g_unk_7108b6d508[];
extern UnkInlineValue g_unk_7108b6d510;
extern UnkInlineValue g_unk_7108b6d520;
void fn_710010c2a0(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_710010c194();

void RegisterCAABoxReflection() {
    InitClass(reinterpret_cast<UnkReflType*>(&g_type_base_spatial_CAABox), "base::spatial::CAABox", fn_710010c2a0, fn_710010c194);
    fn_710009ec00(g_unk_7108b6d508, &g_type_base_spatial_CAABox);
    InitInlineId(&g_unk_7108b6d510, "Min", TypeOf<base::reflection::ValueType<base::global::CStrId>>, fn_710010c424);
    InitInlineId(&g_unk_7108b6d520, "Max", TypeOf<base::reflection::ValueType<base::global::CStrId>>, fn_710010c424);
}
