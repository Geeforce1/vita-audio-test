#include <psp2/audioout.h>
#include <psp2/kernel/processmgr.h>
#include <math.h>
#include <stdint.h>

#define SAMPLE_RATE 48000
#define GRAIN 1024

int main(void) {
    int audio_port = sceAudioOutOpenPort(
        SCE_AUDIO_OUT_PORT_TYPE_BGM,
        GRAIN,
        SAMPLE_RATE,
        SCE_AUDIO_OUT_MODE_STEREO
    );

    if (audio_port < 0) {
        sceKernelExitProcess(0);
        return 0;
    }

    int vols[2] = {SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB};
    sceAudioOutSetVolume(audio_port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vols);

    int16_t buf[GRAIN * 2];
    double phase = 0.0;
    double step = 2.0 * 3.14159265358979323846 * 440.0 / SAMPLE_RATE; // 440 Hz tone

    // Spil tone i ca. 2 sekunder
    for (int f = 0; f < 94; f++) {
        for (int i = 0; i < GRAIN; i++) {
            int16_t s = (int16_t)(sin(phase) * 8000.0);
            buf[i * 2] = s;
            buf[i * 2 + 1] = s;
            phase += step;
        }
        sceAudioOutOutput(audio_port, buf);
    }

    sceAudioOutReleasePort(audio_port);
    sceKernelExitProcess(0);
    return 0;
}
