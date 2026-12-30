![ai ponybot](https://github.com/user-attachments/assets/69aa1ebe-e435-4b0e-8483-56d1c78d5ced)

# AI Ponybot light blocks that work with Bluetooth
AI 포니봇 라이트 확장 (블루투스와 함께 쓰는 버전)

This MakeCode extension controls the 4 NeoPixel LEDs of the AI Ponybot.
It can be used in the same project as the **Bluetooth** extension. It needs a **micro:bit V2**.

AI 포니봇의 네오픽셀 LED 4개를 제어하는 메이크코드 확장입니다.
**블루투스** 확장과 한 프로젝트에서 함께 쓸 수 있습니다. **마이크로비트 V2**에서만 동작합니다.

---

## How it differs from `ai_ponybot_light` / 기존 확장과 다른 점

| | [ai_ponybot_light](https://github.com/boundary-x/ai_ponybot_light) | This extension / 이 확장 |
|---|---|---|
| Blocks / 블록 | - | The same / 똑같음 |
| With Bluetooth / 블루투스와 함께 | No / 안 됨 | Yes / 됨 |
| micro:bit | V1, V2 | V2 only / V2만 |

- The blocks, their names and their defaults are the same, so code made with the old extension works without changes.
  블록의 이름, 모양, 기본값이 모두 같아서 기존 확장으로 만든 코드를 그대로 쓸 수 있습니다.
- Do not add both extensions to one project. Remove the old one first.
  두 확장을 한 프로젝트에 함께 넣지 않습니다. 기존 확장을 먼저 지우고 넣습니다.

---

## Installation / 설치 방법

In the MakeCode editor, click **Extensions** and enter this address.
메이크코드에서 **확장**을 누르고 아래 주소를 입력합니다.

```
https://github.com/boundary-x/ai_ponybot_light_ble
```

The first download of a project can take about a minute, because MakeCode builds the C++ code of the extension.
프로젝트를 처음 다운로드할 때는 1분쯤 걸릴 수 있습니다. 메이크코드가 확장의 C++ 코드를 빌드하기 때문입니다.

---

## Example / 사용 예시

The LEDs turn green or red when `ID1` or `ID2` arrives over Bluetooth.
블루투스로 `ID1`이 오면 초록색, `ID2`가 오면 빨간색으로 켭니다.

```typescript
let strip = neopixel.create(DigitalPin.P8, 4, NeoPixelMode.RGB)
bluetooth.startUartService()
bluetooth.onUartDataReceived(serial.delimiters(Delimiters.NewLine), function () {
    let data = bluetooth.uartReadUntil(serial.delimiters(Delimiters.NewLine))
    if (data == "ID1") {
        strip.showColor(neopixel.getColors(NeoPixelColors.Green))
    } else if (data == "ID2") {
        strip.showColor(neopixel.getColors(NeoPixelColors.Red))
    } else {
        strip.clear()
    }
})
```

---

## How it works / 동작 방식

NeoPixel LEDs need pulses shorter than a microsecond.
MakeCode's built-in driver makes them with the CPU and turns interrupts off while it does so. Bluetooth needs those interrupts, so MakeCode does not allow the two together.

This extension lets the PWM3 peripheral of the micro:bit V2 make the pulses (`light.cpp`). Interrupts stay on, and the pins, motors and speaker use other PWM peripherals.

네오픽셀 LED에는 1마이크로초보다 짧은 신호를 보내야 합니다.
메이크코드의 기본 방식은 CPU가 이 신호를 직접 만들고, 그동안 다른 일(인터럽트)을 모두 멈춥니다. 블루투스는 이때 제때 일하지 못하므로 메이크코드가 두 기능을 함께 쓰지 못하게 막습니다.

이 확장은 마이크로비트 V2의 PWM3 회로가 신호를 만들게 합니다(`light.cpp`). 인터럽트를 멈추지 않으며, 핀 출력과 스피커는 다른 PWM 회로를 쓰므로 서로 영향을 주지 않습니다.

---

## Blocks / 블록

### Light control (basic) / 라이트 제어(기초)
- `create(pin, count, mode)`: Set the pin, the number of LEDs and the type / 핀, 개수, 타입 정하기
- `showColor(color)`: Turn all LEDs on in one color / 모두 한 색으로 켜기
- `clear()`: Turn all LEDs off / 모두 끄기
- `setBrightness(value)`: Set the brightness / 밝기 바꾸기
- `createRange(start, length)`: Use a part of the LEDs / 일부 LED만 쓰기

### Light control (advanced) / 라이트 제어(심화)
- `setPixelColor(index, color)`: Set the color of one LED / LED 하나의 색 정하기
- `show()`: Show the colors that were set / 정한 색으로 켜기
- `showRainbow(start, end)`: Rainbow effect / 무지개 효과
- `showBarGraph(value, max)`: Graph effect / 그래프 효과
- `getLength()`: Number of LEDs / LED 개수

### Colors / 색상 블록
- `rgb(r, g, b)`, `hsl(h, s, l)`, `getColors(preset)`, `pickColorPackRGB(color)`

---

## License / 라이선스

MIT License. (c) 2025 boundaryX

The blocks are based on Microsoft's [pxt-neopixel](https://github.com/microsoft/pxt-neopixel) (MIT License).
블록은 마이크로소프트의 [pxt-neopixel](https://github.com/microsoft/pxt-neopixel)(MIT 라이선스)을 바탕으로 만들었습니다.

[boundaryx.io](https://boundaryx.io)

#### Metadata (used for search, rendering)

* for PXT/microbit
<script src="https://makecode.com/gh-pages-embed.js"></script><script>makeCodeRender("{{ site.makecode.home_url }}", "{{ site.github.owner_name }}/{{ site.github.repository_name }}");</script>
