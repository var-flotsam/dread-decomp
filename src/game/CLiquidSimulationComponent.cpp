// CLiquidSimulationComponent's unit (its reflection is src/reflection/CLiquidSimulationComponent.cpp):
// a liquid surface simulated as a row of column heights, stepped at a fixed 1/60 s while its owner
// is in the camera's view.
// Holds fn_7100905e9c (the update).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <stdlib.h>

#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/UnkCameraViewBox.h"
#include "game/UnkGameManager.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

// The component's placement as the liquid uses it: its size and its position.
struct UnkLiquidVolume : ReflectedObject {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual base::math::Vector3 GetSize();      // vf_0x178
    virtual base::math::Vector3 GetPosition();  // vf_0x180
};

struct CLiquidSimulationComponent {
    u8 unk_0x0[0x30];
    void* owner;  // 0x30
    u8 unk_0x38[0x854 - 0x38];
    f32 heights[0x200];  // 0x854
    u32 columnCount;     // 0x1054
    u8 unk_0x1058[4];
    f32 amplitude;  // 0x105c
    f32 time;       // 0x1060
};

// One fixed simulation step.
void fn_7100906110(CLiquidSimulationComponent* self, f32 dt);

static inline f32 Random01() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

// Adds half the disturbance to the column at `where` (0 to 1), and 0.3 of it to that column and the one before it.
static inline void Disturb(CLiquidSimulationComponent* self, f32 where, f32 disturbance) {
    if (self->columnCount != 0) {
        if (where >= 0.0f && where <= 1.0f) {
            u32 column = (u32)((f32)(self->columnCount - 1) * where);
            self->heights[column] += disturbance * 0.5f;
            for (s32 i = (s32)(column - 1); i < (s32)(column + 1); ++i) {
                if (i < 0 || i > (s32)(self->columnCount - 1))
                    continue;
                self->heights[i] += disturbance * 0.3f;
            }
        }
    }
}

// Unless the owner is out of view, disturbs a random column (and the one before it) and runs as
// many 1/60 s steps as the accumulated time holds; false when there is no view or it has no bounds.
bool fn_7100905e9c(CLiquidSimulationComponent* self, f32 dt) {
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    UnkCameraViewBox view;
    view.minX = FLT_MAX;
    view.minY = FLT_MAX;
    view.maxX = -FLT_MAX;
    view.maxY = -FLT_MAX;
    if (!camera || !fn_71010e53dc(camera, &view))
        return false;
    if (UnkLiquidVolume* volume = static_cast<UnkLiquidVolume*>(fn_7100899610(self->owner))) {
        CVector2D size = {volume->GetSize().x, volume->GetSize().y};
        CVector2D pos = {volume->GetPosition().x, volume->GetPosition().y};
        if (!((pos.y - size.y * 0.5f <= view.maxY) & (size.x * 0.5f + pos.x >= view.minX) &
              (pos.x - size.x * 0.5f <= view.maxX) & (size.y * 0.5f + pos.y >= view.minY)))
            return false;
    }
    Disturb(self, Random01(), self->amplitude * 0.5f);
    self->time += dt;
    while (self->time > 0.016f) {
        fn_7100906110(self, 0.016f);
        self->time -= 0.016f;
    }
    return true;
}
