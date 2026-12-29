// GUI::CDisplayObjectDef's unit (tools/tu_map.py): this unit's copy of the blackboard reader's
// object read (fn_710104b540, src/game/CBlackboard/CBlackboard_Sections_ovb0026.cpp): reads the
// object's name id, and, for a pointer, the id of the type it points to (the registered type
// replaces the object's own when there is one), then reads the object as that type
// (fn_7100b09820).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectDef.h"
#include "game/GUI/UnkDisplayReader_ovb0108.h"
#include "game/UnkReadArg_b0026.h"
#include "game/UnkTU80.h"
#include "game/UnkTU83.h"
#include "game/UnkTU92.h"
#include "types.h"

struct UnkVersionRegistry;
struct UnkVersionEntry;

static inline void ReadId(void* reader, u32 flags, UnkReadArg_b0026* arg, u64* id) {
    arg->type = base::reflection::ValueType<base::global::CName>();
    arg->value = id;
    fn_71000ee9fc(reader, flags, arg, &base::global::CStrId::Empty());
}

s32 fn_7100b09720(UnkDisplayReader_ovb0108* self, base::reflection::ReflectedObject* obj) {
    UnkReadArg_b0026 arg;
    u64 name = (u64)-1;
    ReadId(self->reader, 0, &arg, &name);
    const base::reflection::CType* type = fn_710009c640(obj);
    if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->refl_GetDynamicClass()),
                      reinterpret_cast<const base::reflection::CType*>(fn_710009bedc()))) {
        u64 id = (u64)-1;
        ReadId(self->reader, 1, &arg, &id);
        if (id != (u64)-1)
            type = reinterpret_cast<const base::reflection::CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
    }
    return fn_7100b09820(self, obj, type);
}
