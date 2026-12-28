// CBlackboard (unit 2653): the destructor. The sections are cleared, each group of the map at 0x30 is
// deleted, the map is emptied, then the strings, the map and the section arrays are destroyed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;

template <class Value>
struct UnkIdTable;
struct UnkReleasedStrId;

// The blackboard's vtable (the vtable pointer is its address + 0x10).
extern char g_unk_7101cac7c8[];

void fn_71000d99d0(UnkIdTable<UnkReleasedStrId>* self);
void fn_7101046d58(UnkKeyedStrIds* self);

// The ids a group takes sections under: cleared by fn_71000d99d0, then both arrays are freed.
struct UnkGroupNames_l046ac0 : base::global::CRntSmallDictionary<CStrId, CStrId> {
    ~UnkGroupNames_l046ac0() {
        fn_71000d99d0(reinterpret_cast<UnkIdTable<UnkReleasedStrId>*>(this));
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

struct UnkGroupSections_l046ac0 {
    UnkKeyedStrIds table;

    ~UnkGroupSections_l046ac0() { fn_7101046d58(&table); }
};

// A named group of sections (UnkSectionGroup_b0026 of CBlackboard_Sections_ovb0026.cpp, with what its
// destructor does).
struct UnkSectionGroup_l046ac0 {
    CBlackboard* owner;
    CStrId name;
    UnkGroupNames_l046ac0 names;        // 0x10
    UnkGroupSections_l046ac0 sections;  // 0x38
    bool field_0x60;
};

using UnkGroupMap_l046ac0 = base::global::CRntDictionary<CStrId, UnkSectionGroup_l046ac0*>;

struct UnkBlackboardLayout_l046ac0 {
    char* vtable;
    UnkKeyedStrIds sections;
    UnkGroupMap_l046ac0 groups;           // 0x30
    UnkSectionGroup_l046ac0* field_0x78;
    base::global::CRntString field_0x80;
    base::global::CRntString field_0xb0;
};
static_assert(__builtin_offsetof(UnkBlackboardLayout_l046ac0, groups) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkBlackboardLayout_l046ac0, field_0xb0) == 0xb0, "layout");

void fn_7101046c68(UnkGroupMap_l046ac0* map);

void fn_7101046ac0(CBlackboard* blackboard) {
    auto* self = reinterpret_cast<UnkBlackboardLayout_l046ac0*>(blackboard);
    self->vtable = g_unk_7101cac7c8 + 0x10;
    fn_7101047ea8(self);
    UnkGroupMap_l046ac0::TNode* node = self->groups.first;
    while (node) {
        if (node->value) {
            delete node->value;
            node->value = nullptr;
        }
        node = node->next;
    }
    UnkGroupMap_l046ac0& groups = self->groups;
    if (groups.count) {
        UnkGroupMap_l046ac0::TNode* node = groups.first;
        while (node) {
            UnkGroupMap_l046ac0::TNode* next = node->next;
            node->key.Reset();
            groups.allocator->Free(node);
            node = next;
        }
        memset(groups.buckets.data, 0, groups.buckets.capacity * u64(8));
        groups.count = 0;
        groups.last = nullptr;
        groups.first = nullptr;
    }
    self->field_0x78 = nullptr;
    CRntString_Destroy(&self->field_0xb0);
    CRntString_Destroy(&self->field_0x80);
    fn_7101046c68(&self->groups);
    fn_7101046d58(&self->sections);
}
