# ControllerUI 작업 규칙

## 프로젝트
- Jetson에서 실행하는 드론 조종 UI다. C++20 / Qt 6.8+ Quick(QML) / CMake + Ninja. 개발은 Windows에서도 한다.
- 화면은 Qt Design Studio, 코드는 `K-Drone/`에서 작업한다. 필요한 파일만 읽는다.
- 사용자와의 설명 및 주석은 한국어를 기본으로 하고, 코드 식별자는 영어로 작성한다.

## 폴더 구조
| 경로 | 내용 | 수정 |
| --- | --- | --- |
| `K-Drone/main.cpp`, `K-Drone/Common/` 등 하위 폴더 | C++ 코드 | 자유 |
| `K-Drone/qml/` | 디자인 화면과 C++를 잇는 QML | 자유 |
| `K-Drone/CMakeLists.txt`, `K-Drone/cmake/` | 빌드 정의 | 자유 |
| `Design/` | Qt Design Studio 프로젝트. QML, 이미지, 폰트만 둔다 | 디자인 요청이 있을 때만 |

- `K-Drone/` 아래의 `.h`, `.cpp`와 `K-Drone/qml/`의 `.qml`은 자동으로 빌드에 포함된다. 파일을 추가할 때 CMake를 수정하지 않는다. C++ 하위 폴더의 헤더는 `#include "Net/KLinkMonitor.h"`처럼 `K-Drone/` 기준 경로로 include한다. QML은 하위 폴더에 두어도 같은 모듈로 취급되므로 파일 이름이 겹치지 않게 한다.
- `Design/ControllerUI/`, `Design/ControllerUIContent/`의 파일은 자동으로 빌드에 포함된다. 폴더 이름은 QML 모듈 이름이므로 바꾸지 않는다.
- `Design/ControllerUI.qmlproject`의 `enableCMakeGeneration`은 `false`로 유지한다. 켜면 `Design/`에 C++와 CMake 파일이 다시 생긴다.
- 화면에 `QtQuick.Studio.*`(Studio Components, 전용 효과)를 쓰지 않는다. 앱에 포함되지 않아 실행에 실패한다. 도형은 `QtQuick.Shapes`, 폰트는 `FontLoader`를 쓴다.

### 화면과 로직
- `.ui.qml`에는 모양만 둔다. 로직과 C++ 타입 import를 넣지 않고, 바깥에서 쓸 것은 `property`나 `property alias`로 공개한다.
- 화면과 C++의 연결은 `K-Drone/qml/`에서 한다. C++ 로직은 화면을 모르게 작성한다.

## 코딩 컨벤션
컨트롤 서버(Pi5-ControlServer)와 같은 규칙을 쓴다. Qt 때문에 다른 부분은 "Qt 예외"에 적는다. C++20까지 사용한다.

### 이름 규칙
| 대상 | 규칙 | 예시 |
| --- | --- | --- |
| 네임스페이스 | `KDrone` 하나로 통합 | `namespace KDrone { ... }` |
| 변수·매개변수·멤버 변수 | camelCase, 접두사 없음 | `xPos`, `yPos`, `zPos` |
| bool | `is`, `has`, `can`으로 시작 | `isConnected` |
| 함수·멤버 함수 | PascalCase | `GetXPos()`, `SetSpeed()` |
| 이벤트 함수 | 함수 규칙 + `On` 접두사 | `OnLowBattery()`, `OnSignalLost()` |
| 클래스·구조체 | `K` + PascalCase | `KPoint`, `KMotor` |
| 상수 | 대문자 + SNAKE_CASE | `MAX_RETRY_COUNT`, `PI` |
| 모듈 파일 | 클래스명과 일치하는 `.h` / `.cpp` 짝 | `KMotor.h`, `KMotor.cpp` |

- 인덱스처럼 바로 의미가 보이는 숫자는 상수화하지 않는다. 의미가 드러나지 않는 숫자는 알아보기 쉬운 이름의 상수로 만든다.

