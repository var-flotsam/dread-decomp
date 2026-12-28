// Unit 263 (the minimap render passes): draws the minimap for a scene. Uploads the pending texels, runs the zone,
// colour and mask passes, composes their targets with the filter program and its parameters, runs the 2D pass and
// registers the result as the "MINIMAP" texture.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_716e596670 __attribute__((visibility("hidden")));  // "MINIMAP_PASS"
extern CStrId g_unk_716e5966a0 __attribute__((visibility("hidden")));  // "MINIMAP_FILTER_PASS"
extern u32 g_unk_7101a1e9bc;
extern u32 g_unk_7101a1e9c0;

// The filter program's parameters.
extern f32 g_unk_7101a1eac4[4] __attribute__((visibility("hidden")));  // g_uMaskOffsetScale
extern f32 g_unk_7101a1ead4[4] __attribute__((visibility("hidden")));  // g_uColorCellLevels
extern f32 g_unk_7101a1ea70[3] __attribute__((visibility("hidden")));  // g_uDefaultBorderClr
extern f32 g_unk_7101a1ea7c[3] __attribute__((visibility("hidden")));  // g_uUnexploredBorderClr
extern f32 g_unk_7101a1ea88[3] __attribute__((visibility("hidden")));  // g_uNormalRoomClr
extern f32 g_unk_7101a1ea94[3] __attribute__((visibility("hidden")));  // g_uSpecialRoomClr
extern f32 g_unk_7101a1eaa0[3] __attribute__((visibility("hidden")));  // g_uTransportRoomClr
extern f32 g_unk_7101a1eaac[3] __attribute__((visibility("hidden")));  // g_uEmmyRoomClr
extern f32 g_unk_7101a1eab8[3] __attribute__((visibility("hidden")));  // g_uEmmyZoneBorderClr
extern f32 g_unk_7101a1ea68[2] __attribute__((visibility("hidden")));

// The name the minimap's texture is registered under.
static CStrId s_minimap asm("g_unk_716e5966a8")("MINIMAP", true);

