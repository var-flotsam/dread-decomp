// CAIAimAngToFrameAction's unit (tools/tu_map.py unit 1733): reads the float "Angle" (0 when it is not a number)
// from the owner's property bag (+0x220, the bag at +0x80), shifts it by half the aim range (the AI component's
// +0x1610 +0x3ac, else 2pi), sets the action's time to that share of the length at +0x10 +0x28 (fn_7100c95f74)
// and refreshes the owner's +0x228 when there is one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/CModelUpdaterComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

struct UnkActionInstance_ovb0073;
void fn_7100c95f74(UnkActionInstance_ovb0073* self, bool from_start, bool to_end, f32 t);

struct UnkPropOwner_lb90594 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkAimRange_lb90594 {
    u8 pad_0x0[0x3ac];
    f32 range;  // 0x3ac
};

struct UnkAimAI_lb90594 {
    u8 pad_0x0[0x1610];
    UnkAimRange_lb90594* aim;  // 0x1610
};

struct UnkAimOwner_lb90594 {
    u8 pad_0x0[0x220];
    UnkPropOwner_lb90594* props;  // 0x220
    char* field_0x228;
    u8 pad_0x230[0x10];
    UnkAimAI_lb90594* ai;  // 0x240
};

struct UnkAimAnim_lb90594 {
    u8 pad_0x0[0x28];
    f32 length;  // 0x28
};

struct UnkAimAngToFrame_lb90594 {
    u8 pad_0x0[0x10];
    UnkAimAnim_lb90594* anim;    // 0x10
    UnkAimOwner_lb90594* owner;  // 0x18
};

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_lb90594(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

void CAIAimAngToFrameAction_ApplyAnglePropertyAsFrame(UnkAimAngToFrame_lb90594* self) {
    static CStrId s_angle("Angle", true);
    f32 angle = 0.0f;
    PropertyBag& bag = self->owner->props->bag;
    PropertyRecord* it = FindRecord_lb90594(bag, s_angle.data->Key());
    if (it != &bag.records.data[bag.records.count] && it->kind == 'f') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &angle, 4);
        if (__builtin_isnan(angle))
            angle = 0.0f;
    }
    UnkAimAI_lb90594* ai = self->owner->ai;
    f32 range = ai && ai->aim ? ai->aim->range : 6.2831855f;
    angle += range * 0.5f;
    fn_7100c95f74(reinterpret_cast<UnkActionInstance_ovb0073*>(self), false, true, angle * self->anim->length / range);
    if (char* target = self->owner->field_0x228)
        fn_71011729a8(target);
}
