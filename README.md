<div align="center">

# 🐚 minishell

**As beautiful as a shell**

![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=white)
![readline](https://img.shields.io/badge/readline-4EAA25?style=for-the-badge&logo=gnubash&logoColor=white)
![Unix](https://img.shields.io/badge/Unix-555555?style=for-the-badge&logo=linux&logoColor=white)
![42 Seoul](https://img.shields.io/badge/42_Seoul-000000?style=for-the-badge&logo=42&logoColor=white)

*bash를 본뜬 작은 셸 · 팀 프로젝트*

</div>

---

## 📖 소개

프롬프트에서 명령어를 입력받아 **파싱 → 확장 → 실행**하는 셸입니다.
프로세스 생성, 파일 디스크립터, 파이프, 시그널을 시스템 콜로 직접 다룹니다.

```bash
echo "Hello, $USER" | cat -e > out.txt
ls -l | grep .c | wc -l
echo $?
```

## 🙋 내가 맡은 부분

2인 팀에서 **입력 파싱과 명령 실행(파이프 · 리다이렉션 · heredoc)**을 맡았습니다.

| | 영역 | 내가 한 일 |
|:---:|---|---|
| 🔤 | **파싱** | 메타문자 기준 토큰화, 따옴표 처리, 토큰 결합, 리다이렉션 타입 지정 |
| 💲 | **확장** | `$VAR` · `$?` 확장, 확장 후 공백 기준 분리 · 병합, 종료 코드 처리 |
| 🔗 | **실행** | 파이프와 `fork` · `execve`, `PATH`가 없을 때 처리, 파이프 · 명령 개수 검증 |
| ↪️ | **리다이렉션** | `<` `>` `>>`, 빌트인 명령의 리다이렉션 |
| 📝 | **heredoc** | `<<` 구현, 리미터의 따옴표 · `$` 처리 |
| ⚠️ | **오류 처리** | 에러 메시지 표준 에러 출력, 메모리 누수 수정 |

> 팀원은 빌트인 명령과 환경 변수 관리를 주로 맡았습니다.

## ✨ 주요 기능

| | 기능 | 내용 |
|:---:|---|---|
| 🔤 | **따옴표** | `'...'`는 그대로, `"..."`는 변수 확장 |
| 💲 | **확장** | 환경 변수 `$VAR`, 종료 상태 `$?` |
| 🔗 | **파이프** | `cmd1 \| cmd2 \| ...` 여러 단계 |
| ↪️ | **리다이렉션** | `<` `>` `>>` `<<`(heredoc) |
| ⚙️ | **실행** | `PATH` 탐색 후 `fork` + `execve` |
| 🧰 | **빌트인** | `echo -n` `cd` `pwd` `export` `unset` `env` `exit` |
| 🛑 | **시그널** | `Ctrl-C` `Ctrl-D` `Ctrl-\`를 bash처럼 처리 |
| 📜 | **히스토리** | `readline` / `add_history` |

## 🔁 실행 흐름

```mermaid
%%{init: {"flowchart": {"htmlLabels": false}} }%%
flowchart TD
    A[readline 입력] --> B[토큰 분리 ·<br/>따옴표 처리]
    B --> C["변수 확장 ($VAR, $?)"]
    C --> D[토큰 종류 판별]
    D --> E[heredoc 처리]
    E --> F{빌트인 단독?}
    F -- 예 --> G[현재<br/>프로세스에서<br/>실행]
    F -- 아니오 --> H[pipe + fork]
    H --> I[dup2로 입출력<br/>연결]
    I --> J[execve]
    G --> K["종료 상태 저장 ($?)"]
    J --> K
    K --> A
```

## 🚀 빌드 및 실행

```bash
make
./minishell
```

> 📦 `readline` 라이브러리가 필요합니다. (Makefile 기본 경로: `/usr/local/lib`)

## 🗂️ 구조

<details>
<summary><b>파일별 역할 보기</b></summary>

| 파일 | 역할 |
|---|---|
| `input_parser*.c`, `parser_cut*.c` | 입력 분리와 토큰화 |
| `parser_expend*.c` | 환경 변수와 `$?` 확장 |
| `type_branding*.c` | 토큰 종류 판별 (명령, 파이프, 리다이렉션) |
| `pipex*.c`, `fork.c`, `execve.c` | 파이프라인 구성과 명령 실행 |
| `heredoc_excuting_manager.c` | heredoc 처리 |
| `builtin_*.c` | 빌트인 명령 |
| `environ_manager*.c` | 환경 변수 관리 |
| `circular_doubly_linked_list_*.c` | 토큰과 환경 변수를 담는 원형 이중 연결 리스트 |

</details>
