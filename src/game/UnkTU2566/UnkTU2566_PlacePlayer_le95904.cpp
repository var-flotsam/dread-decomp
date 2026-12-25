// Unit 2566 (minimap manager): keeps the player's icons at the camera's place: moves them there, gives the two
// their pictures and boxes, hands both to the second pass and records the place in the scenario's visit history.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71727c8038;

void fn_7100e95904(UnkMinimapManager_e9336c* self) {
    const CStrId& player = GameManagerIdTable().field_0x1f00;
    UnkMinimapIconNode* node = FindOrAddNode(&self->records, &player);

    base::math::CVector2D camera;
    fn_710007b430(&camera, reinterpret_cast<const base::math::CVector3D*>(&self->camera_pos));
    node->MoveAll(UnkMinimapVec2(camera.x, camera.y - 110.0f));

    UnkMinimapNodeItem* icon = node->Item(0);
    icon->icon = self->data->icons.FindOrNull(g_unk_71727c8030);
    icon->BoxAroundCenter();
    fn_7100eb7700(icon, true, true, false);

    UnkMinimapNodeItem* ring = node->Item(2);
    ring->icon = self->data->icons.FindOrNull(g_unk_71727c8038);
    ring->box = icon->box;
    fn_7100eb7700(ring, fn_710002fb70(self->timer), true, false);
    fn_7100eb7ff0(ring, 2, true, false);

    self->pass_items[1].PushBack(ring);
    self->pass_items[1].PushBack(icon);
    self->history.Find(self->scenario)->Add(UnkMinimapVisit(g_unk_71727c8030, icon->center));
}
