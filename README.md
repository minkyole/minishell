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

| | 영⁠역 | 내⁠가 한 일 |
|:---:|---|---|
| 🔤 | **파⁠싱** | 메⁠타⁠문⁠자 기⁠준 토⁠큰⁠화, 따⁠옴⁠표 처⁠리, 토⁠큰 결⁠합, 리⁠다⁠이⁠렉⁠션 타⁠입 지⁠정 |
| 💲 | **확⁠장** | `$VAR` · `$?` 확⁠장, 확⁠장 후 공⁠백 기⁠준 분⁠리 · 병⁠합, 종⁠료 코⁠드 처⁠리 |
| 🔗 | **실⁠행** | 파⁠이⁠프⁠와 `fork` · `execve`, `PATH`가 없⁠을 때 처⁠리, 파⁠이⁠프 · 명⁠령 개⁠수 검⁠증 |
| ↪️ | **리⁠다⁠이⁠렉⁠션** | `<` `>` `>>`, 빌⁠트⁠인 명⁠령⁠의 리⁠다⁠이⁠렉⁠션 |
| 📝 | **heredoc** | `<<` 구⁠현, 리⁠미⁠터⁠의 따⁠옴⁠표 · `$` 처⁠리 |
| ⚠️ | **오⁠류 처⁠리** | 에⁠러 메⁠시⁠지 표⁠준 에⁠러 출⁠력, 메⁠모⁠리 누⁠수 수⁠정 |

> 팀원은 빌트인 명령과 환경 변수 관리를 주로 맡았습니다.

## ✨ 주요 기능

| | 기⁠능 | 내⁠용 |
|:---:|---|---|
| 🔤 | **따⁠옴⁠표** | `'...'`는 그⁠대⁠로, `"..."`는 변⁠수 확⁠장 |
| 💲 | **확⁠장** | 환⁠경 변⁠수 `$VAR`, 종⁠료 상⁠태 `$?` |
| 🔗 | **파⁠이⁠프** | `cmd1 \| cmd2 \| ...` 여⁠러 단⁠계 |
| ↪️ | **리⁠다⁠이⁠렉⁠션** | `<` `>` `>>` `<<`(heredoc) |
| ⚙️ | **실⁠행** | `PATH` 탐⁠색 후 `fork` + `execve` |
| 🧰 | **빌⁠트⁠인** | `echo -n` `cd` `pwd` `export` `unset` `env` `exit` |
| 🛑 | **시⁠그⁠널** | `Ctrl-C` `Ctrl-D` `Ctrl-\`를 bash처⁠럼 처⁠리 |
| 📜 | **히⁠스⁠토⁠리** | `readline` / `add_history` |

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

| 파⁠일 | 역⁠할 |
|---|---|
| `input_parser*.c`, `parser_cut*.c` | 입⁠력 분⁠리⁠와 토⁠큰⁠화 |
| `parser_expend*.c` | 환⁠경 변⁠수⁠와 `$?` 확⁠장 |
| `type_branding*.c` | 토⁠큰 종⁠류 판⁠별 (명⁠령, 파⁠이⁠프, 리⁠다⁠이⁠렉⁠션) |
| `pipex*.c`, `fork.c`, `execve.c` | 파⁠이⁠프⁠라⁠인 구⁠성⁠과 명⁠령 실⁠행 |
| `heredoc_excuting_manager.c` | heredoc 처⁠리 |
| `builtin_*.c` | 빌⁠트⁠인 명⁠령 |
| `environ_manager*.c` | 환⁠경 변⁠수 관⁠리 |
| `circular_doubly_linked_list_*.c` | 토⁠큰⁠과 환⁠경 변⁠수⁠를 담⁠는 원⁠형 이⁠중 연⁠결 리⁠스⁠트 |

</details>
