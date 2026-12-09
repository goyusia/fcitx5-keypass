#!/bin/sh
set -eu

can_restart=$(gdbus call --session --dest org.fcitx.Fcitx5 \
  --object-path /controller \
  --method org.fcitx.Fcitx.Controller1.CanRestart)

if [ "$can_restart" != '(true,)' ]; then
  echo '현재 Fcitx는 자체 재시작을 지원하지 않습니다. 로그아웃 후 다시 로그인하세요.' >&2
  exit 1
fi

gdbus call --session --dest org.fcitx.Fcitx5 \
  --object-path /controller \
  --method org.fcitx.Fcitx.Controller1.Restart
