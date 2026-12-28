// CSamusAimAngToFrameAction's unit (tools/tu_map.py unit 2210): reads the float "Angle" (degrees) from the
// owner's property bag (+0x220, the bag at +0x80), turns it into radians in [0, 2pi), sets the action's time to
// that share of the length at +0x10 +0x28 (fn_7100c967c8) and refreshes the owner's +0x228 when there is one.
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
void fn_7100c967c8(UnkActionInstance_ovb0073* self, f32 t);

struct UnkPropOwner_lc9b784 {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkAimOwner_lc9b784 {
    u8 pad_0x0[0x220];
    UnkPropOwner_lc9b784* props;  // 0x220
    char* field_0x228;
};

struct UnkAimAnim_lc9b784 {
    u8 pad_0x0[0x28];
    f32 length;  // 0x28
};

struct UnkAimAngToFrame_lc9b784 {
    u8 pad_0x0[0x10];
    UnkAimAnim_lc9b784* anim;    // 0x10
    UnkAimOwner_lc9b784* owner;  // 0x18
};

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_lc9b784(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [&id](const PropertyRecord& r) { return r.key == id.data->Key(); }).p;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100c9b784(UnkAimAngToFrame_lc9b784* self) {
    static CStrId s_angle("Angle", true);
    f32 degrees = 0.0f;
    PropertyBag& bag = self->owner->props->bag;
    PropertyRecord* it = FindRecord_lc9b784(bag, s_angle);
    if (it != &bag.records.data[bag.records.count] && it->kind == 'f') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &degrees, 4);
    }
    f32 angle = degrees * 3.141592653589793 / 180.0;
    if (angle < 0.0f)
        angle += 6.2831855f;
    fn_7100c967c8(reinterpret_cast<UnkActionInstance_ovb0073*>(self), self->anim->length * angle / 6.2831855f);
    if (char* target = self->owner->field_0x228)
        fn_71011729a8(target);
}
