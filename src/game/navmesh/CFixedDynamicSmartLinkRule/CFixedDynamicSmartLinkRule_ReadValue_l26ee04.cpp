// navmesh::CFixedDynamicSmartLinkRule's unit (tools/tu_map.py unit 354): reads one value of the rule's
// tree from a file (a direction by name, flags, a comparison, a cell kind, the side its normal points
// to) into the rule's root or as a new child of `parent`, then its children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "UnkNavRuleValues_A1_b75.h"
#include "base/global/CRntFile.h"
#include "base/math/CVector.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::math::CVector2D;

// The rule as this function sees it: the root value of its tree at +0x20.
struct UnkSmartLinkRuleTree_l26ee04 {
    u8 pad_0x0[0x20];
    UnkNavRuleValue_A1_b75 root;  // 0x20
};

struct UnkSmartLinkRuleData_ovb0112;
s32 fn_710026f548(const char* name);

// The twelve diagonal directions, from 27 degrees round to 333 (set by the unit's initialiser).
extern CVector2D g_unk_71726a4368[12] __attribute__((visibility("hidden")));

// A value of the tree as it is read: the direction and the normal, no children yet, then the 0x15-byte block.
struct UnkReadValue_l26ee04 {
    CVector2D direction;               // 0x0
    CVector2D normal;                  // 0x8
    UnkNavRuleValues_A1_b75 children;  // 0x10
    bool field_0x38;
    u32 field_0x3c;
    s32 kind;        // 0x40
    u32 comparison;  // 0x44
    u32 field_0x48;
    bool field_0x4c;

    UnkReadValue_l26ee04(const CVector2D& direction, const CVector2D& normal, bool field_0x38, u32 field_0x3c,
                         s32 kind, u32 comparison, u32 field_0x48, bool field_0x4c)
        : direction(direction), normal(normal), field_0x38(field_0x38), field_0x3c(field_0x3c), kind(kind),
          comparison(comparison), field_0x48(field_0x48), field_0x4c(field_0x4c) {}
    ~UnkReadValue_l26ee04() { fn_710026ead0(this); }

    const UnkNavRuleValue_A1_b75& AsValue() const { return *reinterpret_cast<const UnkNavRuleValue_A1_b75*>(this); }
};
static_assert(sizeof(UnkReadValue_l26ee04) == 0x50, "UnkReadValue_l26ee04 layout");

// The array as base::global::CRntVector's own functions see it: the same members under their names there.
struct UnkVectorView_l26ee04 {
    UnkNavRuleValue_A1_b75* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
};

// The element at `index`; an array that grows on access first grows to cover an index past its end.
static inline UnkNavRuleValue_A1_b75& At_l26ee04(UnkVectorView_l26ee04* array, u32 index) {
    if (array->grow_on_access && array->count <= index)
        navmesh::Grow_A1_b75(reinterpret_cast<UnkNavRuleValues_A1_b75*>(array), index);
    return array->data[index];
}

static inline UnkNavRuleValue_A1_b75& Back_l26ee04(UnkVectorView_l26ee04* array) {
    return At_l26ee04(array, array->count - 1);
}

// CLEANUP(steering): fixed-store: the value's copy moves its last bytes as one block
void fn_710026ee04(UnkSmartLinkRuleData_ovb0112* rule, base::global::CRntFile* file, void* parent_value) {
    auto* self = reinterpret_cast<UnkSmartLinkRuleTree_l26ee04*>(rule);
    auto* parent = static_cast<UnkNavRuleValue_A1_b75*>(parent_value);
    const char* direction_name;
    u32 field_0x4;
    bool field_0x0;
    const char* comparison_name;
    const char* kind_name;
    u32 field_0x10;
    bool field_0x14;
    CRntFile_ReadCString(file, &direction_name);
    CRntFile_Read(file, &field_0x0, 1, 1);
    CRntFile_Read(file, &field_0x4, 4, 1);
    CRntFile_ReadCString(file, &comparison_name);
    CRntFile_ReadCString(file, &kind_name);
    CRntFile_Read(file, &field_0x10, 4, 1);
    CRntFile_Read(file, &field_0x14, 1, 1);

    u32 comparison;
    if (strcmp(comparison_name, "None") == 0)
        comparison = 0;
    else if (strcmp(comparison_name, "Min") == 0)
        comparison = 1;
    else if (strcmp(comparison_name, "Equals") == 0)
        comparison = 2;
    else
        comparison = 3;

    s32 kind = fn_710026f548(kind_name);

    CVector2D direction;
    if (strcmp(direction_name, "UP") == 0) {
        direction = CVector2D{0.0f, 1.0f};
    } else if (strcmp(direction_name, "DOWN") == 0) {
        direction = CVector2D{0.0f, -1.0f};
    } else if (strcmp(direction_name, "LEFT") == 0) {
        direction = CVector2D{-1.0f, 0.0f};
    } else if (strcmp(direction_name, "RIGHT") == 0) {
        direction = CVector2D{1.0f, 0.0f};
    } else if (strcmp(direction_name, "RIGHT_UP_27") == 0) {
        direction = g_unk_71726a4368[0];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "RIGHT_UP_45") == 0) {
        direction = g_unk_71726a4368[1];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "RIGHT_UP_63") == 0) {
        direction = g_unk_71726a4368[2];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_UP_117") == 0) {
        direction = g_unk_71726a4368[3];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_UP_135") == 0) {
        direction = g_unk_71726a4368[4];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_UP_153") == 0) {
        direction = g_unk_71726a4368[5];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_DOWN_207") == 0) {
        direction = g_unk_71726a4368[6];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_DOWN_225") == 0) {
        direction = g_unk_71726a4368[7];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "LEFT_DOWN_243") == 0) {
        direction = g_unk_71726a4368[8];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "RIGHT_DOWN_297") == 0) {
        direction = g_unk_71726a4368[9];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "RIGHT_DOWN_315") == 0) {
        direction = g_unk_71726a4368[10];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else if (strcmp(direction_name, "RIGHT_DOWN_333") == 0) {
        direction = g_unk_71726a4368[11];
        if (kind != 1 && kind != 5)
            kind = 1;
    } else {
        direction = CVector2D{0.0f, 0.0f};
    }

    CVector2D normal = {0.0f, 0.0f};
    if (kind != 2) {
        const char* side;
        CRntFile_ReadCString(file, &side);
        if (strcmp(side, "LEFT") == 0)
            normal = CVector2D{-direction.y, direction.x};
        else if (strcmp(side, "RIGHT") == 0)
            normal = CVector2D{direction.y, -direction.x};
    }

    UnkReadValue_l26ee04 value(direction, normal, field_0x0, field_0x4, kind, comparison, field_0x10, field_0x14);
    UnkNavRuleValue_A1_b75* current;
    if (parent) {
        // The append looks its new element up too, and no one uses that result.
        parent->children.PushBackCopy(value.AsValue());
        At_l26ee04(reinterpret_cast<UnkVectorView_l26ee04*>(&parent->children), parent->children.count - 1);
        current = &Back_l26ee04(reinterpret_cast<UnkVectorView_l26ee04*>(&parent->children));
    } else {
        self->root = value.AsValue();
        current = &self->root;
    }

    s32 child_count = 0;
    CRntFile_Read(file, &child_count, 4, 1);
    for (s32 i = 0; i < child_count; ++i)
        fn_710026ee04(rule, file, current);
}
