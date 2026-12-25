// The static initialiser of base::spatial::CPolygonCollection2D's unit (helpers in game/UnkTUInit.h), whose
// header is built in the other order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTUHeaderRev.h"
#include "game/UnkTUInit.h"

static inline void InitHeaderRev(UnkTUHeaderRev& h) {
    new (&h.sources) CStrId("sources", true);
    fn_7100000250(CStrId_Destroy, &h.sources, &g_unk_7101a19000);
    new (&h.binaries) CStrId("binaries", true);
    fn_7100000250(CStrId_Destroy, &h.binaries, &g_unk_7101a19000);
    h.field_0x0 = 6;
}

extern UnkTUHeaderRev g_unk_7108b6feb8 __attribute__((visibility("hidden")));
extern UnkReflType g_type_base_spatial_CPolygonCollection2D;
extern char g_unk_7108b6feb0;
void fn_7100123d30(UnkReflType* self, const CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_71001239b0();

void InitCPolygonCollection2DStatics() {
    InitHeaderRev(g_unk_7108b6feb8);
    InitClass(&g_type_base_spatial_CPolygonCollection2D, "base::spatial::CPolygonCollection2D", fn_7100123d30, fn_71001239b0);
    fn_710009ec00(&g_unk_7108b6feb0, &g_type_base_spatial_CPolygonCollection2D);
}
