// Unit 2566 (minimap manager): the manager's frame step: works out the map's opacity, steps the icons, moves the
// map to a requested icon, redraws it while it shows, keeps where the map menu left it and tells the menu when
// the highlight changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapMenuController.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU39.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMinimapManager_e903ec;
struct UnkMinimapManager_le90540;
struct UnkMinimapManager_le907e4;
struct UnkMinimapManager_le93848;
struct UnkMinimapScene_le90c28;
struct UnkMinimapOwner_u;
struct UnkMinimapTunable_b0200;

void fn_7100b3d140(void* self, bool first);
void fn_7100b414e8(UnkMapMenuController* self);
void fn_7100e8f9c0(UnkMinimapSetter_b0200* self, bool flag);
void fn_7100e903ec(UnkMinimapManager_e903ec* self, f32 dt);
void fn_7100e90540(UnkMinimapManager_le90540* self, f32 dt);
void fn_7100e906bc(UnkMmOwner_b0199* self);
void fn_7100e907e4(UnkMinimapManager_le907e4* self, f32 dt);
void fn_7100e90c28(UnkMinimapScene_le90c28* self);
void fn_7100e911c8(UnkMmOwner_b0199* self);
void fn_7100e9128c(UnkMinimapTunable_b0200* self);
struct UnkMinimapOwner_le91414;  // the manager, as UnkTU2566_LoadTiles_le91414.cpp spells it
void fn_7100e91414(UnkMinimapOwner_le91414* self);
void fn_7100e91d68(UnkMinimapOwner* self);
struct UnkMinimapManager_le91f18;
void fn_7100e91f18(UnkMinimapManager_le91f18* self);
void fn_7100e931b0(UnkMinimapOwner_u* self);
void fn_7100e9336c(UnkMinimapManager_e9336c* self);
void fn_7100e93848(UnkMinimapManager_le93848* self);
void fn_7100e93e04(UnkMinimapOwner* self);

// Moves the map so that `place` is in its middle.
static inline void MoveMapTo(UnkMinimapManager_e9336c* self, const CVector2D& place) {
    CVector2D eye_place;
    {
        base::math::Vector3 eye = fn_7100206154(reinterpret_cast<UnkXformNode*>(self->camera->field_0x20));
        fn_710007b430(&eye_place, reinterpret_cast<const CVector3D*>(&eye));
    }
    const f32 dx = eye_place.x - self->offset.x;
    const f32 dy = eye_place.y - self->offset.y;
    {
        const CVector2D target = {place.x - dx, place.y - dy};
        fn_7100e9405c(reinterpret_cast<UnkMinimapOwner_le9405c*>(self),&target);
    }
    fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(self));
    UnkMinimapRect rect = fn_7100e948b4(reinterpret_cast<UnkMinimapOwner*>(self), fn_710002fb70(self->timer));
    self->view = rect;
}

void fn_7100e8fe8c(UnkMinimapManager_e9336c* self, f32 dt) {
    const bool is_closing = fn_710002fb70(self->closing_timer);
    const bool paused = fn_7101196fd8(g_unk_7101d47330);
    fn_7100e903ec(reinterpret_cast<UnkMinimapManager_e903ec*>(self), dt);

    f32 opacity;
    if ((!fn_710002fb70(self->timer) && fn_710002fb70(self->closing_timer)) ||
        (self->menu && self->menu->target && fn_7100b41e5c(self->menu->target))) {
        opacity = 0.0f;
    } else {
        opacity = self->opacity;
        if (self->fades && !fn_710002fb70(self->timer))
            opacity *= self->fade;
    }
    opacity *= fn_71000763c0(dt, &self->fade_curve);
    fn_710019c564(self->viewport->view->color_target, 1.0f, 1.0f, 1.0f, opacity);
    fn_7100e90540(reinterpret_cast<UnkMinimapManager_le90540*>(self), dt);

    const bool visible = !(is_closing | paused) & (opacity > 0.0f);
    const bool redraw = fn_710002fb70(self->timer) | self->redraw | visible;
    self->redraw = false;
    fn_7100e8f9c0(reinterpret_cast<UnkMinimapSetter_b0200*>(self), redraw);
    fn_7100e906bc(reinterpret_cast<UnkMmOwner_b0199*>(self));
    fn_7100e907e4(reinterpret_cast<UnkMinimapManager_le907e4*>(self), dt);
    if (self->scenario.data == &g_string_pool->empty || !self->map || fn_7100df2568(g_unk_7101d47310) ||
        fn_7101196fd8(g_unk_7101d47330))
        return;

    if (self->reload) {
        fn_7100e90c28(reinterpret_cast<UnkMinimapScene_le90c28*>(self));
        self->reload = false;
    }
    fn_7100e90e6c(reinterpret_cast<UnkMinimapOwner*>(self));

    if (self->focus.data != &g_string_pool->empty) {
        if (UnkMinimapNodeItem* item = FindItem(&self->records, &self->focus, self->focus_index)) {
            const CVector2D sum = {item->box.min_x + item->box.max_x, item->box.min_y + item->box.max_y};
            MoveMapTo(self, CVector2D{sum.x * 0.5f, sum.y * 0.5f});
        }
        self->focus.Reset();
        self->focus_index = 0;
    }

    bool inside = false;
    if (self->state == 1 && self->scenario == *fn_7100de9bf8(g_unk_7101d47310)) {
        fn_7100e911c8(reinterpret_cast<UnkMmOwner_b0199*>(self));
        fn_7100e9128c(reinterpret_cast<UnkMinimapTunable_b0200*>(self));
        if (self->area_changed) {
            fn_7100e91414(reinterpret_cast<UnkMinimapOwner_le91414*>(self));
            self->area_changed = false;
        }
        inside = true;
    }
    if (redraw) {
        fn_7100e91a28(reinterpret_cast<UnkMinimapTunable_le91a28*>(self), inside);
        fn_7100e91d68(reinterpret_cast<UnkMinimapOwner*>(self));
        fn_7100e91f18(reinterpret_cast<UnkMinimapManager_le91f18*>(self));
        fn_7100e931b0(reinterpret_cast<UnkMinimapOwner_u*>(self));
        fn_7100e9336c(self);
        fn_7100e93848(reinterpret_cast<UnkMinimapManager_le93848*>(self));
        fn_7100e93e04(reinterpret_cast<UnkMinimapOwner*>(self));
    }

    if (fn_710002fb70(self->timer)) {
        self->menu_offset.x = self->offset.x;
        self->menu_offset.y = self->offset.y;
        self->menu_zoom = self->zoom;
        self->menu_scenario = self->scenario;
    } else if (!fn_7100decc5c(g_unk_7101d47310)) {
        self->menu_offset.x = g_unk_7101647780.x;
        self->menu_offset.y = g_unk_7101647780.y;
        self->menu_scenario.Reset();
    }

    if (self->shown_highlight != self->highlight) {
        fn_7100b3d140(self->menu ? self->menu->target : nullptr, self->highlight);
        self->shown_highlight = self->highlight;
    }
    if (self->menu && self->menu->target)
        fn_7100b414e8(self->menu->target);
}
