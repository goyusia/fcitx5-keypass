# fcitx5-keypass

지정된 키를 누르면 Fcitx5 입력기를 영어(`keyboard-us`)로 전환하고, 누른 키는 애플리케이션에 그대로 전달하는 확장입니다.

지원하는 키:

- Ctrl-B
- Escape

## Bazzite에서 빌드하기

`g++`, `make`, Fcitx5 Flatpak이 설치된 상태에서 저장소 디렉터리로 이동한 뒤 실행합니다.

```sh
make
```

설치된 Flatpak의 헤더와 라이브러리를 사용해 `build/libkeypass.so`를 만듭니다. 기본 경로는 x86_64 시스템에 설치된 `org.fcitx.Fcitx5`를 가리킵니다. 다른 경로에 설치되어 있다면 `FCITX_PREFIX`에 해당 설치의 `files` 디렉터리를 지정하세요.

```sh
make FCITX_PREFIX=/path/to/fcitx/files
```

## 설치하기

```sh
make install
```

필요하면 먼저 빌드한 뒤 Fcitx Flatpak 전용 데이터 폴더에 라이브러리와 애드온 설정을 설치합니다. 설치 경로는 이 PC의 `/home/goyusia/.var/app/org.fcitx.Fcitx5/data`로 고정되어 있습니다. 다른 계정에서 사용하려면 Makefile의 `FCITX_DATA_HOME`과 `keypass.conf`의 `Library` 경로를 함께 수정해야 합니다.

설치 또는 제거 후 Fcitx를 다시 시작합니다.

```sh
./scripts/restart-fcitx5.sh
```

스크립트는 `gdbus`를 사용합니다. 재시작이 동작하지 않으면 로그아웃 후 다시 로그인하세요.

기존 Fcitx 비활성화 단축키에 Ctrl-B 또는 Escape가 등록되어 있다면 해당 항목을 제거해야 키가 앱에 전달됩니다.

## 제거하기

```sh
make uninstall
```

설치한 라이브러리와 애드온 설정을 제거합니다. 실행 중인 확장을 완전히 해제하려면 Fcitx를 다시 시작해야 합니다. 별도로 변경한 Fcitx 단축키 설정은 자동으로 복원되지 않습니다.

이 확장은 Fcitx C++ API를 사용합니다. 호환성이 바뀌는 업데이트 후에는 대상 버전에 맞춰 다시 빌드해야 할 수 있습니다. 호스트에서 컴파일한 바이너리는 Flatpak 런타임의 라이브러리와도 호환되어야 합니다.

`diagnostics/integration.cpp`와 `diagnostics/probe.cpp`는 개발 중 사용한 진단 프로그램입니다. 기본 빌드는 확장만 만듭니다.
