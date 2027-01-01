#!/usr/bin/env sh
set -eu

usage(){
  printf '%s\n' \
    "Usage: ./sh <command> [mode]" \
    "" \
    "Commands:" \
    "  fmt              Format source *.c, *.h files" \
    "  sync             Initialize and update Git-submodules" \
    "  build debug      Strict debug compilation" \
    "  build release    Strict optimized compilation"
}

fmt(){
  if ! command -v clang-format >/dev/null 2>&1; then
    echo "error: clang-format not found" >&2
    exit 1
  fi

cat << 'EOF' > .clang-format
{
  Language: C,
  Standard: Latest,
  IndentWidth: 2,
  TabWidth: 2,
  UseTab: Never,
  ColumnLimit: 120,
  BreakBeforeBraces: Attach,
  PointerAlignment: Left,
  AlignOperands: AlignAfterOperator,
  MaxEmptyLinesToKeep: 1,
  IndentCaseLabels: true,
  AllowShortCaseLabelsOnASingleLine: true,
  AllowShortLoopsOnASingleLine: true,
  AllowShortIfStatementsOnASingleLine: AllIfsAndElse,
  AllowShortBlocksOnASingleLine: Always,
  AlignEscapedNewlines: Right,
  AlignAfterOpenBracket: Align,
  AllowShortFunctionsOnASingleLine: None,
  SpaceBeforeParens: Never,
  SpacesInParentheses: false,
  SpacesInSquareBrackets: false,
  SpacesInAngles: Never,
  ReflowComments: IndentOnly,
  AlignTrailingComments: {
    Kind: Always,
    OverEmptyLines: 2,
    AlignPPAndNotPP: true
  },
  IncludeBlocks: Merge,
  SortIncludes: {
    Enabled: true,
    IgnoreCase: true
  },
}
EOF

  find . \
    -type d -name .git -prune -o \
    -type f \( -name '*.c' -o -name '*.h' \) \
    -exec clang-format -i {} +

  rm .clang-format
  printf '%s\n' "[DONE] Formatting"
}

build(){
  mode="${1:-}"

  CC="clang"

  TARGET="syp"

  CFLAGS="
    -std=c23
    -Wall
    -Wextra
    -Werror
    -Wpedantic
    -Wconversion
    -Wsign-conversion
    -Wshadow
    -Wformat=2
    -Wformat-overflow
    -Wformat-truncation
    -Wformat-signedness
    -Wformat-security
    -Wformat-nonliteral
    -Wundef
    -Wswitch-enum
    -Wstrict-prototypes
    -Wmissing-prototypes
    -fno-common
    -fstack-protector-strong
    -fPIE
  "

  WARNINGS="
    -Wextra-semi
    -Wnewline-eof
    -Wdocumentation
    -Wunreachable-code
    -Wunused
    -Wnull-dereference
    -Wimplicit-fallthrough
    -Wloop-analysis
    -Wtautological-compare
    -Wempty-body
    -Wlogical-op-parentheses
    -Wbitwise-op-parentheses
    -Wcomma
    -Wconditional-uninitialized
    -Wuninitialized
    -Wcast-qual
    -Wcast-align
    -Wcast-function-type
    -Wdouble-promotion
    -Wfloat-equal
    -Wenum-conversion
    -Wimplicit-int-conversion
    -Wpointer-arith
    -Wvla
    -Wcovered-switch-default
    -Wmisleading-indentation
    -Wdangling-else
    -Wduplicate-enum
    -Wduplicate-decl-specifier
    -Wreserved-identifier
    -Wreserved-macro-identifier
    -Wstrict-aliasing
    -Wbad-function-cast
    -Wmissing-variable-declarations
    -Wmissing-noreturn
    -Wdeprecated
    -Wdeprecated-declarations
  "

  EXTREMEWARNINGS="
    -Wunsafe-buffer-usage
  "

  LDFLAGS="
    -fuse-ld=lld
  "

  if [ "$(uname)" = "Linux" ]; then
      LDFLAGS="
        -pie
        -Wl,-z,relro
        -Wl,-z,now
        -Wl,-z,noexecstack
        -Wl,--gc-sections
      "
  fi

  DEBUG_CFLAGS="
    -Og
    -g3
    -fno-omit-frame-pointer
    -fsanitize=address,undefined,integer
    -fno-sanitize-recover=all
    -ftrivial-auto-var-init=pattern
    -DDBG
  "

  DEBUG_LDFLAGS="
    -fsanitize=address,undefined,integer
  "

  RELEASE_CFLAGS="
    -O2
    -flto
    -U_FORTIFY_SOURCE
    -D_FORTIFY_SOURCE=3
    -DNDEBUG
    -ffunction-sections
    -fdata-sections
    -march=native
    -mtune=native
  "
  RELEASE_LDFLAGS="
    -flto
  "

  case "$mode" in
    debug)
      mode_cflags="$DEBUG_CFLAGS"
      mode_ldflags="$DEBUG_LDFLAGS"
      ;;
    release)
      mode_cflags="$RELEASE_CFLAGS"
      mode_ldflags="$RELEASE_LDFLAGS"
      ;;
    *)
      usage >&2
      exit 1
      ;;
  esac

  if [ "$mode" = "release" ]; then
    BUILD_NAME="${2:-${TARGET}}"
  else
    BUILD_NAME="${2:-${TARGET}-${mode}}"
  fi

  LDLIBS=""

  SRC="
    lib/str.c
    src/cli.c
    src/main.c
    src/query.c
  "

  GIT_HASH=$(git diff --quiet && git diff --cached --quiet && git rev-parse --short HEAD || echo "localbuild")
  BUILD_DATE=$(date +%s%3N)

  # shellcheck disable=SC2086
  "$CC" \
    $CFLAGS \
    -DSYP_BUILD_HASH="\"${GIT_HASH}.${BUILD_DATE}\"" \
    $WARNINGS \
    $mode_cflags \
    $SRC \
    $LDFLAGS \
    $mode_ldflags \
    $LDLIBS \
    -o "$BUILD_NAME"

  echo "[+] $(pwd)/$BUILD_NAME"
}

case "${1:-}" in
  sync)
    git submodule update --init --recursive
  ;;
  fmt)
    [ "$#" -eq 1 ] || {
      usage >&2
      exit 1
    }
    fmt
  ;;
  build)
    case "$#" in
      1)
        build debug
        build release
        ;;
      2)
        build "$2"
        ;;
      *)
        usage >&2
        exit 1
        ;;
    esac
  ;;
  *)
    usage >&2
    exit 1
  ;;
esac
