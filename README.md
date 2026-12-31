# ControllerUI
UI Using the Qt Quick


## 구조

- `Design/`: 디자인(QML, 이미지, 폰트). Qt Design Studio에서 `Design/ControllerUI.qmlproject`를 엽니다.
- `K-Drone/`: 코드. CMake, C++ 로직, 화면과 로직의 연결을 둡니다.
  - `main.cpp`, `Common/` 등: C++
  - `qml/Main.qml`: 디자인 화면을 띄우고 로직에 연결하는 곳

## 빌드

Qt 6.8 이상이 필요합니다. Windows는 `windows`, Jetson은 `linux` 프리셋을 씁니다.

```
cd K-Drone
cmake --preset windows
cmake --build --preset windows
cmake --install ../build/windows
```

`cmake --install`은 Qt 라이브러리와 QML 모듈을 `build/windows/dist`에 모읍니다. 이 폴더만 복사하면 Qt가 없는 PC에서도 실행됩니다.
