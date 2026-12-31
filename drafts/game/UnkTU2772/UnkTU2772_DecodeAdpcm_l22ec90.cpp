// nn::atk unit 2772: decodes DSP-ADPCM samples (14 to an 8-byte frame) from a sample position on into 16-bit
// output, keeping the frame header and the last two samples in the context.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkAdpcmContext_l22ec90 {
    u16 header;    // 0x0, coefficient index in the high nibble, scale in the low one
    s16 history1;  // 0x2
    s16 history2;  // 0x4
};

void fn_710122ec90(s64 position, UnkAtkAdpcmContext_l22ec90* context, const s16* coefs, const u8* data, u64 count,
                   s16* out) {
    if (count == 0)
        return;
    s64 frame_index = position / 14;
    s64 index_in_frame = position - frame_index * 14;
    const u8* frame = data + frame_index * 8;
    s32 coef_index = context->header >> 4;
    s32 scale = context->header & 0xf;
    for (u32 i = 0; i < count; ++i) {
        if (index_in_frame == 0) {
            context->header = frame[0];
            coef_index = context->header >> 4;
            scale = context->header & 0xf;
        }
        const s32 nibble = (index_in_frame & 1) != 0 ? frame[index_in_frame / 2 + 1] : frame[index_in_frame / 2 + 1] >> 4;
        const s16 coef2 = coefs[coef_index * 2 + 1];
        const s16 history1 = context->history1;
        const s16 coef1 = coefs[coef_index * 2];
        const s32 residual = static_cast<s16>(nibble << 12) / 2;
        const s32 first = history1 * coef1;
        const s32 sum = context->history2 * coef2 + first + static_cast<s16>(1 << scale) * residual;
        s32 sample = ((sum >> 10) + 1) >> 1;
        if (sample > 0x7fff)
            sample = 0x7fff;
        else if (sample < -0x8000)
            sample = -0x8000;
        context->history2 = context->history1;
        context->history1 = sample;
        *out++ = sample;
        if (++index_in_frame == 14) {
            index_in_frame = 0;
            frame += 8;
        }
    }
}
