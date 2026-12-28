// nn::atk unit 2772: reads one voice's volumes, send settings and channel mask and applies them to a player
// (fn_710122db9c); the second send block only when the voice has sends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "types.h"

template <typename T>
struct UnkAtkArray_l22db9c;
struct UnkAtkMask_l22db9c;
struct UnkAtkVoice_l22db9c;
struct UnkAtkSendA_l22db9c;
struct UnkAtkSendB_l22db9c;
struct UnkAtkPlayer_l22db9c;

UnkAtkArray_l22db9c<f32>* fn_710120f338(UnkAtkVoice_l22db9c* voice);
UnkAtkSendA_l22db9c* fn_710120f3a4(UnkAtkVoice_l22db9c* voice);
UnkAtkSendB_l22db9c* fn_710120f3c0(UnkAtkVoice_l22db9c* voice);
UnkAtkMask_l22db9c* fn_710120f42c(UnkAtkVoice_l22db9c* voice);

void fn_710122db9c(UnkAtkPlayer_l22db9c* self, const UnkAtkArray_l22db9c<f32>* volumes,
                   const UnkAtkSendA_l22db9c* sendA, const UnkAtkSendB_l22db9c* sendB,
                   const UnkAtkMask_l22db9c* mask);

// CLEANUP(steering): barrier: keeps a separate fn_710120f42c call on each branch
void fn_710122dfa8(UnkAtkPlayer_l22db9c* self, UnkAtkVoice_l22db9c* voice) {
    const bool hasSends = fn_710120f414(voice);
    const UnkAtkArray_l22db9c<f32>* volumes = fn_710120f338(voice);
    const UnkAtkSendA_l22db9c* sendA = fn_710120f3a4(voice);
    if (hasSends) {
        const UnkAtkSendB_l22db9c* sendB = fn_710120f3c0(voice);
        const UnkAtkMask_l22db9c* mask = fn_710120f42c(voice);
        // Stops Clang from merging the two branches' calls.
        asm("" : "+r"(mask));
        fn_710122db9c(self, volumes, sendA, sendB, mask);
    } else {
        fn_710122db9c(self, volumes, sendA, nullptr, fn_710120f42c(voice));
    }
}
