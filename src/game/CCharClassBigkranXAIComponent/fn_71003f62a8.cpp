// Picks which of three states of the component the object's body is in, by how far its target
// is: the state at 0x530 when the squared distance between the object's position (values at
// 0x44, 0x54, 0x64) and the position object's is below the squared radius at 0x608, else 0x5c0 when
// it is not below the squared radius at 0x60c, else 0x578. Without an object, its body or a
// position object the answer is 0x578.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkObject_71003f62a8 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
};

struct UnkPicker {
    u8 pad_0x0[0x530];
    u8 field_0x530[0x48];
    u8 field_0x578[0x48];
    u8 field_0x5c0[0x48];
    f32 fMaxDistance1;
    f32 fMaxDistance2;
};

void* CCharClassBigkranXAIComponent_SelectLaunchConfigByDistance(UnkPicker* self, UnkObject_71003f62a8* object) {
    if (object) {
        UnkActor* body = object->field_0x30;
        if (body) {
            UnkActor* target = fn_7100d7c990(body);
            if (target) {
                f32 bx = body->field_0x44;
                f32 by = body->field_0x54;
                f32 bz = body->field_0x64;
                f32 tx = target->field_0x44;
                f32 ty = target->field_0x54;
                f32 tz = target->field_0x64;
                f32 dx = bx - tx;
                f32 dy = by - ty;
                f32 dz = bz - tz;
                f32 d2 = dx * dx + dy * dy + dz * dz;
                f32 near = self->fMaxDistance1;
                if (d2 < near * near)
                    return self->field_0x530;
                f32 far = self->fMaxDistance2;
                if (!(d2 < far * far))
                    return self->field_0x5c0;
            }
        }
    }
    return self->field_0x578;
}
