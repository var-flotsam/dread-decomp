// Unit 210 (a GPU particle system's emitters): spawns particles, giving each new one its attributes'
// default values, a position from the spawn volume (or the default), and the volume's transform.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMat4f.h"
#include "game/UnkParticleEmitter.h"
#include "game/UnkSpawnVolume.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

static_assert(__builtin_offsetof(UnkSpawnVolume, shape) == 0x8c, "UnkSpawnVolume placeholder layout");

base::math::Vector3 fn_710016e468(const UnkSpawnVolume* self);

// Two floats, copied field by field.
struct UnkVec2f_l16f818 {
    f32 x, y;
    UnkVec2f_l16f818& operator=(const UnkVec2f_l16f818& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

template <class T>
static inline void Set(UnkParticleAttr<T>& attr, u32 particle, const T& v) {
    if (attr.values)
        attr.values[particle] = v;
}

template <class T>
static inline void Reset(UnkParticleAttr<T>& attr, u32 particle) {
    Set(attr, particle, attr.value);
}

struct UnkParticleListener_l16f818 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(u32 particle);  // a particle was spawned
};

struct UnkEmitter_l16f818 {
    u8 pad_0x0[0x8];
    UnkParticleAttr<const UnkSpawnVolume*> volume;  // 0x8
    UnkParticleAttr<f32> start_time;                // 0x28
    UnkParticleAttr<f32> lifetime;                  // 0x48
    UnkParticleAttr<base::math::Vector3> position;  // 0x68
    UnkParticleAttr<base::math::Vector3> field_0x90;
    UnkParticleAttr<base::math::Vector3> field_0xb8;
    UnkParticleAttr<base::math::Vector3> field_0xe0;
    UnkParticleAttr<base::math::Vector3> field_0x108;  // transformed by the volume's matrix
    UnkParticleAttr<base::math::Vector3> field_0x130;
    UnkParticleAttr<f32> field_0x158;
    UnkParticleAttr<UnkVec2f_l16f818> field_0x178;
    UnkParticleAttr<f32> field_0x198;
    UnkParticleAttr<UnkVec2f_l16f818> field_0x1b8;
    UnkParticleAttr<base::math::Vector3> field_0x1d8;  // starts at zero
    UnkParticleListener_l16f818** listeners;         // 0x200
    u8 pad_0x208[4];
    u32 listener_count;  // 0x20c
    u8 pad_0x210[0x370 - 0x210];
    f32 time;  // 0x370
    u8 pad_0x374[0x390 - 0x374];
    u32 count;  // 0x390
    u8 pad_0x394[4];
    u32* indices;  // 0x398
};
static_assert(__builtin_offsetof(UnkEmitter_l16f818, field_0x1d8) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkEmitter_l16f818, indices) == 0x398, "layout");

void fn_710016f818(UnkEmitter_l16f818* self, u32 n, const UnkSpawnVolume* volume) {
    for (; n != 0; --n) {
        u32 particle = self->indices[self->count++];
        Set(self->volume, particle, volume);
        Set(self->start_time, particle, self->time);
        Reset(self->lifetime, particle);
        Set(self->position, particle, volume ? fn_710016e468(volume) : self->position.value);
        Reset(self->field_0x90, particle);
        Reset(self->field_0xb8, particle);
        Reset(self->field_0x108, particle);
        Reset(self->field_0x130, particle);
        Reset(self->field_0x158, particle);
        Reset(self->field_0x178, particle);
        Reset(self->field_0x198, particle);
        Reset(self->field_0x1b8, particle);
        Set(self->field_0x1d8, particle, base::math::Vector3(0.0f, 0.0f, 0.0f));
        for (u64 i = 0; i < self->listener_count; ++i)
            self->listeners[i]->vf_0x10(particle);
        if (volume && self->field_0x108.values) {
            self->field_0x108.values[particle] = TransformDirectionByMatrix3x3(
                reinterpret_cast<const base::math::Matrix44&>(volume->matrix), self->field_0x108.values[particle]);
        }
    }
}
