// Unit 2566 (minimap manager): for every id with a pair of icons of which one faces the other way, draws a box to
// one side of the pair and marks the same box, moved further out, on the map's grid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkMinimapDraw.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkRect_ovb0203;

void fn_7100e79654(void* target, const UnkRect_ovb0203* rect, u32 mode, u32 flags, void* extra);
bool fn_7100eb7edc(char* p0);
bool IsMinimapItemDrawable(const UnkMinimapItem* item);

static inline bool IsValid(const UnkMinimapRect& box) {
    return box.max_x >= box.min_x && box.max_y >= box.min_y;
}

static inline bool Faces(UnkMinimapNodeItem* item) { return fn_7100eb7edc(reinterpret_cast<char*>(item)); }

static inline bool IsDrawable(const UnkMinimapNodeItem* item) {
    return IsMinimapItemDrawable(reinterpret_cast<const UnkMinimapItem*>(item));
}

inline UnkMinimapVec2 operator+(const UnkMinimapVec2& a, const UnkMinimapVec2& b) {
    return UnkMinimapVec2(a.x + b.x, a.y + b.y);
}

inline UnkMinimapRect Moved(const UnkMinimapRect& box, const UnkMinimapVec2& by) {
    return UnkMinimapRect(by.x + box.min_x, box.min_y + by.y, by.x + box.max_x, box.max_y + by.y);
}

// The node of an id that is known to have one.
inline UnkMinimapIconNode* NodeOf(UnkMinimapManager_e9336c* self, const CStrId& id) {
    UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(id.data);
    u32 hash = object->hash_a ^ object->hash_b;
    u32 bucket = hash % self->records.capacity;
    UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
        fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(&self->records.data), bucket));
    UnkKeyObject_b0200* key = reinterpret_cast<UnkKeyObject_b0200*>(id.data);
    if (node->key != key) {
        do {
            node = node->next;
        } while (node->key != key);
    }
    return node;
}

void fn_7100ea4ee0(UnkMinimapOwner* owner) {
    UnkMinimapManager_e9336c* self = reinterpret_cast<UnkMinimapManager_e9336c*>(owner);
    for (const CStrId& id : self->node_ids) {
        UnkMinimapIconNode* node = NodeOf(self, id);
        UnkMinimapNodeItem* second = node->Item(1);
        UnkMinimapNodeItem* first = node->items();
        if (!IsValid(first->box) || !IsValid(second->box))
            continue;
        const bool first_faces = Faces(first);
        const bool second_faces = Faces(second);
        const bool drawable = IsDrawable(first) || IsDrawable(second);
        const bool shown = (first->icon && first_faces) || (second->icon && second_faces);
        if (!shown || first_faces == second_faces || !drawable)
            continue;

        const UnkMinimapVec2 center = first->center + UnkMinimapVec2(first_faces ? 50.0f : -50.0f, 0.0f);
        const UnkMinimapRect box(center.x + -50.0f, center.y, center.x + 50.0f, center.y + 300.0f);
        UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
        fn_7100eb8cf0(&lists[0], &lists[3], &lists[1], &box, UnkMinimapColor(), true, 500.0f);
        const UnkMinimapRect grid_box = Moved(box, UnkMinimapVec2(first_faces ? -100.0f : 100.0f, 0.0f));
        fn_7100e79654(self->field_0x118, reinterpret_cast<const UnkRect_ovb0203*>(&grid_box), 4, 0, nullptr);
    }
}
