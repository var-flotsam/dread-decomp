// Unit 260 (render passes): its static initialiser, which sets the unit's header ids, the render profile and
// pass names as string ids (each destructor registered with __cxa_atexit), and the default screen settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStaticInit.h"
#include "game/UnkTU260Statics.h"
#include "types.h"

using namespace unk_static_init;

void fn_71001e0820() {
    g_unk_716e596038.field_0x4 = 6;
    InitId(&g_unk_716e596038.field_0x20, "binaries");
    InitId(&g_unk_716e596038.field_0x28, "sources");
    InitId(&g_unk_716e596038.field_0x30, "g_vMaxScreenSize");
    InitId(&g_unk_716e596038.field_0x38, "g_vScreenSize");
    InitId(&g_unk_716e596038.field_0x40, "GEOMETRY");
    InitId(&g_unk_716e596038.field_0x48, "GEOMETRY_GBUFFER");
    InitId(&g_unk_716e596038.field_0x50, "GEOMETRY_AMBIENT");
    InitId(&g_unk_716e596038.field_0x58, "GEOMETRY_LIGHTING");
    InitId(&g_unk_716e596038.field_0x60, "GEOMETRY_FORWARD_OPAQUE");
    InitId(&g_unk_716e596038.field_0x68, "GEOMETRY_FORWARD_TRANSL");
    InitId(&g_unk_716e596038.field_0x70, "GEOMETRY_ZFILL");
    InitId(&g_unk_716e596038.field_0x78, "GEOMETRY_ZMASK");
    InitId(&g_unk_716e596038.field_0x80, "GEOMETRY_ZOCCLUDED");
    InitId(&g_unk_716e596038.field_0x88, "GEOMETRY_GBUFFER_DECAL");
    InitId(&g_unk_716e596038.field_0x90, "GEOMETRY_IBL_PASS");
    InitId(&g_unk_716e596038.field_0x98, "POSTPROCESS");
    InitId(&g_unk_716e596038.field_0xa0, "BLOOM");
    InitId(&g_unk_716e596038.field_0xa8, "ANAMORPHIC_BLOOM");
    InitId(&g_unk_716e596038.field_0xb0, "SSAO_COMPUTE");
    InitId(&g_unk_716e596038.field_0xb8, "TONEMAP");
    InitId(&g_unk_716e596038.field_0xc0, "DOWNSCALE_SCENE");
    InitId(&g_unk_716e596038.field_0xc8, "FXAA");
    InitId(&g_unk_716e596038.field_0xd0, "RT_COPY");
    InitId(&g_unk_716e596038.field_0xd8, "DOF");
    InitId(&g_unk_716e596038.field_0xe0, "MOTIONBLUR");
    InitId(&g_unk_716e596038.field_0xe8, "FADE_COPY");
    InitId(&g_unk_716e596038.field_0xf0, "FADE_MERGE");
    InitId(&g_unk_716e596038.field_0xf8, "DEBUG");
    InitId(&g_unk_716e596038.field_0x100, "ZFILL_PASS");
    InitId(&g_unk_716e596038.field_0x108, "ZMASK_PASS");
    InitId(&g_unk_716e596038.field_0x110, "OPAQUE_DEFERRED_PASS");
    InitId(&g_unk_716e596038.field_0x118, "OPAQUE_FORWARD_PASS");
    InitId(&g_unk_716e596038.field_0x120, "CLEAR_PASS");
    InitId(&g_unk_716e596038.field_0x128, "TRANSLUCENT_FORWARD_PASS");
    InitId(&g_unk_716e596038.field_0x130, "ZOCCLUDED_PASS");
    InitId(&g_unk_716e596038.field_0x138, "GBUFFER_PASS");
    InitId(&g_unk_716e596038.field_0x140, "AMBIENT_PASS");
    InitId(&g_unk_716e596038.field_0x148, "LIGHTING_PASS");
    InitId(&g_unk_716e596038.field_0x150, "POSTPROCESS_PASS");
    InitId(&g_unk_716e596038.field_0x158, "BLOOM");
    InitId(&g_unk_716e596038.field_0x160, "ANAMORPHIC_BLOOM");
    InitId(&g_unk_716e596038.field_0x168, "COLOR_PASS_OPAQUE");
    InitId(&g_unk_716e596038.field_0x170, "COLOR_PASS_TRANSLUCENT");
    InitId(&g_unk_716e596038.field_0x178, "GBUFFER_PASS_DECAL");
    InitId(&g_unk_716e596038.field_0x180, "IBL_PASS_DECAL");
    InitId(&g_unk_716e596038.field_0x188, "PASS_BLEND_DECAL");
    InitId(&g_unk_716e596038.field_0x190, "DEBUG_PASS");
    InitId(&g_unk_716e596038.field_0x198, "SSAO_COMPUTE");
    InitId(&g_unk_716e596038.field_0x1a0, "SSAO_DRAW");
    InitId(&g_unk_716e596038.field_0x1a8, "TONE_DRAW");
    InitId(&g_unk_716e596038.field_0x1b0, "DOWNSCALE_SCENE");
    InitId(&g_unk_716e596038.field_0x1b8, "HDR_FROM_CUBEMAP");
    InitId(&g_unk_716e596038.field_0x1c0, "DRAW_LINEARZ");
    InitId(&g_unk_716e596038.field_0x1c8, "SSR");
    InitId(&g_unk_716e596038.field_0x1d0, "FXAA");
    InitId(&g_unk_716e596038.field_0x1d8, "SCENE COPY");
    g_unk_716e596038.field_0x508 = 0;
    g_unk_716e596038.field_0x510 = UnkPair_TU260{10, 10};
    g_unk_716e596038.field_0x518 = UnkCountScale_TU260{0, 1.0f};
}
