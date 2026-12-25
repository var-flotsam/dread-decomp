// CGameBlackboard's unit (tools/tu_map.py): adding a section. CBlackboard's own add runs first, then each
// property the section holds is set in it through fn_7100aeb78c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CGameBlackboard.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

// As src/game/CBlackboard/CBlackboard_Sections_ovb0026.cpp defines it.
class UnkBlackboardView_b0026;
void fn_71010489c4(UnkBlackboardView_b0026* self, const CStrId& key, CBlackboard::CSection* section);
// As src/game/CGameBlackboard/CGameBlackboard_Maps_ovb0064.cpp declares it.
struct UnkGameBlackboard_ovb0064;

// A section's property value (a reflected value's fields), released by its destructor. The fields are its own,
// not a base or a member of type UnkReflValue: the iterator's element then has one address expression.
struct UnkPropertyValue_laeba74 {
    void* data;
    const base::reflection::CType* type;
    u32 kind;
    u32 by_reference;

    ~UnkPropertyValue_laeba74() { fn_71000a1c60(reinterpret_cast<UnkReflValue*>(this)); }
};
static_assert(sizeof(UnkPropertyValue_laeba74) == sizeof(UnkReflValue), "UnkPropertyValue_laeba74 layout");

// An iterator over a section's properties: it walks the ids and the values together and hands out the
// current pair through an iterator value that refers to them.
struct UnkPropertyIter_laeba74 {
    UnkSectionData* data;
    base::UnkIterValue<UnkPropertyValue_laeba74, CStrId> current;

    explicit UnkPropertyIter_laeba74(UnkSectionData* data) : data(data) {
        const CStrId* ids = data->properties.ids;
        UnkPropertyValue_laeba74* values = static_cast<UnkPropertyValue_laeba74*>(data->properties.values);
        current.state = 2;
        SetValue(values);
        SetName(ids);
    }

    void SetValue(UnkPropertyValue_laeba74* value) { current.ref.element = value; }
    void SetName(const CStrId* name) { current.ref.index = name; }
    const CStrId& Name() const { return current.Index(); }

    bool AtEnd() const { return current.ref.index == &data->properties.ids[data->properties.count]; }
    void operator++() {
        ++current.ref.index;
        ++current.ref.element;
    }

    UnkReflValue* Values() const { return static_cast<UnkReflValue*>(data->properties.values); }
    UnkReflValue* End() const { return &Values()[data->properties.count]; }

    // Finds the place of `name` among the ids.
    bool FindIndex(const CStrId& name, u32& index) const {
        for (u32 i = 0; i < data->properties.count; ++i) {
            if (data->properties.ids[i] == name) {
                index = i;
                return true;
            }
        }
        return false;
    }

    // The value stored under `name`, or the end of the values.
    UnkReflValue* Find(const CStrId& name) const {
        u32 index;
        if (FindIndex(name, index))
            return &Values()[index];
        return End();
    }
};

void fn_7100aeba74(UnkGameBlackboard_ovb0064* self, const CStrId& key, CBlackboard::CSection* section) {
    fn_71010489c4(reinterpret_cast<UnkBlackboardView_b0026*>(self), key, section);
    for (UnkPropertyIter_laeba74 it(&section->data); !it.AtEnd(); ++it) {
        const CStrId& name = it.Name();
        UnkReflValue* value = it.Find(name);
        const base::reflection::CType* type = nullptr;
        void* object = nullptr;
        if (value != it.End()) {
            type = value->type;
            if (type)
                object = value->by_reference == 1 || type->m_size > 8 ? value->data : value;
        }
        UnkTypedRef property;
        fn_71000a16e0(&property, type, object);
        fn_7100aeb78c(self, key, name);
    }
}
