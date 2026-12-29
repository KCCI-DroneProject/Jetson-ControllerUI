// Qt 6.8 이상이 Jenkins 이미지에 설치되어 있어야 한다 (Pi5-JenkinsServer Dockerfile).
// 단계 구성, 빌드 시점, 알림은 Pi5-JenkinsServer의 vars/kdronePipeline.groovy가 정한다.
@Library('kdrone') _

kdronePipeline(
    project: 'Jetson-ControllerUI',
    clean: ['build'],
    debug: '''
        cmake -S K-Drone -B build/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
        cmake --build build/Debug
    ''',
    release: '''
        cmake -S K-Drone -B build/Release -G Ninja -DCMAKE_BUILD_TYPE=Release
        cmake --build build/Release
        cmake --install build/Release
        tar -C build/Release -czf build/Release/ControllerUI.tar.gz dist
    ''',
    // Release의 배포 폴더(Qt 라이브러리 포함)를 압축한 파일. 압축해야 실행 권한이 남는다.
    upload: 'build/Release/ControllerUI.tar.gz',
    // moc, qmlcachegen 등 Qt가 생성한 코드의 경고는 뺀다.
    warningExcludes: ['.*/build/.*']
)
