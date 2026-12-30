// Unit 259 (the graphics system's unit): sets up the overlay pass: the camera's view and projection,
// the program (or the default one), the draw state and the tint uniforms.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/tunable/CTunable.h"
#include "engine/UnkGfxCamera.h"
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU178.h"
#include "game/UnkTU179.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU223.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkGraphicsSystem;

// An identity matrix, written out.
static inline void InitIdentity(base::math::Matrix44* m) {
    for (u32 i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    m->m[0] = m->m[5] = m->m[10] = m->m[15] = 1.0f;
}

// Scales the view vertically by the display's aspect correction.
static inline void ApplyAspectCorrection(base::math::Matrix44* view) {
    base::math::CopyMatrix(view, fn_71000127c8(fn_7100079138(1.0f, fn_7100132fb0(), 1.0f), *view));
}

bool fn_71001d48cc(UnkRenderTargetA1* target, void* program, f32 alpha) {
    target->field_0x3183650 = -1;
    UnkGfxCamera* camera = target->camera;
    base::math::Matrix44 view;
    InitIdentity(&view);
    ApplyAspectCorrection(&view);
    if (fn_710015c460() == 1)
        view.m[5] = -view.m[5];
    fn_710019c474(target->camera, &view);
    if (program)
        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(target), program);
    else
        fn_71001cafa0(reinterpret_cast<UnkGraphicsSystem*>(target), true, true, 0);
    fn_710015a860(0);
    fn_710015aa20(0);
    SetDepthCompareFunc(0);
    fn_710015a3e0(0);
    fn_710015ab00(4);
    fn_71001606f0(0, 1, true);
    fn_7100161800(camera->field_0x68[camera->field_0x78]);
    fn_7100154420(camera->field_0x80);
    fn_7100160ab0(0, 1, 1);
    fn_7100160990(0, 1, 1);
    if (target->field_0x317ae18) {
        base::math::Matrix44 projection;
        base::math::CopyMatrix(&projection, camera->projection);
        // The original adjusts the view here, not the projection.
        if (fn_710015c460() == 1)
            view.m[13] = 1.0f - view.m[13];
        fn_710015bf40(&projection, fn_7100132fa0());
        fn_710015e4b0(target->state, 0, target->field_0x317ae18, 4, 1, &projection, 1);
    }
    if (target->field_0x317ae20)
        fn_710015e1f0(target->state, 0, target->field_0x317ae20, 4, g_unk_7101a1e720);
    u64 location;
    if (fn_71001aa0b4(target->program, 1, 0x59, &location)) {
        f32 values[4];
        values[0] = 1.0f;
        values[1] = 1.0f;
        values[2] = 1.0f;
        values[3] = alpha;
        fn_710015e1f0(target->state, 1, location, 4, values);
    }
    if (fn_71001aa0b4(target->program, 1, 0x5a, &location)) {
        f32 values[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        fn_710015e1f0(target->state, 1, location, 4, values);
    }
    return true;
}
