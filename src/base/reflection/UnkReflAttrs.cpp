// From unit 70 of tools/tu_map.py (0x71000934b8-0x71000943bc; its initialiser,
// src/game_s1/fn_7100094300.cpp, registers the "base::reflection::EAttributeTarget" enum): a
// reflected element's attributes (Attributes, base/reflection/ReflectedAttributes.h), values keyed
// by the attribute key's name, and the insertion every attribute registration goes through
// (fn_71000934b8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCloneHelpers.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::AttributeKey;
using base::reflection::Attributes;
using base::reflection::UnkReflValue;
using base::reflection::TypedValueRef;

// The attribute registry (GOT-reached): the known attribute keys by name in a keyed array at +0xc0
// of 0x18-byte records, looked up by a shared out-of-line copy (src/clones/).
struct UnkVersionRegistry;
struct UnkClone_fn_71000a53c0;
extern template void* base::refl_KeyedFind<UnkClone_fn_71000a53c0, 0xc0, 0x18>(char*, const base::UnkStrIdMember*);

// A known attribute: the type its values must have (null: any) and the targets it applies to (a bit
// per target); a set flag at +0x14 refuses every value.
struct UnkReflAttrInfo {
    u8 pad_0x0[0x8];
    const CType* type;
    u32 targets;
    bool refused;

    bool IsRefused() const { return refused; }
    bool AppliesTo(u32 target) const { return (targets & (1u << target)) != 0; }
};

// Whether a new value of `value`'s type may be added under `key`.
static inline bool CanAdd(const Attributes* attrs, const AttributeKey& key, const TypedValueRef& value,
                          const UnkReflAttrInfo* info, bool known) {
    if (!g_unk_7101d4c8d0 && key.name == fn_710000d120().name)
        return true;
    if (!known)
        return false;
    u8 fits;
    if (info->IsRefused())
        fits = !info->refused;
    else
        fits = !info->type || fn_710009d52c(value.type, info->type);
    bool ok = fits;
    if (fits & 1)
        ok = info->AppliesTo(static_cast<u32>(attrs->target));
    return ok;
}

// Adds `value` under `key` at the end, growing both arrays by the step when full.
static inline void Append(Attributes* attrs, const CStrId& key, const UnkReflValue* value) {
    auto& map = attrs->values;
    if (map.count == map.capacity)
        fn_7100093dd0(reinterpret_cast<UnkPropertyArrays*>(&map), map.count + map.step);
    new (&map.keys[map.count]) CStrId(key);
    fn_71000a179c(&map.values[map.count], value);
    ++map.count;
}

// Where the value is held: inline when it fits in 8 bytes, else through `data`.
static inline const void* ValueData(const UnkReflValue& value) {
    if (!value.type)
        return nullptr;
    return value.by_reference == 1 || value.type->m_size > 8 ? value.data : &value;
}

static inline void Replace(UnkReflValue* slot, const CType* type, const void* value) {
    fn_71000a1c60(slot);
    fn_71000a18d4(slot, type, value, false);
}

// Stores `value` in `slot`, converted to `type` when that differs and can be copied.
static inline void SetValue(UnkReflValue* slot, const CType* type, const TypedValueRef& value) {
    if (type && value.type != type && type->m_copyConstruct) {
        UnkReflValue converted = fn_71000a1774(&value, type);
        Replace(slot, converted.type, ValueData(converted));
        fn_71000a1c60(&converted);
    } else {
        Replace(slot, value.type, value.value);
    }
}

// Adds `value` under `key`, or replaces the value already there. A new key is taken only when the
// registry knows it, it accepts the value's type and applies to this element's target (without a
// registry, "_EditorOnly" alone). The value is stored converted to the attribute's type when that
// differs and can be copied.
void SetAttribute(Attributes* attrs, const AttributeKey& key, const TypedValueRef& value) {
    const UnkReflAttrInfo* info = nullptr;
    if (g_unk_7101d4c8d0)
        info = static_cast<const UnkReflAttrInfo*>(base::refl_KeyedFind<UnkClone_fn_71000a53c0, 0xc0, 0x18>(
            reinterpret_cast<char*>(g_unk_7101d4c8d0), reinterpret_cast<const base::UnkStrIdMember*>(&key.name)));
    const bool known = info != nullptr;
    const CType* type = known && info->type ? info->type : attrs->default_type;
    UnkReflValue* slot = attrs->values.Find(key.name);
    if (slot == attrs->values.End()) {
        if (!CanAdd(attrs, key, value, info, known))
            return;
        UnkReflValue empty = base::reflection::refl_EmptyValue();
        Append(attrs, key.name, &empty);
        // The value just added (the first one when the count wraps).
        const u32 count = attrs->values.count;
        slot = attrs->values.values;
        if (count != 0)
            slot = &slot[count] - 1;
        fn_71000a1c60(&empty);
    }
    if (slot)
        SetValue(slot, type, value);
}
