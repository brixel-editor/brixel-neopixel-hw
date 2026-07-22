#include "pxt.h"
#include "Pin.h"

/**
 * ═══ 네오픽셀(WS2812) 하드웨어 전송 shim — micro:bit V2 전용 ═══════════════════
 *
 * ★왜 필요한가
 *   MakeCode 의 light.sendWS2812Buffer() 는 codal 의 드라이버를 부르지 않고
 *   **pxt-microbit 자체 구현**(libs/core/light.cpp)을 쓴다. 그 구현은
 *       pin.setDigitalValue(0); target_wait_us(300);
 *       __disable_irq();  neopixel_send_buffer_nrf52(...);  __enable_irq();
 *   즉 전송하는 동안 **전역 인터럽트를 막는 소프트웨어 비트뱅잉**이다.
 *   LED 16개면 384bit x 1.25us = 약 480us 동안 IRQ 가 죽는다.
 *   그 사이 BLE SoftDevice 가 제 시간에 못 돌면 내부 assert -> **패닉 070**.
 *   (실기 확정: LED 16개 = 수십 회 만에 070 / 5개 = 거의 안 남 — 개수에 비례)
 *
 * ★그런데 보드 안에는 이미 하드웨어 드라이버가 있다
 *   codal-nrf52 의 codal::neopixel_send_buffer() 는 CONFIG_ENABLED(HARDWARE_NEOPIXEL)
 *   분기에서 NRF_PWM2 + EasyDMA 스트리밍(WS2812B/NRF52PWM 클래스)으로 파형을 만든다.
 *   **인터럽트를 한 번도 막지 않는다**(소스 확인). codal-microbit-v2 v0.2.20 부터
 *   기본 활성이고, MakeCode 8.0.22 가 물고 있는 codal v0.3.2 의 target.json 에도
 *   "HARDWARE_NEOPIXEL": 1 이 들어 있다 — MakeCode 가 안 부를 뿐 이미 컴파일돼 있다.
 *
 * ★이 파일이 하는 일
 *   그 codal 함수를 그대로 노출한다. 그러면 IRQ 를 막지 않으므로 070 의 원인이 사라지고
 *   **블루투스를 켜 둔 채로** 네오픽셀을 쓸 수 있다.
 *
 * ★미검증 위험(실기로만 확인 가능)
 *   1) PXT 클라우드 빌드가 HARDWARE_NEOPIXEL=1 을 실제로 전달하는지 — 0 이면 codal 쪽도
 *      소프트웨어 비트뱅으로 링크되어 **똑같이 070** 이 난다.
 *   2) NRF_PWM2 점유 충돌 — 오디오는 PWM1 이라 직접 충돌은 없어 보이나 서보/부저 동시
 *      사용 시 재확인 필요.
 *   3) 전송 중 SoftDevice 가 CPU 를 선점하면 다음 DMA 버퍼 리필이 늦어 **색이 튈** 수 있다
 *      (크래시가 아니라 표시 오류).
 */

#if MICROBIT_CODAL
namespace codal {
    // codal-nrf52/source/neopixel.cpp 의 심볼. 헤더 경로가 타겟마다 달라질 수 있어
    // include 대신 직접 선언한다(Pin.h 는 위에서 포함 — 불완전 타입이면 변환이 안 된다).
    void neopixel_send_buffer(codal::Pin &pin, const uint8_t *ptr, int numBytes);
}
#endif

namespace neohw {

/**
 * 버퍼를 하드웨어(PWM+DMA) 경로로 전송. V1(비 codal) 에서는 아무 일도 하지 않는다.
 */
//%
void sendBufferHW(Buffer buf, int pin) {
    if (!buf || !buf->length) return;
#if MICROBIT_CODAL
    codal::neopixel_send_buffer(*pxt::getPin(pin), buf->data, buf->length);
#else
    (void)pin;
#endif
}

/**
 * 이 빌드가 codal(V2) 인가 — 하드웨어 경로 사용 가능 여부 확인용.
 */
//%
bool isCodalBuild() {
#if MICROBIT_CODAL
    return true;
#else
    return false;
#endif
}

}
