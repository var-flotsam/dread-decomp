// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): the node's start. Picks the dash
// target with the commander's flag at +0x15ed0 lowered, then either signals the owner's slot at +0x298 or
// starts the dash.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game/behaviortree/UnkHyperDashAttackAction_l4496a8.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// Matches when built without strict aliasing (the original reloads +0x70 after the commander's store);
// unit 662 is not in data/unit_flags.csv.

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CClass;

using UnkDashName_l4496a8 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

// Signatures as other files declare them.
struct UnkStruct_0x68;
struct UnkStringEqualsCondition_A2_b72;
struct UnkInlineString_A2_b72;

struct UnkDashAI_l4496a8 {
    void** vtable;
    u8 pad_0x8[0x15ed0 - 0x8];
    bool field_0x15ed0;

    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkDashAI_l4496a8*)>(vtable[0])(this); }
};

namespace base {
namespace reflection {
struct ReflectedObject;
}  // namespace reflection
}  // namespace base
using base::reflection::ReflectedObject;
bool fn_7100449944(UnkHyperDashAttackAction_l4496a8* self, void* target);

void CHyperDashAttackAction_Start(UnkHyperDashAttackAction_l4496a8* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->started = false;
    UnkDashAI_l4496a8* commander = nullptr;
    if (self->actor) {
        UnkDashAI_l4496a8* ai = static_cast<UnkDashAI_l4496a8*>(self->actor->field_0x240);
        if (ai && fn_710009d50c(ai->vf_0x0(), fn_710044e708()))
            commander = ai;
    }
    if (commander)
        commander->field_0x15ed0 = false;
    UnkDashName_l4496a8 name(*reinterpret_cast<const UnkDashName_l4496a8*>(&self->name));
    if (self->name_property.data != &g_string_pool->empty)
        CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(self), &self->name_property,
                      reinterpret_cast<UnkInlineString_A2_b72*>(&name));
    ReflectedObject* target = CHyperDashAttackAction_GetNamedOrCurrentAttack(reinterpret_cast<UnkHyperDashNode_ovb0095*>(self));
    self->field_0x70 = fn_7100449944(self, target);
    if (commander)
        commander->field_0x15ed0 = true;
    if (self->field_0x70) {
        void* sink = self->actor->field_0x298;
        if (sink) {
            UnkParams params;
            __builtin_memset(params.field_0x8, 0, 13);
            params.field_0x30 = 0;
            __builtin_memset(params.field_0x20, 0, 16);
            params.vtable = g_unk_7101a25b10 + 2;
            params.field_0x3b = 0;
            params.field_0x3d = 0;
            params.field_0x34 = 5;
            params.pad_0x38 = 1;
            params.field_0x39 = 1;
            params.field_0x18 = 0;
            params.field_0x1c = 1;
            fn_71006f4b0c(sink, &params, 1);
        }
    } else {
        self->started = fn_7100449bdc(self, target, false);
    }
}
