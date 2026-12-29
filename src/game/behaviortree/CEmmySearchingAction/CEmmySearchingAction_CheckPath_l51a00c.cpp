// behaviortree::CEmmySearchingAction's unit (tools/tu_map.py unit 805): looks along the search path it holds and
// replans it from a step where the E.M.M.I. must turn back, picks another way at random or meets a blocked record.
// Returns whether the path still wants extending.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "game/behaviortree/UnkPathStepNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkChild_b257g;
void CollectRecordChildrenAcceptedByFilter(void* self, bool a, u32 b, base::global::CRntVector<void*>* out);
struct UnkEntity_ad0294;
struct UnkEmmyAI_l554f18;
struct UnkStrIdFixedList_l5551c0;
void fn_7100554f18(UnkEmmyAI_l554f18* self, const UnkStrIdFixedList_l5551c0* names, const CVector2D* first,
                   const CVector2D* second);
struct UnkEmmySearchingAction_l51ade4;
void fn_710051ade4(UnkEmmySearchingAction_l51ade4* self, u32 index,
                   const base::global::CRntVector<UnkChild_b257g*>& children, void* target, bool restart);
struct UnkEmmySearchingAction_l51b290;
void fn_710051b290(UnkEmmySearchingAction_l51b290* self, u32 index,
                   const base::global::CRntVector<UnkChild_b257g*>& children, void* target);
struct UnkEmmySearch_l51a00c;
struct UnkEmmySearch_l51b5a8;
// Drops from the children those the search may not pick after the step at `index`.
void fn_710051b5a8(UnkEmmySearch_l51b5a8* self, u32 index, base::global::CRntVector<UnkChild_b257g*>* children);

// A child of a record: an entity with a name.
struct UnkRecordChild_l51a00c {
    void* field_0x0;
    CStrId name;  // 0x8
};

// A record of the search graph: where it is, its name and its children.
struct UnkRecord_l51a00c {
    CVector2D position;
    CStrId name;  // 0x8
    u8 pad_0x10[0x10];
    base::global::CRntVector<UnkRecordChild_l51a00c*> children;  // 0x20
    u8 pad_0x48[0x30];
    bool blocked;  // 0x78
};
static_assert(__builtin_offsetof(UnkRecord_l51a00c, blocked) == 0x78, "layout");

// The children of a record that pass the filter.
struct UnkChildren_l51a00c : base::global::CRntVector<UnkChild_b257g*> {
    UnkChildren_l51a00c() : CRntVector(0xf) {}
    ~UnkChildren_l51a00c() { Free(); }

    void Collect(UnkRecord_l51a00c* record, u32 mode) {
        CollectRecordChildrenAcceptedByFilter(record, false, mode,
                                              reinterpret_cast<base::global::CRntVector<void*>*>(this));
    }
};

// Up to eight string ids inline (packed: the ids start at +4).
struct __attribute__((packed)) UnkNames_l51a00c {
    u32 count;
    u8 storage[8 * sizeof(CStrId)];

    UnkNames_l51a00c() : count(0) {}
    ~UnkNames_l51a00c() {
        for (u64 i = 0; i < count; ++i)
            items()[i].~CStrId();
    }

    CStrId* items() { return reinterpret_cast<CStrId*>(storage); }
    void PushBack(const CStrId& name) {
        new (&items()[count]) CStrId(name);
        ++count;
    }
    bool IsFull() const { return count == 8; }
};

// The tuning of the E.M.M.I.'s searches.
struct UnkEmmyDef_l51a00c {
    u8 pad_0x0[0x158];
    f32 repeat_chance;  // 0x158
    u32 field_0x15c;
    f32 turn_chance;  // 0x160
};

struct UnkEmmyClass_l51a00c {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyClass_l51a00c*)>(vtable[0])(this);
    }
    UnkEmmyDef_l51a00c* vf_0xd8() {
        return reinterpret_cast<UnkEmmyDef_l51a00c* (*)(UnkEmmyClass_l51a00c*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l51a00c {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkEmmyClass_l51a00c* char_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    void* field_0x1610;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l51a00c*)>(vtable[0])(this);
    }
};

// One step of the path: the record it stands on and the step it was reached from.
struct UnkPathStep_l51a00c {
    void** vtable;
    UnkRecord_l51a00c* record;    // 0x8
    UnkPathStep_l51a00c* parent;  // 0x10
    u32 field_0x18;
    u32 field_0x1c;

    UnkHeading2D GetPosition() { return reinterpret_cast<UnkHeading2D (*)(UnkPathStep_l51a00c*)>(vtable[2])(this); }
};