### Qt 예외
- 시그널과 `Q_PROPERTY` 이름은 camelCase를 쓴다(`batteryChanged`). QML의 `on<Signal>` 핸들러가 이 형식을 기준으로 한다.
- QML 안에서 선언하는 함수도 camelCase를 쓴다. QML은 대문자로 시작하는 함수를 허용하지 않는다.
- Qt가 정한 이름을 재정의하는 함수(`rowCount`, `data` 등)는 그대로 두고 `override`를 붙인다.
- QObject 계열은 부모를 지정해 `new`로 만들고 해제는 Qt에 맡긴다. 부모가 있는 객체를 스마트 포인터로 중복 관리하지 않는다.
- 화면에 보이거나 Qt API에 넘기는 문자열은 `QString`을 쓴다.
- `SendMessage`, `GetMessage`처럼 Windows API 매크로와 겹치는 함수 이름은 피한다.

### 하지 말아야 할 것
- `new` / `delete`로 직접 동적 할당하지 않는다. `std::make_unique`, `std::make_shared`를 쓴다.
- `mutex`를 `lock()` / `unlock()`으로 직접 다루지 않는다. 중괄호 블록 안에 `std::scoped_lock`을 선언한다.
- `NULL`, `0`을 널 포인터로 쓰지 않는다. `nullptr`을 쓴다.
- 매크로 함수를 만들지 않는다. `inline`(또는 `constexpr`) 함수를 쓴다. 상수도 매크로보다 `const` / `constexpr`을 우선한다.
- `typedef struct`를 쓰지 않는다. `struct KPoint { ... };`로 선언한다.
- `auto`를 남발하지 않는다. 누가 봐도 타입을 추적할 수 있을 때(범위 기반 for, `make_unique` 결과, 반복자 등)만 쓴다.
- Wi-Fi 비밀번호 같은 접속 정보를 코드에 쓰지 않는다.

### 하면 좋은 것
- 값이 변하지 않는 변수와 매개변수, 멤버를 바꾸지 않는 멤버 함수에는 `const`를 붙인다.
- 컴파일 타임에 정해지는 값과 함수는 `constexpr`로 만든다.
- 헤더에는 그 헤더가 직접 쓰는 헤더만 include하고, 나머지는 소스 파일에서 include한다. 포인터·참조만 쓰면 전방 선언을 활용한다. (상호 참조 방지)
- 부모 클래스에는 `virtual` 소멸자를, 상속하지 않을 클래스에는 `final`을, 재정의 함수에는 `override`를 붙인다.
- 복사 생성자·복사 대입이 필요 없으면 `= delete`로 삭제한다. QObject 계열은 이미 막혀 있으므로 생략한다.
- 상황에 맞는 애트리뷰트를 쓴다. (`[[nodiscard]]`, `[[maybe_unused]]`, `[[fallthrough]]` 등)
- 템플릿에는 `concept` / `requires`로 제약을 건다.
- Qt와 무관한 문자열 조립은 `std::format`을 쓴다.
- 크기가 고정된 배열은 `std::array`, 가변 배열은 `std::vector`를 쓴다.

### 형식
- 헤더는 `#pragma once`를 사용한다. `.cpp` 파일에는 넣지 않는다.
- 들여쓰기는 공백 4칸, 중괄호는 여는/닫는 중괄호를 각각 독립된 줄에 둔다. 형식은 `.clang-format`을 따른다.
- 새로 작성하거나 수정하는 코드에만 적용하고, 관련 없는 기존 코드를 재포맷하지 않는다.

```cpp
// KLinkMonitor.h
#pragma once

#include <QObject>

namespace KDrone
{
constexpr int MAX_RETRY_COUNT = 3;

class KLinkMonitor final : public QObject
{
    Q_OBJECT

public:
    explicit KLinkMonitor(QObject* parent = nullptr);

    [[nodiscard]] bool CanRetry() const;

    void OnSignalLost();

signals:
    void linkLost();

private:
    int retryCount = 0;
};
} // namespace KDrone
```

