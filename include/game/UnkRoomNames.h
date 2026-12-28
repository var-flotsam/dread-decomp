#pragma once

// The lists of room names the heat and freeze rooms keep in the current scenario's blackboard section
// (HEAT_ROOMS, FREEZE_ROOMS): the list itself, its qualified id and its store.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTypedValue.h"
#include "types.h"

// The room names, freed on destruction.
struct UnkRoomNames : base::global::CRntVector<base::global::CStrId> {
    using CStrId = base::global::CStrId;

    UnkRoomNames() : CRntVector(0xf) {}
    ~UnkRoomNames() {
        if (data) {
            for (u64 i = 0; i < count; ++i)
                data[i].Reset();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    // The entry holding `name`, or the end.
    CStrId* Find(const CStrId& name) {
        for (u32 i = 0; i < count; ++i)
            if (data[i] == name)
                return &data[i];
        return end();
    }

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

    void Append(const CStrId& name) {
        u32 new_capacity = capacity;
        u32 n = count;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        MoveReserve(new_capacity);
        new (&data[count]) CStrId(name);
        ++count;
    }

    inline void Erase(u32 index) {
        if (index < count) {
            data[index].Reset();
            for (u32 i = index; i < count - 1; ++i) {
                CStrId::MoveConstruct(data + i, *(data + i + 1));
                (data + i + 1)->Reset();
            }
            count = count - 1;
        }
    }

    void Remove(const CStrId& name) {
        for (u32 i = 0; i < count; ++i) {
            if (data[i] == name) {
                Erase(i);
                return;
            }
        }
    }
};

struct UnkRoomNamesTag;
template <>
struct base::reflection::UnkFieldTraits<UnkRoomNamesTag> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};

// The entity a room component belongs to.
struct UnkRoomEntity {
    u8 pad_0x0[0x30];
    base::global::CStrId name;  // 0x30
    u8 pad_0x38[0x1b4 - 0x38];
    bool field_0x1b4;
};

// The game manager's flag at +0x2441 (which of a room's two parameter sets applies).
struct UnkRoomGameManagerView {
    u8 pad_0x0[0x2441];
    bool field_0x2441;
};

// A list's qualified id, built on first use.
static inline const CGameBBPropID& RoomNamesId(UnkPropertyEx<>& def) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    return qid;
}

// Stores a list in the scenario's section, unless the blackboard is locked.
static inline void StoreRoomNames(CBlackboard* blackboard, const base::global::CStrId& scenario,
                                  UnkPropertyEx<>& def, UnkRoomNames* rooms) {
    const CGameBBPropID& name = RoomNamesId(def);
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue value;
            value.type = &g_type_CRntVector_CStrId;
            value.value = rooms;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &value);
        }
    }
}