struct UnkPath_l51a00c {
    void* vtable;
    u32 count;                                   // 0x8
    UnkPathStepNode<UnkPathStep_l51a00c>* head;  // 0x10
    UnkPathStepNode<UnkPathStep_l51a00c>* tail;  // 0x18
    base::IAllocator* allocator;                 // 0x20

    // The step at `index`, or null.
    UnkPathStep_l51a00c* At(u32 index) {
        if (index >= count)
            return nullptr;
        UnkPathStepNode<UnkPathStep_l51a00c>** link = &head;
        for (u32 i = 0; i < count; ++i) {
            UnkPathStepNode<UnkPathStep_l51a00c>* node = *link;
            if (i == index)
                return &node->step;
            link = &node->next;
        }
        return nullptr;
    }

    // The last step of a path that has any.
    UnkPathStep_l51a00c* Last() {
        UnkPathStepNode<UnkPathStep_l51a00c>* node = head;
        for (u32 i = 0; i < count - 1; ++i)
            node = node->next;
        return &node->step;
    }

    // Frees every step.
    void Clear() {
        for (UnkPathStepNode<UnkPathStep_l51a00c>* node = head; node;) {
            UnkPathStepNode<UnkPathStep_l51a00c>* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkSearchState_l51a00c {
    bool field_0x0;
    u8 pad_0x1[0xf];
    UnkPath_l51a00c path;  // 0x10
};

struct UnkEmmyActor_l51a00c : UnkActor {
    CVector3D GetPosition() const { return {field_0x44, field_0x54, field_0x64}; }
    CVector3D GetForward() const {
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(field_0x38));
        return {m.m[2], m.m[6], m.m[10]};
    }
};

struct UnkEmmySearch_l51a00c {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51a00c* actor;  // 0x18
    u8 pad_0x20[0x12af0 - 0x20];
    UnkSearchState_l51a00c state;  // 0x12af0
};
static_assert(__builtin_offsetof(UnkEmmySearch_l51a00c, state.path.allocator) == 0x12b20, "layout");

static inline UnkEmmyAI_l51a00c* EmmyAI(UnkEmmySearch_l51a00c* self) {
    UnkEmmyAI_l51a00c* ai = static_cast<UnkEmmyAI_l51a00c*>(self->actor->field_0x240);
    if (!ai)
        return nullptr;
    return fn_710009d50c(ai->vf_0x0(), fn_710053b934()) ? ai : nullptr;
}

static inline UnkHeading2D PathHeading(UnkEmmyAI_l51a00c* ai, const CVector2D& from, const CVector2D& to,
                                       bool arriving) {
    return fn_710055657c(reinterpret_cast<UnkEmmyAI_l51aaec*>(ai), &from, &to, arriving);
}

static inline UnkHeading2D Opposite(const CVector2D& v) { return UnkHeading2D(CVector2D{-v.x, -v.y}); }

static inline f32 RandomBetween(f32 low, f32 high) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (high - low) + low;
}

// Whether some of the children of the step's record pass only the wider filter.
static inline bool HasHiddenChildren(UnkPathStep_l51a00c* step) {
    UnkChildren_l51a00c all;
    all.Collect(step->record, 0);
    UnkChildren_l51a00c open;
    open.Collect(step->record, 2);
    return all.count != open.count;
}

// Whether the path ends at a blocked record.
static inline bool EndsBlocked(UnkPath_l51a00c& path) {
    if (path.count == 0)
        return false;
    UnkPathStep_l51a00c* last = path.Last();
    return last->record->blocked || HasHiddenChildren(last);
}

bool fn_710051a00c(UnkEmmySearch_l51a00c* self) {
    UnkSearchState_l51a00c* state = &self->state;
    UnkEmmyAI_l51a00c* ai = EmmyAI(self);
    if (EndsBlocked(state->path)) {
        if (fn_7100df5740(g_unk_7101d47310)) {
            UnkNames_l51a00c names;
            UnkHeading2D end(CVector2D{0.0f, 0.0f});
            UnkHeading2D player(CVector2D{0.0f, 0.0f});
            void* source = ai->field_0x1610;
            UnkActor* target = fn_7100d7c990(ai->owner);
            if (source && target && state->path.count != 0) {
                UnkPathStep_l51a00c* last = state->path.Last();
                names.PushBack(last->record->name);
                end = UnkHeading2D(last->record->position);
                player = UnkHeading2D(static_cast<UnkEmmyActor_l51a00c*>(target)->GetPosition());
                for (UnkRecordChild_l51a00c* child : last->record->children) {
                    if (fn_7100ad00ac(reinterpret_cast<UnkEntity_ad0294*>(child), 1)) {
                        names.PushBack(child->name);
                        if (names.IsFull())
                            break;
                    }
                }
            }
            fn_7100554f18(reinterpret_cast<UnkEmmyAI_l554f18*>(ai),
                          reinterpret_cast<UnkStrIdFixedList_l5551c0*>(&names), &end, &player);

            UnkPathStep_l51a00c* last = state->path.At(state->path.count - 1);
            UnkHeading2D here(self->actor->GetPosition());
            UnkHeading2D back = Opposite(PathHeading(ai, here, last->GetPosition(), true));
            UnkHeading2D toTarget(static_cast<UnkEmmyActor_l51a00c*>(fn_7100d7c990(self->actor))->GetPosition());
            toTarget.x -= here.x;
            toTarget.y -= here.y;
            if (base::math::Dot(last->GetPosition() - here, toTarget) > 0.0f) {
                UnkChildren_l51a00c children;
                children.Collect(state->path.head->step.record, 0);
                fn_710051ade4(reinterpret_cast<UnkEmmySearchingAction_l51ade4*>(self), 0, children, &back, true);
                return false;
            }
            if (state->path.count == 1) {
                UnkHeading2D from(self->actor->GetPosition());
                if (base::math::Length(state->path.head->step.GetPosition() - from) < 300.0f) {
                    state->path.Clear();
                    return false;
                }
            }
        }
    } else {
        if (ai) {
            UnkEmmyClass_l51a00c* charClass = ai->char_class;
            if (charClass && fn_710009d50c(charClass->vf_0x0(), fn_710051e010())) {
                UnkHeading2D here(self->actor->GetPosition());
                UnkHeading2D target = state->path.head->step.GetPosition();
                if (base::math::LengthSq(here - target) < 2500.0f && state->path.count >= 2)
                    target = state->path.head->next->step.GetPosition();
                UnkHeading2D heading = PathHeading(ai, here, target, true);
                UnkHeading2D facing = state->path.count >= 2
                                          ? PathHeading(ai, state->path.head->step.GetPosition(),
                                                        state->path.head->next->step.GetPosition(), false)
                                          : UnkHeading2D(self->actor->GetForward());

                // The path turns back at once: walk it again from its first step if one of the ways on fits the
                // heading.
                if (base::math::Dot(heading, facing) < 0.0f) {
                    UnkRecord_l51a00c* record = state->path.head->step.record;
                    UnkChildren_l51a00c children;
                    children.Collect(record, 0);
                    f32 best = -1.0f;
                    for (u64 i = 0; i < children.count; ++i) {
                        const CVector2D* child = reinterpret_cast<const CVector2D*>(children.data[i]);
                        UnkHeading2D direction = PathHeading(ai, state->path.head->step.GetPosition(), *child, false);
                        f32 score = base::math::Dot(heading, direction);
                        best = score > best ? score : best;
                    }
                    if (best >= 0.0f) {
                        state->field_0x0 = false;
                        fn_710051b290(reinterpret_cast<UnkEmmySearchingAction_l51b290*>(self), 0, children, &heading);
                        return false;
                    }
                }

                // From the step before the last back: where a step has other ways on, maybe take one of them.
                f32 chance = charClass->vf_0xd8()->turn_chance;
                for (u32 i = state->path.count - 2; i != 0xffffffff; --i) {
                    UnkPathStep_l51a00c* step = state->path.At(i);
                    UnkRecord_l51a00c* record = step->record;
                    UnkChildren_l51a00c children;
                    children.Collect(record, 0);
                    if (children.count >= 3) {
                        fn_710051b5a8(reinterpret_cast<UnkEmmySearch_l51b5a8*>(self), i, &children);
                        if (children.count < 3)
                            return true;
                        state->field_0x0 = RandomBetween(0.0f, 1.0f) < chance;
                        bool extend = false;
                        bool settled = false;
                        if (!state->field_0x0) {
                            UnkHeading2D from =
                                step->parent ? step->parent->GetPosition() : UnkHeading2D(self->actor->GetPosition());
                            UnkHeading2D direction = PathHeading(ai, from, step->GetPosition(), true);
                            fn_710051ade4(reinterpret_cast<UnkEmmySearchingAction_l51ade4*>(self), i, children,
                                          &direction, false);
                            settled = true;
                        } else {
                            chance = charClass->vf_0xd8()->repeat_chance;
                            if (chance == 1.0f) {
                                extend = true;
                                settled = true;
                            }
                        }
                        if (settled)
                            return extend;
                    }
                }
            }
        }
    }
    return true;
}
