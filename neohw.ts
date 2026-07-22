/**
 * neohw — 네오픽셀 하드웨어 전송 shim (neohw.cpp 와 한 쌍)
 *
 * ★shim= 로 C++ 함수에 직접 연결한다. 본문(TS)은 **시뮬레이터에서만** 실행되며
 *   실제 보드에서는 절대 실행되지 않는다(그래서 비워 둔다).
 * ★함수 이름·시그니처가 neohw.cpp 와 정확히 같아야 한다 — 다르면 링크 에러.
 */
namespace neohw {

    /**
     * WS2812 버퍼를 하드웨어(PWM+DMA)로 내보낸다. 인터럽트를 막지 않는다.
     * @param buf 픽셀 버퍼(GRB 순, 라이브러리가 만든 것 그대로)
     * @param pin 데이터 핀
     */
    //% shim=neohw::sendBufferHW
    export function sendBufferHW(buf: Buffer, pin: DigitalPin): void {
        // 시뮬레이터 전용 폴백 — 보드에서는 C++ 이 대신 실행된다.
        return
    }

    /**
     * codal(V2) 빌드인가? false 면 하드웨어 경로를 쓸 수 없다.
     */
    //% shim=neohw::isCodalBuild
    export function isCodalBuild(): boolean {
        return false
    }
}
