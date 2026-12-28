// CCharClassDropItemOverwriteProbabilitiesEvent's unit (tools/tu_map.py): its constructor, on the
// event base (fn_7100067ea4): the vtable, a cleared block, a copy of the empty string id
// (base::global::CStrId::Empty()), another cleared block, a second copy, the pair (0, 1), a third copy and an
// empty base::global::CRntVector (allocator flags 0xf).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CCharClassDropItemOverwriteProbabilitiesEvent.h"
#include "types.h"

using base::global::CStrId;

struct UnkDropItemOverwriteEntry_b42a3;

struct UnkDropItemOverwriteProbabilitiesEvent_b42a3 {
    void* vtable;
    u8 unk_0x8[0x4];
    s32 iMinNumOfDroppedItems;  // 0xc
    s32 iMaxNumOfDroppedItems;
    s32 iMaxItemTypeMin;
    s32 iMaxItemTypeMax;
    f32 fNothingProbability;
    f32 fLifeProbability;
    f32 fLifeBigProbability;
    f32 fMissileProbability;
    f32 fMissileBigProbability;
    f32 fPowerBombProbability;
    f32 fPowerBombBigProbability;
    f32 fXParasiteYellowTypeProbability;
    f32 fXParasiteGreenTypeProbability;
    f32 fXParasiteRedTypeProbability;
    f32 fXParasiteOrangeTypeProbability;
    f32 fMinDistance;
    f32 fMaxDistance;
    f32 fMaxZDisp;
    CStrId id_0x58;
    f32 fOffsetX;  // 0x60
    f32 fOffsetY;
    f32 fOffsetZ;
    f32 fRawOffsetX;
    f32 fRawOffsetY;
    f32 fRawOffsetZ;
    CStrId id_0x78;
    u32 field_0x80;
    u32 field_0x84;
    CStrId id_0x88;
    base::global::CRntVector<UnkDropItemOverwriteEntry_b42a3*> items;
};

void fn_7100cb81b4(UnkDropItemOverwriteProbabilitiesEvent_b42a3* self) {
    fn_7100067ea4(self);
    self->vtable = g_unk_7101aa5860 + 0x10;
    self->iMinNumOfDroppedItems = 0;
    self->iMaxNumOfDroppedItems = 0;
    self->iMaxItemTypeMin = 0;
    self->iMaxItemTypeMax = 0;
    self->fNothingProbability = 0.0f;
    self->fLifeProbability = 0.0f;
    self->fLifeBigProbability = 0.0f;
    self->fMissileProbability = 0.0f;
    self->fMissileBigProbability = 0.0f;
    self->fPowerBombProbability = 0.0f;
    self->fPowerBombBigProbability = 0.0f;
    self->fXParasiteYellowTypeProbability = 0.0f;
    self->fXParasiteGreenTypeProbability = 0.0f;
    self->fXParasiteRedTypeProbability = 0.0f;
    self->fXParasiteOrangeTypeProbability = 0.0f;
    self->fMinDistance = 0.0f;
    self->fMaxDistance = 0.0f;
    self->fMaxZDisp = 0.0f;
    new (&self->id_0x58) CStrId(base::global::CStrId::Empty());
    self->fOffsetX = 0.0f;
    self->fOffsetY = 0.0f;
    self->fOffsetZ = 0.0f;
    self->fRawOffsetX = 0.0f;
    self->fRawOffsetY = 0.0f;
    self->fRawOffsetZ = 0.0f;
    new (&self->id_0x78) CStrId(base::global::CStrId::Empty());
    self->field_0x80 = 0;
    self->field_0x84 = 1;
    new (&self->id_0x88) CStrId(base::global::CStrId::Empty());
    new (&self->items) base::global::CRntVector<UnkDropItemOverwriteEntry_b42a3*>(0xf);
}
