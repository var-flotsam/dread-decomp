// Unit 1646: a blackboard upgrade step: unless the blackboard already has the section that area names,
// adds that area to the list of areas the "MINIMAP" section stores.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2564.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

extern UnkPropertyEx<> g_unk_71727ca150;

// A list of string ids whose growth moves the ids over, releasing the moved-from ones.
struct UnkAreaList_lae8eb0 : CRntVector<CStrId> {
    explicit UnkAreaList_lae8eb0(u32 flags) : CRntVector<CStrId>(flags) {}

    void MoveReserve(u32 n) {
        if (capacity < n) {
            CStrId* p = static_cast<CStrId*>(allocator->Allocate((u64)n * sizeof(CStrId), 8, flags));
            if (CStrId* old = data) {
                u64 j = 0;
                for (u32 i = 0; i < count; ++i, ++j, ++old) {
                    CStrId::MoveConstruct(&p[j], *old);
                    old->Reset();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    void Append(const CStrId& id) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        MoveReserve(new_capacity);
        new (&data[count]) CStrId(id);
        ++count;
    }
    void Release() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

static inline const CGameBBPropID& DefId_lae8eb0(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), g_empty_str_id);
    return qid;
}

// A section's property values, and the end of them.
static inline UnkReflValue* Values_lae8eb0(UnkPropertyArrays& properties) {
    return static_cast<UnkReflValue*>(properties.values);
}
static inline UnkReflValue* End_lae8eb0(UnkPropertyArrays& properties) {
    return &Values_lae8eb0(properties)[properties.count];
}

// The value stored under `name` in a section's properties, or the end of them.
static inline UnkReflValue* FindValue_lae8eb0(UnkPropertyArrays& properties, const CStrId& name) {
    for (u64 i = 0; i < properties.count; ++i)
        if (properties.ids[i].data == name.data)
            return &Values_lae8eb0(properties)[i];
    return End_lae8eb0(properties);
}

// Reads the list of ids `def` names in the blackboard section `section` into `out`; false when the section,
// the property or its value is missing.
static inline bool ReadIds_lae8eb0(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def,
                                   CRntVector<CStrId>* out) {
    const CGameBBPropID& name = DefId_lae8eb0(def);
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    if (!s)
        return false;
    UnkPropertyArrays& properties = s->data.properties;
    UnkReflValue* v = FindValue_lae8eb0(properties, name.id);
    if (v == End_lae8eb0(properties))
        return false;
    const CType* type = v->type;
    if (!type)
        return false;
    void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
    if (!p)
        return false;
    UnkTypedRef dst{&g_type_CRntVector_CStrId, out};
    UnkTypedRef src;
    fn_71000a16e0(&src, type, p);
    return fn_710009d7a8(&g_type_CRntVector_CStrId, &dst, &src);
}

// Stores the list of ids `value` points to under `name` in the section `section`, unless the blackboard
// is locked.
static inline void SetIds_lae8eb0(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name,
                                  CRntVector<CStrId>* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = &g_type_CRntVector_CStrId;
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

bool fn_7100ae8eb0(CBlackboard* blackboard) {
    if (fn_7101047208(blackboard, static_cast<const CStrId&>(g_unk_71727c8018)))
        return true;

    UnkAreaList_lae8eb0 areas(0xf);
    bool ok = ReadIds_lae8eb0(blackboard, CStrId("MINIMAP", true), g_unk_71727ca150, &areas);
    if (ok) {
        areas.Append(g_unk_71727c83c0);
        SetIds_lae8eb0(blackboard, CStrId("MINIMAP", true), DefId_lae8eb0(g_unk_71727ca150), &areas);
    }
    areas.Release();
    return ok;
}
