// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMagnetSlidingBlockComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

struct CMagnetSlidingBlockComponent;

struct CMagnetSlidingBlockComponent {
    u8 unk_0x0[0x358];
    u8 timer[0xbc];  // 0x358
    f32 magnet_intensity;  // 0x414
};

// Sets the magnet's intensity, zero while the timer at 0x358 says so, and gives it to the glow material.
void fn_710092103c(CMagnetSlidingBlockComponent* self, f32 intensity) {
    self->magnet_intensity = intensity;
    if (fn_710002fb70(self->timer))
        self->magnet_intensity = 0.0f;
    CMagnetSlidingBlockComponent_SendMaterialColorChange(self, self->magnet_intensity);
}
