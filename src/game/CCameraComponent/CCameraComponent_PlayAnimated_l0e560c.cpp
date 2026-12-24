// Unit 2691 (CCameraComponent): starts the holder's animated camera from a property bag: hands the bag to
// the controller, copies the flags the bag holds onto it and makes it the current one.
// Inferred names, layouts and comments are unchecked unless marked.
#include <algorithm>

#include "../../game_s7/PropertyBagS7.h"
#include "../../game_s7/UnkIter.h"
#include "base/UnkParallelFind.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimatedCameraCtrl.h"
#include "game/CCameraComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

// The animated camera controller (CAnimatedCameraCtrl).
struct UnkAnimatedCtrl_l0e560c : UnkCameraCtrl {
    u8 pad_0x28[0x34 - 0x28];
    bool field_0x34;  // when set, the bag may refuse the start
    u8 pad_0x35[0x2b8 - 0x35];
    CStrId field_0x2b8;
    u8 pad_0x2c0[0x598 - 0x2c0];
    bool field_0x598;
    bool field_0x599;
    bool field_0x59a;
};
static_assert(__builtin_offsetof(UnkAnimatedCtrl_l0e560c, field_0x34) == 0x34, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCtrl_l0e560c, field_0x2b8) == 0x2b8, "layout");
static_assert(__builtin_offsetof(UnkAnimatedCtrl_l0e560c, field_0x598) == 0x598, "layout");

// The holder's map of camera controllers by id.
struct UnkReceiver {
    u8 pad_0x0[0x80];
    UnkAnimatedCtrl_l0e560c** values;  // 0x80
    CStrId* keys;                      // 0x88
    u32 count;                         // 0x90
};
static_assert(__builtin_offsetof(UnkReceiver, count) == 0x90, "layout");

// A pair, as the controller takes it.
static inline const UnkCameraCallback& Callback_l0e560c(const UnkBagPair& pair) {
    return reinterpret_cast<const UnkCameraCallback&>(pair);
}

// The record of the value named `id`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l0e560c(PropertyBag& bag, const CStrId& id) {
    PropertyRecord* records = bag.records.data;
    u64 key = id.data->Key();
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the bool named `id` from the bag into `out`, when the bag has one.
static inline void ReadBool_l0e560c(PropertyBag& bag, const CStrId& id, bool* out) {
    PropertyRecord* it = FindRecord_l0e560c(bag, id);
    if (it != &bag.records.data[bag.records.count] && it->kind == 'b') {
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 1);
    }
}

void fn_71010e560c(UnkReceiver* receiver, PropertyBag* bag, void* target, void* info, const UnkBagPair& a,
                   const UnkBagPair& b) {
    if (!bag)
        return;
    UnkAnimatedCtrl_l0e560c* ctrl = UnkParallelFind(receiver, GameManagerIdTable().field_0x7c8);
    if (!ctrl || ctrl->vf_0x0() != fn_71010e7f90())
        return;
    if (ctrl->field_0x34) {
        bool allowed = true;
        ReadBool_l0e560c(*bag, GameManagerIdTable().field_0x1dd0, &allowed);
        if (!allowed)
            return;
    }
    fn_71010ea7cc(ctrl, bag, target, static_cast<const base::global::CFilePathStrId*>(info), nullptr,
                   Callback_l0e560c(a), Callback_l0e560c(b));

    bool flag = false;
    ReadBool_l0e560c(*bag, GameManagerIdTable().field_0x1d40, &flag);
    bool value_0x598 = false;
    ReadBool_l0e560c(*bag, GameManagerIdTable().field_0x2458, &value_0x598);
    bool value_0x599 = false;
    ReadBool_l0e560c(*bag, GameManagerIdTable().field_0x1680, &value_0x599);
    bool value_0x59a = false;
    ReadBool_l0e560c(*bag, GameManagerIdTable().field_0x510, &value_0x59a);
    ctrl->field_0x598 = value_0x598;
    ctrl->field_0x599 = value_0x599;
    ctrl->field_0x59a = value_0x59a;
    ctrl->field_0x2b8.Reset();
    fn_71010e41e0(reinterpret_cast<UnkCamComp2_ovb5*>(receiver), reinterpret_cast<UnkCamEntry_ovb5*>(ctrl), flag);
}
