// Unit 2566 (minimap manager): places the icons of the records at +0xd643f0: refreshes each one, shows its
// label and its two icons, pins the first icon to the view's edge when the record is out of sight, and draws the
// three now or, for a held-back kind of icon, hands them to the second pass.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "types.h"

void fn_7100e8bd74(UnkMinimapPlace* place, const UnkMinimapRect* view, UnkMinimapNodeItem* arrow);

inline bool Overlaps(const UnkMinimapRect& view, const UnkMinimapRect& box) {
    return box.max_x >= view.min_x && box.min_x <= view.max_x && box.max_y >= view.min_y && box.min_y <= view.max_y;
}

inline bool CentreInside(const UnkMinimapRect& view, const UnkMinimapRect& box) {
    const f32 x = (box.max_x + box.min_x) * 0.5f;
    const f32 y = (box.min_y + box.max_y) * 0.5f;
    return x >= view.min_x && x <= view.max_x && y >= view.min_y && y <= view.max_y;
}

void fn_7100ea03d0(UnkMinimapManager_e9336c* self) {
    for (UnkMinimapPlace& place : self->places) {
        const bool visible = Overlaps(self->view, place.box);
        const bool centered = CentreInside(self->view, place.box);
        fn_7100ea09a0(self, &place, 0);

        UnkMinimapIconNode* icons = FindOrAddNode(&self->records, &place.icon_id);
        UnkMinimapNodeItem* icon = icons->Item(0);
        UnkMinimapNodeItem* label = icons->Item(2);
        UnkMinimapNodeItem* arrow = FindOrAddNode(&self->records, &place.arrow_id)->Item(0);

        const bool out_of_sight = !centered && !fn_710002fb70(self->timer);
        if (out_of_sight)
            fn_7100e8bd74(&place, &self->view, arrow);
        fn_7100eb7700(arrow, out_of_sight, true, false);
        fn_7100eb7700(icon, visible, true, false);
        fn_7100eb7700(label, visible, true, false);

        if (ContainsKind(self->held_kinds, icon->icon->kind)) {
            self->pass_items[1].PushBack(arrow);
            self->pass_items[1].PushBack(label);
            self->pass_items[1].PushBack(icon);
        } else {
            DrawNodeItem(self, arrow);
            DrawNodeItem(self, label);
            DrawNodeItem(self, icon);
        }
    }
}
