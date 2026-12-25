// CLogicDroppedItemManager unit: per-frame update of one dropped item (collection timers, pull towards the player).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CDroppableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkDropItem_le2c5b0;
struct UnkDropManager_le2c5b0;
struct UnkDropTunables_le2c5b0 {
    u8 pad_0x00[0x24];
    f32 field_0x24;
    f32 field_0x28;
    u8 pad_0x2c[0x40 - 0x2c];
    f32 nearDistance;
    u8 pad_0x44[0x6c - 0x44];
    f32 field_0x6c;
    u8 pad_0x70[0x79 - 0x70];
    bool active;
};
extern UnkDropTunables_le2c5b0 g_tunable_droppable_billboard;
extern const u64 g_unk_710164be20;

struct UnkDropItem_le2c5b0 {
    u8 pad_0x00[0x34];
    bool flying;
    f32 dir[3];
    f32 field_0x44;
    f32 baseSpeed;
    f32 time;
    f32 lifeTime;
    f32 fadeTime;
    void* field_0x58;
    bool field_0x60;
    u8 pad_0x61[3];
    f32 speed;
    f32 vel[3];
    bool flipped;
    u8 pad_0x75[7];
    f32 pos[3];
    f32 center[3];
    f32 field_0x88[3];
    bool field_0x94;
    u8 pad_0x95[3];
    f32 field_0x98;
    bool field_0x9c;
    u8 pad_0x9d[3];
    f32 field_0xa0;
    f32 field_0xa4;
    bool field_0xa8;
    bool field_0xa9;
};

struct UnkDropPlayerTarget {
    u8 pad_0x00[0x170];
    f32 field_0x170;
    f32 field_0x174;
    u8 pad_0x178[4];
    f32 field_0x17c;
    bool field_0x180;
};

struct UnkDropPlayerState {
    u8 pad_0x00[0x70];
    s32 mode;
};

struct UnkDropPlayer {
    u8 pad_0x00[0x1b8];
    UnkDropPlayerState* state;
};

bool fn_710117364c(void* target, const u64* id, f32* out);
void fn_7100f0623c(UnkDropItem_le2c5b0* d, f32 v);
void fn_7100f06034(UnkDropItem_le2c5b0* d, const f32* pos);
void fn_7100f05fb4(UnkDropItem_le2c5b0* d, bool flag);
void fn_7100f06274(UnkDropItem_le2c5b0* d);
void fn_7100f061a8(UnkDropItem_le2c5b0* d, f32 alpha);
void fn_7100f05f5c(UnkDropItem_le2c5b0* d, bool flag);
void fn_7100e2d67c(UnkDropManager_le2c5b0* self, UnkDropItem_le2c5b0* d);
void fn_7100e2d80c(UnkDropManager_le2c5b0* self, UnkDropItem_le2c5b0* d, void* player, bool flag);
bool fn_7100e2d93c(UnkDropItem_le2c5b0* d, const f32* a, const f32* b);
bool fn_7100f060f0(UnkDropItem_le2c5b0* d);

struct UnkDropManager_le2c5b0 {
    bool running;
};

void fn_7100e2c5b0(UnkDropManager_le2c5b0* self, UnkDropItem_le2c5b0* d, f32 dt) {
    UnkDropPlayer* player = reinterpret_cast<UnkDropPlayer*>(fn_7100dec788(g_unk_7101d47310));
    f32 playerPos[3] = {0.0f, 0.0f, 0.0f};
    fn_7100f0623c(d, !(d->field_0xa4 + dt * 10.0f >= 1.0f) ? d->field_0xa4 + dt * 10.0f : 1.0f);
    if (self->running) {
        d->time += dt;
    }
    if (d->lifeTime > 0.0f && d->time > d->lifeTime) {
        fn_7100e2d67c(self, d);
        return;
    }
    if (d->fadeTime > 0.0f && d->time > d->fadeTime && d->field_0x58 != nullptr && !d->field_0x60) {
        fn_7100f06274(d);
        fn_7100f05fb4(d, true);
    }
    if (g_tunable_droppable_billboard.active) {
        if (player == nullptr || player->state->mode == 2) {
            return;
        }
    } else if (player == nullptr || d->field_0x60) {
        return;
    }
    d->pos[0] = playerPos[0];
    d->pos[1] = playerPos[1];
    d->pos[2] = playerPos[2];
    fn_7100f061a8(d, 1.0f);
    fn_7100e2d80c(self, d, player, true);
}
