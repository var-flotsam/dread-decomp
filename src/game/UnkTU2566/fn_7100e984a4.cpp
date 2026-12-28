// Unit 2566 (CMinimapManager::CTunableMinimapManager): reads a rectangle from the game manager's
// blackboard (the section g_unk_71727cc990, under the sub-id of `id` within a named definition built
// on first use); empty (inverted) bounds when it is not there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapNamedDef_b49.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU106.h"
#include "game/UnkTU2566.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "types.h"

using base::global::CStrId;

static inline UnkSubId_7100fc4b34 SubId(UnkMapNamedDef_b49& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, base::global::CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

// The rectangle's reflected type.
struct UnkMinimapRectTag;
template <>
struct base::reflection::UnkFieldTraits<UnkMinimapRectTag> {
    static const CType* type() { return reinterpret_cast<const CType*>(g_type_base_spatial_CAABox2D); }
};

UnkMinimapRect fn_7100e984a4(UnkMinimapOwner* /* self */, const CStrId* id) {
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    UnkMinimapRect bounds(__FLT_MAX__, __FLT_MAX__, -__FLT_MAX__, -__FLT_MAX__);
    UnkSubId_7100fc4b34 name = SubId(g_unk_71727c9e00, *id);
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, g_unk_71727cc990))
        base::refl_GetKeyedValue<UnkMinimapRectTag>(reinterpret_cast<char*>(section),
                                                    reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &bounds);
    return bounds;
}
