// Unit 2730 (tools/tu_map.py): for every unsigned property of one blackboard's cutscene section that equals
// `match`, stores `match` under the same name in another blackboard's section and `replacement` in the first,
// then clears both sections' changed flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/UnkDestructors.h"
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2730.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

// The game manager's blackboards, 0x148 bytes apart from +0x968.
struct UnkBlackboardSlot_l198e88 {
    CBlackboard blackboard;
    u8 pad_0xf0[0x148 - sizeof(CBlackboard)];
};
static_assert(sizeof(UnkBlackboardSlot_l198e88) == 0x148, "layout");

struct UnkGameBlackboards_l198e88 {
    u8 pad_0x0[0x968];
    UnkBlackboardSlot_l198e88 slots[1];  // 0x968
};

// A section's property value (a reflected value's fields), released by its destructor. The fields are its own,
// not a base or a member of type UnkReflValue: the iterator's element then has one address expression.
struct UnkPropertyValue_l198e88 {
    void* data;
    const base::reflection::CType* type;
    u32 kind;
    u32 by_reference;

    ~UnkPropertyValue_l198e88() { fn_71000a1c60(reinterpret_cast<UnkReflValue*>(this)); }
};
static_assert(sizeof(UnkPropertyValue_l198e88) == sizeof(UnkReflValue), "layout");

// An iterator over a section's properties: the current name and value.
struct UnkPropertyIter_l198e88 {
    UnkSectionData* data;
    base::UnkIterValue<UnkPropertyValue_l198e88, base::UnkStrIdMember> current;

    UnkPropertyIter_l198e88(UnkSectionData* data, const base::UnkStrIdMember* name, UnkPropertyValue_l198e88* value)
        : data(data) {
        current.state = 2;
        SetValue(value);
        SetName(name);
    }
    // Delegates so that both arrays are read before the pair is initialised.
    explicit UnkPropertyIter_l198e88(UnkSectionData* data)
        : UnkPropertyIter_l198e88(data, reinterpret_cast<const base::UnkStrIdMember*>(data->properties.ids),
                                  static_cast<UnkPropertyValue_l198e88*>(data->properties.values)) {}

    void SetValue(UnkPropertyValue_l198e88* value) { current.ref.element = value; }
    void SetName(const base::UnkStrIdMember* name) { current.ref.index = name; }

    // The value stored under the current name (the one past the end when there is none).
    UnkReflValue& Value() {
        u64 index = 0;
        u32 count = data->properties.count;
        if (count) {
            const base::UnkStrIdMember& name = current.Index();
            base::global::CStrId* ids = data->properties.ids;
            for (; index != count; ++index) {
                if (ids[index].data == name.data)
                    break;
            }
        }
        return static_cast<UnkReflValue*>(data->properties.values)[index];
    }

    void operator++() {
        ++current.ref.index;
        ++current.ref.element;
    }
};

inline CBlackboard::CSection* CutsceneSection_l198e88(u32 index) {
    UnkGameBlackboards_l198e88* manager = reinterpret_cast<UnkGameBlackboards_l198e88*>(g_unk_7101d47310);
    return fn_71010472e0(&manager->slots[index].blackboard, g_unk_7172a0bc98);
}

inline void SetUnsigned_l198e88(CBlackboard::CSection* section, UnkPropertyName* name, u32* value) {
    UnkTypedValue v;
    v.type = base::reflection::ValueType<u32>();
    v.value = value;
    fn_7100332c80(section, name, &v);
}

// The header declares bool flags; the original takes them as 32-bit values (nothing masks them).
void fn_7101198e88(UnkNoArg, u32 from_index, u32 replacement, u32 to_index, u32 match) {
    CBlackboard::CSection* from = CutsceneSection_l198e88(from_index);
    if (!from)
        return;
    CBlackboard::CSection* to = CutsceneSection_l198e88(to_index);
    UnkPropertyIter_l198e88 it(&from->data);
    u32 count = from->data.properties.count;
    for (u32 i = 0; i != count; ++i, ++it) {
        UnkReflValue& value = it.Value();
        fn_710009d50c(value.type, base::reflection::ValueType<u32>());
        if (*base::reflection::refl_ArgValue<u32>(&value) == match) {
            SetUnsigned_l198e88(to, reinterpret_cast<UnkPropertyName*>(&it.current.Index()), &match);
            SetUnsigned_l198e88(from, reinterpret_cast<UnkPropertyName*>(&it.current.Index()), &replacement);
        }
    }
    to->data.field_0x38 = false;
    from->data.field_0x38 = false;
}
