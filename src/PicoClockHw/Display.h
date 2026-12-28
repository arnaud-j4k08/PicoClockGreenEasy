#pragma once

#include "Utils/CyclicCounter.h"
#include "Utils/MovingAverage.h"
#include "Timer.h"

#include <functional>
#include <pico/time.h>

class Display
{
public:
    static const int WIDTH = 24;
    static const int HEIGHT = 8;
    static const int MATRIX_LEFT = 2;
    static const int MATRIX_TOP = 1;
    static const int MATRIX_WIDTH = 22;
    static const int MATRIX_HEIGHT = 7;

    // Frame rate is quite high, so that the denominator passed to dma_timer_set_fraction can fit into a uint16_t.
    // As the Pico2 (RP2350) has a higher clock frequency, the frame rate also has to be higher, so that the denominator
    // can still fit.
#if PICO_RP2350
    static const int FRAME_RATE = 300;
#else
    static const int FRAME_RATE = 250;
#endif

    // The given frameCallback function is called between frame scans to minimize glitches caused
    // by incompletely rendered frame.
    Display(
        const uint32_t *frameBuffer, std::function<void()> frameCallback = nullptr);

    ~Display();

    // Return a value from 0 (dark) to 100 (bright).
    float ambientLight() const; 
    
    void setBrightness(float percent);
    
    // If enabled, turn the display off and turn on white leds on the left side of the device.
    // setBrightness then allows to set the brightness of the flashlight. When leaving the 
    // flashlight mode, the brightness is set to zero.
    void setFlashlightMode(bool lightMode);

private:
    static Display *m_instance;
    const uint32_t *m_frameBuffer;
    std::function<void()> m_frameCallback;
    mutable int m_ambientLight = 0;
    mutable MovingAverage<256> m_ambientLightFilter {10};
    bool m_flashlightMode = false;
    Timer m_flashlightModeTimer;

    void initSendPixelsPioStateMachine();
    void initSelectRowsPioStateMachine();
    void initDma();
    static void onDmaTransferredFrame();

    uint m_sendPixelsSm = 0, m_selectRowsSm = 0;
    uint m_selectRowsProgramOffset = 0;
    int m_dataChannel = -1;
    int m_ctrlChannel = -1;
};
