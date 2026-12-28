// CCharClassSetMaterialPropertyBonePositionEvent's unit (tools/tu_map.py): the event's copy assignment (a word, four string ids and 0x15 bytes of plain values).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkMaterialBoneEvent_ovb0137 {
    virtual ~UnkMaterialBoneEvent_ovb0137();
    UnkMaterialBoneEvent_ovb0137& operator=(const UnkMaterialBoneEvent_ovb0137& other)
        asm("_Z13fn_7100bd8864P28UnkMaterialBoneEvent_ovb0137PKS_");
    u32 field_0x8;
    CStrId sNode;
    CStrId sActor;
    CStrId sFXId;
    CStrId sMaterialName;
    s32 ePropertyName;  // 0x30
    s32 eStage;
    f32 fColorASrc;
    f32 fColorADst;
    f32 fTime;
    bool bLocalPosition;
};

// The event's copy assignment.
UnkMaterialBoneEvent_ovb0137& UnkMaterialBoneEvent_ovb0137::operator=(const UnkMaterialBoneEvent_ovb0137& other) =
    default;
