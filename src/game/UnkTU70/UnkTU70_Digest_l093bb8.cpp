// Unit 70: the digest of a reflected element's attributes: for each attribute the registry marks as
// digested, its key's hash and its value's hash go into a hash stream.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkHashStream.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/UnkTU70.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;
using base::reflection::TypedValueRef;

struct UnkVersionRegistry;
struct UnkClone_fn_71000a53c0;
extern template void* base::refl_KeyedFind<UnkClone_fn_71000a53c0, 0xc0, 0x18>(char*, const base::UnkStrIdMember*);

struct UnkReflValueArg;
// The hash of a value given as a type and a typed reference.
u32 fn_710009db88(const base::reflection::CType* type, const TypedValueRef* value);

// One attribute as an iterator over the attribute arrays yields it: the key and value pointed to
// (kind 2), or a key and value of its own (kind 1), or nothing (kind 0).
struct UnkReflAttrEntry {
    struct Owned {
        CStrId key;
        UnkReflValue value;
    };
    struct Ref {
        CStrId* key;
        UnkReflValue* value;
    };
    alignas(8) u8 storage[0x20];
    u32 kind;

    UnkReflAttrEntry(CStrId* key, UnkReflValue* value) : kind(2) {
        Refs().key = key;
        Refs().value = value;
    }
    ~UnkReflAttrEntry() {
        switch (kind) {
        case 1:
            fn_71000a1c60(&Own().value);
            Own().key.~CStrId();
            break;
        case 2:
            break;
        default:
            return;
        }
        kind = 0;
    }

    Owned& Own() { return *reinterpret_cast<Owned*>(storage); }
    Ref& Refs() { return *reinterpret_cast<Ref*>(storage); }
    CStrId* Key() { return kind == 2 ? Refs().key : &Own().key; }
    UnkReflValue* Value() { return kind == 2 ? Refs().value : &Own().value; }
    void operator++() {
        ++Refs().key;
        ++Refs().value;
    }
    bool operator!=(UnkReflAttrEntry& other) { return Refs().key != other.Refs().key; }
};

u32 HashFlaggedAttributeKeysAndValues(void* ref) {
    auto& attrs = static_cast<base::reflection::Attributes*>(ref)->values;
    UnkScopedRntFile stream(0x16, nullptr);
    u32 count = attrs.count;
    UnkReflValue* values = attrs.values;
    UnkReflAttrEntry end(&attrs.keys[count], &values[count]);
    for (UnkReflAttrEntry it(attrs.keys, values); it != end; ++it) {
        // The registry's copy of the key (base::reflection::AttributeKey).
        auto* info = static_cast<base::reflection::AttributeKey*>(base::refl_KeyedFind<UnkClone_fn_71000a53c0, 0xc0, 0x18>(
            reinterpret_cast<char*>(g_unk_7101d4c8d0), reinterpret_cast<const base::UnkStrIdMember*>(it.Key())));
        if (!info || !info->hashed)
            continue;
        stream.Put(it.Key()->data->Key());
        TypedValueRef arg;
        fn_71000a1710(reinterpret_cast<UnkReflValueArg*>(&arg), it.Value());
        stream.Put(fn_710009db88(arg.type, &arg));
    }
    return stream.Finish();
}