## 통신·스레드 규칙
- UI 스레드를 동기 대기나 긴 작업으로 막지 않는다. 소켓은 Qt의 비동기 시그널 방식을 우선하고, 스레드는 꼭 필요할 때만 만든다.
- 다른 스레드의 결과는 queued 시그널/슬롯으로 UI에 넘긴다. 직접 공유하는 데이터는 `std::mutex` + `std::scoped_lock` 또는 `std::atomic`으로 보호하고, 락을 잡은 채로 블로킹 I/O나 긴 연산을 하지 않는다.
- Qt를 쓰지 않는 스레드는 `std::jthread`와 `std::stop_token`으로 만들고 종료한다. `detach()`하지 않는다.
- 대기는 바쁜 루프 대신 `QTimer`나 `std::condition_variable`을 쓴다. 시간 값은 `std::chrono` 타입으로 다룬다.
- OS 자원은 RAII 클래스로 감싸 소멸자에서 해제한다.
- 드론으로 나가는 제어 명령에 영향을 주는 변경은 초기값과 오류·통신 두절 시 안전 상태를 확인한다.

## 최소 구현 원칙 — Ponytail 기반
공식 원칙: https://github.com/DietrichGebert/ponytail/blob/main/AGENTS.md
이 문서는 프로젝트용 요약 규칙이며 플러그인 설치나 훅·명령어 활성화를 의미하지 않는다.

- 요구사항을 완전히 만족하는 가장 작은 변경을 선택한다. 요청하지 않은 기능, 미래용 옵션, 래퍼, 추상화 계층은 추가하지 않는다.
- 기존 프로젝트 구현 → C++ 표준 라이브러리·Qt → 필요한 최소 직접 구현 순서로 검토한다. 몇 줄을 줄이려고 의존성을 추가하지 않는다.
- 줄 수보다 가독성과 정확성을 우선한다. 난해한 한 줄 표현, 템플릿·매크로 남용, 의미 없는 축약을 피한다.
- 변경 전에 호출부와 영향을 받는 코드를 검색한다. 공통 원인을 한 곳에서 고치고 필요한 연결부까지 완료한다.
- 입력 검증, 오류 처리, 타임아웃, 페일세이프(통신 두절 시 동작 등), 스레드 안전성은 간결화를 이유로 제거하지 않는다.
- 주석은 코드로 드러나지 않는 이유를 짧게 설명한다. 알려진 임시 제약은 `shortcut: <제약>, <개선이 필요한 조건>`으로 기록한다.
- 검색은 `rg`(없으면 `grep -rn`)로 범위를 좁히고, 이미 확인한 내용을 불필요하게 다시 읽지 않는다. 문서·로그·답변은 필요한 정보 위주로 유지한다.

## 빌드와 검증
```
cd K-Drone
cmake --preset windows
cmake --build --preset windows
```

- Jetson에서는 `linux` 프리셋을 쓴다.
- 코드를 바꾸면 빌드하고, 화면이나 QML을 바꾸면 실행해서 QML 오류가 없는지도 확인한다. 새 경고를 남기지 않는다(`-Wall -Wextra -Wpedantic`). 문서만 바꾼 경우 생략해도 된다.
- Jetson이나 드론에서만 확인할 수 있는 항목은 보고에 명시한다.
- 사용자 변경을 보존하고, 완료 전에 diff로 작업 범위 밖 변경이 없는지 살핀다.
- 커밋 메시지는 `[feat] 내용` 형식의 한국어로 쓴다. 태그는 `feat`, `fix`, `refactor`, `build`, `chore`를 쓴다.
- 결과는 변경 내용과 검증 결과를 간결하게 보고한다. 확인하지 못한 동작과 실제 남은 제약이 있으면 명시한다.
