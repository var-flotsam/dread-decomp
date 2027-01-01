// Counter arithmetic in CEmmyGrabSamusAttack, with supplied draws and remaining seconds.
// Start_l506370, Step_l50b19c and src/game_s2/fn_7100552d94.cpp, fn_7100552e3c.cpp.
// Assume valid configuration, camera gate passed, T and life lock clear.
#include <cmath>
#include <cstdio>

static bool passes(unsigned draw, float percent) {
    float unit = static_cast<float>((draw & 0x7fff) * (1.0 / 32767.0));
    return unit * 100.0f <= percent;
}

static int early(int state, float left, bool rolled) {
    if (state == 4)
        return rolled && left <= 0.1f ? 7 : 6;
    if (state == 6 || state == 8 || state == 9)
        return rolled && left <= 0.05f ? 13 : 11;
    return 0; // Outside this example.
}

// One ordinary 4 -> 5 tick with placement, no pause, no messages, no press and a repeat available.
// Tick_l509960, Update_l50c698, Grab_ovb0014 and fn_710050ca38 in UnkStateMachineSetA3_b61.
// Use the default first timer. The repeat takes the same scaled step, even on an exact boundary.
static float firstWindowLeft(float prep, float step) {
    if (prep - step > 0.0f)
        return 0.0f; // No window yet.
    return 0.1f - step;
}

int main() {
    int picks[3] = {}, zero = 0, full = 0;
    for (unsigned draw = 0; draw < 32768; ++draw) {
        ++picks[(draw & 0x7fff) % 3];
        zero += passes(draw, 0);
        full += passes(draw, 100);
    }
    std::printf("delay picks %d %d %d, passes at 0%% and 100%% %d %d\n",
                picks[0], picks[1], picks[2], zero, full);
    if (picks[0] != 10923 || picks[1] != 10923 || picks[2] != 10922 || zero != 1 || full != 32768)
        return 1;
    if (early(4, .1f, true) != 7 || early(4, .101f, true) != 6 || early(4, .1f, false) != 6)
        return 1;
    const int second[] = {6, 8, 9};
    for (int state : second)
        if (early(state, .05f, true) != 13 || early(state, .051f, true) != 11 || early(state, .05f, false) != 11)
            return 1;
    std::puts("early press boundaries passed");
    const float step = .02f;
    if (firstWindowLeft(.03f, step) != 0 ||
        std::fabs(firstWindowLeft(.02f, step) - .08f) > 1e-6f ||
        std::fabs(firstWindowLeft(.01f, step) - .08f) > 1e-6f)
        return 1;
    std::printf("state 5 after a %.2f s step: %.2f s left\n", step, firstWindowLeft(.01f, step));
}