// Statics of this TU that aren't reconstructed: padding that puts the ids at their original offsets.
namespace {
alignas(8) char unk_statics_0[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the pixels pointer between the unit's own ids and this function's
void refl_UnkStaticsUse_71001e193c(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

struct UnkPassOwner_b0253;
struct UnkUploadOwner_b0253;
void fn_71001e1684(UnkUploadOwner_b0253* self);
void fn_71001e1788(UnkPassOwner_b0253* self);
void fn_71001e2184(UnkPassOwner_b0253* self);
void fn_71001e2334(UnkPassOwner_b0253* self);
void fn_71001e2518(UnkPassOwner_b0253* self);
void fn_710015c3f0(UnkBoundTarget* target);
void fn_71001cb588(UnkGlobal_710b372a98* self);

struct UnkMinimapRenderer_l1e193c {
    UnkPassOwner_b0253* Passes() { return reinterpret_cast<UnkPassOwner_b0253*>(this); }

    u8 pad_0x0[0xa8];
    UnkRenderTargetA1* target;  // 0xa8
    void* scene;                // 0xb0: while it is drawn
    u8 pad_0xb8[0xa8];
    UnkBoundTarget* slot_0x160;  // 0x160
    u8 pad_0x168[0x98];
    UnkBoundTarget* slot_0x200;  // 0x200
    u8 pad_0x208[0x90];
    UnkBoundTarget* slot_0x298;  // 0x298
    u8 pad_0x2a0[0x90];
    UnkBoundTarget* slot_0x330;  // 0x330
    u8 pad_0x338[0x90];
    UnkBoundTarget* slot_0x3c8;  // 0x3c8
    UnkSetupSub_b0237 filter;    // 0x3d0
    u8 pad_0x3d1[0xc0c];
    bool field_0xfdd;  // 0xfdd
};
static_assert(__builtin_offsetof(UnkMinimapRenderer_l1e193c, filter) == 0x3d0, "UnkMinimapRenderer_l1e193c layout");
static_assert(__builtin_offsetof(UnkMinimapRenderer_l1e193c, field_0xfdd) == 0xfdd, "UnkMinimapRenderer_l1e193c layout");

namespace {

// The background colour (black).
f32 s_background_colour[3] asm("g_unk_716e596768");

struct UnkRect_l1e193c {
    u32 x, y;
    u32 width, height;
};

struct UnkViewport {
    UnkRect_l1e193c area;
    f32 near_z;
    f32 far_z;

    explicit UnkViewport(const UnkRect_l1e193c& area_) : area(area_), near_z(0.0f), far_z(1.0f) {}
};

inline void BindTexture(UnkSetupSub_b0237* sub, u32 slot, UnkBoundTarget* target) {
    void* texture = fn_710015c450(target);
    fn_710014cb98(sub, slot, &texture, 1, 1);
}

}  // namespace

// CLEANUP(steering): padding: the pixels pointer between the unit's own ids and this function's
void fn_71001e193c(UnkMinimapRenderer_l1e193c* self, void* scene) {
    if (!fn_71001cb51c(self->target) || fn_71001d206c(self->target))
        return;
    fn_71001cdd6c(self->target, g_unk_716e596670);
    self->scene = scene;
    fn_71001d44bc(self->target, scene);
    fn_71001e1684(reinterpret_cast<UnkUploadOwner_b0253*>(self));
    fn_71001e2184(self->Passes());
    fn_71001e2334(self->Passes());
    fn_71001e1788(self->Passes());

    fn_71001cdd6c(self->target, g_unk_716e5966a0);
    fn_710015c3f0(self->slot_0x160);
    fn_710015c3f0(self->slot_0x200);
    fn_710015c3f0(self->slot_0x298);
    fn_710015c3f0(self->slot_0x330);
    UnkViewport viewport(UnkRect_l1e193c{0, 0, 0x500, 0x2d0});
    UnkSetupSub_b0237* sub = &self->filter;
    fn_710014d150(sub, &viewport, 1);
    u32 w = g_unk_7101a1e9bc;
    u32 h = g_unk_7101a1e9c0;
    UnkRect_l1e193c area = {(0x500 - w) / 2 - 2, (0x2d0 - h) / 2 - 2, w + 4, h + 4};
    fn_710014d17c(sub, reinterpret_cast<UnkSetupArg_b0237*>(&area));
    fn_710014c864(sub, self->slot_0x3c8, 0);
    BindTexture(sub, 0, self->slot_0x160);
    BindTexture(sub, 1, self->slot_0x200);
    BindTexture(sub, 2, self->slot_0x330);
    BindTexture(sub, 3, self->slot_0x298);
    static CStrId s_maskOffsetScale("g_uMaskOffsetScale", true);
    fn_710014cff0(sub, &s_maskOffsetScale, g_unk_7101a1eac4, 1);
    static CStrId s_colorCellLevels("g_uColorCellLevels", true);
    fn_710014cff0(sub, &s_colorCellLevels, g_unk_7101a1ead4, 1);
    static CStrId s_defaultBorder("g_uDefaultBorderClr", true);
    fn_710014cff0(sub, &s_defaultBorder, g_unk_7101a1ea70, 1);
    static CStrId s_unexploredBorder("g_uUnexploredBorderClr", true);
    fn_710014cff0(sub, &s_unexploredBorder, g_unk_7101a1ea7c, 1);
    static CStrId s_background("g_uBackgroundClr", true);
    fn_710014cff0(sub, &s_background, s_background_colour, 1);
    static CStrId s_normalRoom("g_uNormalRoomClr", true);
    fn_710014cff0(sub, &s_normalRoom, g_unk_7101a1ea88, 1);
    static CStrId s_specialRoom("g_uSpecialRoomClr", true);
    fn_710014cff0(sub, &s_specialRoom, g_unk_7101a1ea94, 1);
    static CStrId s_transportRoom("g_uTransportRoomClr", true);
    fn_710014cff0(sub, &s_transportRoom, g_unk_7101a1eaa0, 1);
    static CStrId s_emmyRoom("g_uEmmyRoomClr", true);
    fn_710014cff0(sub, &s_emmyRoom, g_unk_7101a1eaac, 1);
    static CStrId s_emmyZoneBorder("g_uEmmyZoneBorderClr", true);
    fn_710014cff0(sub, &s_emmyZoneBorder, g_unk_7101a1eab8, 1);
    static CStrId s_screenSize("g_vScreenSize", true);
    f32 width = g_unk_7101a1e9bc;
    f32 height = g_unk_7101a1e9c0;
    f32 scale_x = g_unk_7101a1ea68[0] / width;
    f32 scale_y = g_unk_7101a1ea68[1] / height;
    f32 screen_size[4] = {width, height, scale_x, scale_y};
    fn_710014cff0(sub, &s_screenSize, screen_size, 1);
    self->field_0xfdd = false;
    RunPass_b0237(sub);
    fn_71001cdd70(self->target);

    fn_71001e2518(self->Passes());
    fn_710015c3f0(self->slot_0x3c8);
    void* texture = fn_710015c450(self->slot_0x3c8);
    fn_71001cae0c(reinterpret_cast<UnkAssetOwner_l1cae0c*>(self->target), &s_minimap, nullptr, texture);
    self->scene = nullptr;
    fn_71001cb588(reinterpret_cast<UnkGlobal_710b372a98*>(self->target));
    fn_71001d0ae4(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
    fn_71001cdd70(self->target);
}
