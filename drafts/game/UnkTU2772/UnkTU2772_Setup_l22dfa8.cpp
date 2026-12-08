// Unit 2772 (nn::atk): reads the parameters of a description object through its getters and
// passes them on to fn_710122db9c; the fourth one only when the description says it is present.
// Names and layouts are placeholders.
// Differs: Clang sinks the two fn_710120f42c calls into one; the original calls it on each branch.
#include "types.h"

struct UnkAtkTarget_l22dfa8;
struct UnkAtkDesc_l22dfa8;

bool fn_710120f414(const UnkAtkDesc_l22dfa8* desc);
void* fn_710120f338(const UnkAtkDesc_l22dfa8* desc);
void* fn_710120f3a4(const UnkAtkDesc_l22dfa8* desc);
void* fn_710120f3c0(const UnkAtkDesc_l22dfa8* desc);
void* fn_710120f42c(const UnkAtkDesc_l22dfa8* desc);
void* fn_710122db9c(UnkAtkTarget_l22dfa8* self, void* a, void* b, void* c, void* d);

void* fn_710122dfa8(UnkAtkTarget_l22dfa8* self, const UnkAtkDesc_l22dfa8* desc) {
    bool hasExtra = fn_710120f414(desc);
    void* a = fn_710120f338(desc);
    void* b = fn_710120f3a4(desc);
    return fn_710122db9c(self, a, b, hasExtra ? fn_710120f3c0(desc) : nullptr, fn_710120f42c(desc));
}
