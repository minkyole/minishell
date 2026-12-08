# minishell

> 42 Seoul · bash를 본뜬 작은 셸 (C) · 팀 프로젝트

프롬프트에서 명령어를 입력받아 파싱하고 실행하는 셸입니다.
프로세스 생성, 파일 디스크립터, 파이프, 시그널을 직접 다룹니다.

## 주요 기능

- **파싱**: 따옴표(`'`, `"`) 처리, 토큰 분리, 환경 변수(`$VAR`)와 종료 상태(`$?`) 확장
- **파이프**: `cmd1 | cmd2 | ...` 여러 단계 파이프라인
- **리다이렉션**: `<`, `>`, `>>`, `<<`(heredoc)
- **실행**: `PATH`에서 실행 파일을 찾아 `fork` + `execve`
- **빌트인**: `echo -n`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- **시그널**: `Ctrl-C`, `Ctrl-D`, `Ctrl-\`를 bash처럼 처리
- **히스토리**: `readline` / `add_history`

## 빌드 및 실행

```bash
make
./minishell
```

> `readline` 라이브러리가 필요합니다.

## 구조

| 파일 | 역할 |
|---|---|
| `input_parser*.c`, `parser_cut*.c` | 입력 분리와 토큰화 |
| `parser_expend*.c` | 환경 변수와 `$?` 확장 |
| `type_branding*.c` | 토큰 종류 판별 (명령어, 파이프, 리다이렉션) |
| `pipex*.c`, `fork.c`, `execve.c` | 파이프라인 구성과 명령 실행 |
| `heredoc_excuting_manager.c` | heredoc 처리 |
| `builtin_*.c` | 빌트인 명령 |
| `environ_manager*.c` | 환경 변수 관리 |
| `circular_doubly_linked_list_*.c` | 토큰과 환경 변수를 담는 원형 이중 연결 리스트 |
