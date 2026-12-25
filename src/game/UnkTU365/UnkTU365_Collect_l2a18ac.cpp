// UnkTU365 (navmesh::CNavMeshGenerator): resets the generator's set at +0x310, then hands it every
// tracker of the central units' breakable parts, of the triggers' forbidden-edges actions, and every
// enabled logic shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CLogicShapeComponent.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBreakableTarget.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU365.h"

struct UnkGenerator_l2a18ac;

// What the trackers are handed to: the generator.
struct UnkCollector_l2a18ac {
    UnkGenerator_l2a18ac* generator;
};

struct UnkNavTablesE5a0;
void fn_71002a1bbc(UnkCollector_l2a18ac* self, void* item);
UnkCentralUnitList* fn_7100a5e1c4();

template <class T>
struct UnkArray_l2a18ac {
    T* data;
    u32 count;

    T* begin() const { return data; }
    T* end() const { return data + count; }
};

// A breakable part (0x40 bytes).
struct UnkPart_l2a18ac {
    u8 pad_0x0[0x40];
};

struct UnkPartHolder_l2a18ac {
    u8 pad_0x0[0x10];
    UnkPart_l2a18ac part;  // 0x10
};

// A central unit's object, as far as this function reads it.
struct UnkUnit_l2a18ac {
    u8 pad_0x0[0x5a8];
    UnkPart_l2a18ac part;                             // 0x5a8
    UnkArray_l2a18ac<UnkPart_l2a18ac> parts;          // 0x5e8
    u8 pad_0x5f8[0x18];
    UnkArray_l2a18ac<UnkPartHolder_l2a18ac*> holders;  // 0x610
};
static_assert(__builtin_offsetof(UnkUnit_l2a18ac, holders) == 0x610, "UnkUnit_l2a18ac layout");

struct UnkActionGroup_l2a18ac {
    u8 pad_0x0[0x30];
    UnkArray_l2a18ac<base::reflection::ReflectedObject*> actions;  // 0x30
};

struct UnkTrigger_l2a18ac {
    u8 pad_0x0[0x250];
    UnkArray_l2a18ac<UnkActionGroup_l2a18ac*> groups;  // 0x250
};

struct UnkForbiddenEdges_l2a18ac {
    u8 pad_0x0[0x50];
    UnkPart_l2a18ac part;  // 0x50
};

struct UnkLogicShape_l2a18ac {
    u8 pad_0x0[0x38];
    bool enabled;  // 0x38
};

struct UnkGenerator_l2a18ac {
    u8 pad_0x0[0x310];
    u8 set[1];  // 0x310
};

template <const base::reflection::CClass* (*GetClass)()>
static inline bool IsA(base::reflection::ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

// The link of the part's breakable target, if it has one.
static inline void* Link(UnkPart_l2a18ac* part) {
    UnkBreakableTarget* target = *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(part));
    return target ? target->field_0x10 : nullptr;
}

// The entries of a component list, for a range-based for.
static inline UnkArray_l2a18ac<UnkCentralUnitEntry*>& Entries(UnkCentralUnitList* list) {
    return *reinterpret_cast<UnkArray_l2a18ac<UnkCentralUnitEntry*>*>(list);
}

void fn_71002a18ac(void* self, UnkGenerator_l2a18ac* generator) {
    fn_710027e5a0(reinterpret_cast<UnkNavTablesE5a0*>(generator->set));
    UnkCollector_l2a18ac collector = {generator};

    for (UnkCentralUnitEntry* entry : Entries(fn_7100772c98())) {
        if (!entry || !entry->object)
            continue;
        UnkUnit_l2a18ac* unit = reinterpret_cast<UnkUnit_l2a18ac*>(entry->object);
        if (void* link = Link(&unit->part))
            fn_71002a1bbc(&collector, fn_710028aca8(link));
        for (UnkPart_l2a18ac& part : unit->parts) {
            if (void* link = Link(&part))
                fn_71002a1bbc(&collector, fn_710028aca8(link));
        }
        for (UnkPartHolder_l2a18ac* const& holder : unit->holders) {
            if (Link(&holder->part))
                fn_71002a1bbc(&collector, fn_710028aca8(Link(&holder->part)));
        }
    }

    for (UnkCentralUnitEntry* entry : Entries(fn_7100a5e1c4())) {
        if (!entry || !entry->object)
            continue;
        base::reflection::ReflectedObject* object = entry->object;
        if (!IsA<fn_7100a5bab0>(object))
            continue;
        UnkTrigger_l2a18ac* trigger = reinterpret_cast<UnkTrigger_l2a18ac*>(object);
        for (UnkActionGroup_l2a18ac* group : trigger->groups) {
            for (base::reflection::ReflectedObject* action : group->actions) {
                if (!action || !IsA<fn_7100a4eabc>(action))
                    continue;
                if (void* link = Link(&reinterpret_cast<UnkForbiddenEdges_l2a18ac*>(action)->part))
                    fn_71002a1bbc(&collector, fn_710028aca8(link));
            }
        }
    }

    for (UnkCentralUnitEntry* entry : Entries(fn_7100914230())) {
        base::reflection::ReflectedObject* object = entry ? entry->object : nullptr;
        UnkLogicShape_l2a18ac* shape = object && IsA<fn_7100912a38>(object) ? reinterpret_cast<UnkLogicShape_l2a18ac*>(object) : nullptr;
        if (shape->enabled)
            fn_71002a1bbc(&collector, shape);
    }
}
