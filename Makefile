# Contributor entry points. Everything wraps the documented `uv run --frozen`
# commands in docs/build.md; there is no second behavior here.
UV ?= uv
FILE ?= tests
export LC_ALL := C
export TZ := UTC
export PYTHONHASHSEED := 0
# Pin the compile runner clock like gate.sh/CMake: an inherited
# REBREW_RUNNER=wine/host backend stamps direct `rebrew test` objects
# from the caller's clock, so the same tree measures differently per shell.
# Pinned rebrew rejects SOURCE_DATE_EPOCH with wibo (only the wine clock
# honours it), so no epoch is exported here; wine link steps set their
# reference PE timestamp explicitly.
export REBREW_RUNNER := wibo
_SDE_NONDIGITS := $(shell printf '%s' '$(SOURCE_DATE_EPOCH)' | tr -d '0-9')
ifneq ($(_SDE_NONDIGITS),)
$(error SOURCE_DATE_EPOCH must be a non-negative integer, got '$(SOURCE_DATE_EPOCH)')
endif
unexport SOURCE_DATE_EPOCH

.PHONY: help setup setup-python test test-file coverage lint fmt-check fmt-c-check hooks check
help: ## List targets
	@grep -E '^[a-zA-Z0-9_.-]+:.*## ' $(MAKEFILE_LIST) | sed 's/:.*## / -- /'

setup: ## Create the pinned dev environment (--extra dev + cmake-lint cache) and install git hooks; also requires docker+unshare+cmake(3.21+)/llvm-ar/7z/cabextract/wine+mingw and the sibling recompile-toolchains checkout (native builds; for the Python loop only, `make setup-python` skips these)
	@command -v $(UV) >/dev/null 2>&1 || { echo "uv not found: install uv (https://docs.astral.sh/uv/), then re-run 'make setup'" >&2; exit 1; }
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: sudo apt-get install pre-commit clang clang-format clang-tidy shellcheck, then re-run 'make setup'" >&2; exit 1; }
	@for tool in git clang-format clang-tidy shellcheck; do command -v $$tool >/dev/null 2>&1 || { echo "$$tool not found: sudo apt-get install git clang clang-format clang-tidy shellcheck, then re-run 'make setup'" >&2; exit 1; }; done
	@command -v docker >/dev/null 2>&1 || { echo "docker not found: sudo apt-get install docker.io, then re-run 'make setup' (native builds need it; for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; }
	@docker info >/dev/null 2>&1 || { echo "docker daemon not reachable: start docker or add your user to the docker group, then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; }
	@command -v unshare >/dev/null 2>&1 || { echo "unshare not found: sudo apt-get install util-linux, then re-run 'make setup' (unshare compiler backend; for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; }
	@unshare --user --map-root-user true >/dev/null 2>&1 || { echo "unshare backend unavailable: 'unshare --user --map-root-user true' failed; see docs/build.md#prerequisites, then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; }
	@command -v cmake >/dev/null 2>&1 || { echo "cmake not found: sudo apt-get install cmake (CMake 3.21+ required, see CMakeLists.txt), then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; }
	@ver=$$(cmake --version 2>/dev/null | sed -n 's/^cmake version \([0-9][0-9]*\)\.\([0-9][0-9]*\).*/\1.\2/p' | head -n 1); maj=$${ver%%.*}; min=$${ver##*.}; case "$$ver" in '') echo "cmake version could not be parsed (3.21+ required, see CMakeLists.txt): run 'cmake --version', then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this)" >&2; exit 1;; esac; if [ "$${maj:-0}" -lt 3 ] || { [ "$${maj:-0}" -eq 3 ] && [ "$${min:-0}" -lt 21 ]; }; then echo "cmake $$ver too old (3.21+ required, see CMakeLists.txt): upgrade cmake, then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this)" >&2; exit 1; fi
	@for tool in llvm-ar 7z cabextract wine i686-w64-mingw32-gcc; do command -v $$tool >/dev/null 2>&1 || { echo "$$tool not found: sudo apt-get install llvm p7zip-full cabextract wine gcc-mingw-w64-i686, then re-run 'make setup' (for the Python loop only, 'make setup-python' skips this); see docs/build.md#prerequisites" >&2; exit 1; }; done
	@tc="$${REBREW_TOOLCHAINS_DIR:-$$PWD/../recompile-toolchains}"; [ -d "$$tc" ] || { echo "recompile-toolchains checkout not found at $$tc: clone https://github.com/maci0/recompile-toolchains into ../recompile-toolchains and check out 76a3dced0a44424c271df63cefc78dd10a918e8e (or set REBREW_TOOLCHAINS_DIR), then re-run 'make setup' (native toolchain builds need it; for the Python loop only, 'make setup-python' skips this); see docs/build.md#prepare-compiler-images" >&2; exit 1; }; head=$$(git -C "$$tc" rev-parse HEAD 2>/dev/null || true); [ "$$head" = "76a3dced0a44424c271df63cefc78dd10a918e8e" ] || { echo "recompile-toolchains checkout at $$tc is at $${head:-unknown}, not pinned 76a3dced0a44424c271df63cefc78dd10a918e8e: run 'git -C $$tc checkout 76a3dced0a44424c271df63cefc78dd10a918e8e', then re-run 'make setup' (native toolchain builds need the pinned recipes; for the Python loop only, 'make setup-python' skips this); see docs/build.md#prepare-compiler-images" >&2; exit 1; }
	$(UV) sync --frozen --extra dev
	$(UV) run --frozen rebrew --version
	@$(UV) tool run --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version >/dev/null 2>&1 || { echo "cmake-lint cache warm-up failed (needs network once): re-run 'make setup' online; the hook runs uvx --offline and fails cold" >&2; exit 1; }
	@pre-commit install || { echo "pre-commit install failed (core.hooksPath set? git config --unset-all core.hooksPath, then re-run 'make setup')" >&2; exit 1; }
	@install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)" || { echo "pre-push hook install failed" >&2; exit 1; }

setup-python: ## Python-only loop (make test/lint): dev sync + cmake-lint cache + hooks, no docker/unshare/cmake/toolchain probes (native builds still need them; clang-format/clang-tidy are staged-hook tools, named at commit time)
	@command -v $(UV) >/dev/null 2>&1 || { echo "uv not found: install uv (https://docs.astral.sh/uv/), then re-run 'make setup-python'" >&2; exit 1; }
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: sudo apt-get install pre-commit shellcheck, then re-run 'make setup-python'" >&2; exit 1; }
	@for tool in git shellcheck; do command -v $$tool >/dev/null 2>&1 || { echo "$$tool not found: sudo apt-get install git shellcheck, then re-run 'make setup-python'" >&2; exit 1; }; done
	$(UV) sync --frozen --extra dev
	$(UV) run --frozen rebrew --version
	@$(UV) tool run --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version >/dev/null 2>&1 || { echo "cmake-lint cache warm-up failed (needs network once): re-run 'make setup-python' online; the hook runs uvx --offline and fails cold" >&2; exit 1; }
	@pre-commit install || { echo "pre-commit install failed (core.hooksPath set? git config --unset-all core.hooksPath, then re-run 'make setup-python')" >&2; exit 1; }
	@install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)" || { echo "pre-push hook install failed" >&2; exit 1; }

test: ## Run the script tests (whole suite in parallel, or FILE=tests/test_gate.py for one file/test, serially)
	@$(UV) run --no-sync --frozen --extra dev python -c "import importlib.util as u; raise SystemExit(0 if u.find_spec('pytest') else 1)" 2>/dev/null || { echo "dev environment missing (pytest not installed): run 'make setup-python' first (or 'make setup' for native builds)" >&2; exit 1; }
	@if [ "$(FILE)" = "tests" ]; then $(UV) run --no-sync --frozen --extra dev pytest -q $(FILE); else $(UV) run --no-sync --frozen --extra dev pytest -q -n 0 $(FILE); fi

test-file: test ## Alias for `make test FILE=...` (see docs/build.md)

coverage: ## Run the script tests under slipcover (line coverage of scripts/; scripts the tests run as subprocesses are not traced)
	@$(UV) run --no-sync --frozen --extra dev python -c "import importlib.util as u; raise SystemExit(0 if u.find_spec('slipcover') else 1)" 2>/dev/null || { echo "dev environment missing (slipcover not installed): run 'make setup-python' first" >&2; exit 1; }
	$(UV) run --no-sync --frozen --extra dev python -m slipcover --source scripts --skip-covered -m pytest -q $(FILE)

lint: ## Run the whole-tree checks: ruff, black --check, ty, c89 hygiene, gate-configs parse (incl. clang-tidy probe), bash -n/shellcheck, cmake-lint (clang-format/no-library-code stay staged-only; shellcheck + gate-configs also run in scripts/gate.sh)
	@$(UV) run --no-sync --frozen --extra dev python -c "import importlib.util as u; raise SystemExit(0 if u.find_spec('ruff') else 1)" 2>/dev/null || { echo "dev environment missing (dev tools not installed): run 'make setup-python' first (or 'make setup' for native builds)" >&2; exit 1; }
	@missing=0; for tool in shellcheck pre-commit; do command -v $$tool >/dev/null 2>&1 || { echo "$$tool not found -- sudo apt-get install $$tool, then re-run 'make lint'" >&2; missing=1; }; done; test $$missing -eq 0
	$(UV) run --no-sync --frozen --extra dev ruff check scripts tests
	$(UV) run --no-sync --frozen --extra dev black --check scripts tests
	$(UV) run --no-sync --frozen --extra dev ty check scripts tests --error-on-warning
	$(UV) run --no-sync --frozen python scripts/check_c89_hygiene.py --check
	$(UV) run --no-sync --frozen python scripts/check_gate_configs.py
	@for sh in scripts/gate.sh .githooks/pre-push; do bash -n "$$sh" || exit 1; done
	@if command -v shellcheck >/dev/null 2>&1; then shellcheck --shell=bash --enable=check-extra-masked-returns scripts/gate.sh && shellcheck --shell=sh --enable=check-extra-masked-returns .githooks/pre-push; else echo "shellcheck not found -- sudo apt-get install shellcheck (bash -n above is not shellcheck)"; exit 1; fi
	@if command -v pre-commit >/dev/null 2>&1; then pre-commit run cmake-lint --all-files; else echo "pre-commit not found: sudo apt-get install pre-commit clang clang-format clang-tidy shellcheck"; exit 1; fi

fmt-check: ## Check Python formatting (black)
	@$(UV) run --no-sync --frozen --extra dev python -c "import importlib.util as u; raise SystemExit(0 if u.find_spec('black') else 1)" 2>/dev/null || { echo "dev environment missing (black not installed): run 'make setup-python' first (or 'make setup' for native builds)" >&2; exit 1; }
	$(UV) run --no-sync --frozen --extra dev black --check scripts tests

fmt-c-check: ## Check C/C++ formatting on files changed vs HEAD (same clang-format the commit hook runs staged; whole tree is intentionally unformatted)
	@command -v clang-format >/dev/null 2>&1 || { echo "clang-format not found: sudo apt-get install clang-format, then re-run 'make fmt-c-check'" >&2; exit 1; }
	@tmp=$$(mktemp); trap 'rm -f "$$tmp"' EXIT; \
	git diff --no-renames HEAD --name-only -z --diff-filter=d -- '*.c' '*.cpp' '*.h' > "$$tmp" 2>/dev/null || exit 1; \
	git ls-files --others --exclude-standard -z -- '*.c' '*.cpp' '*.h' >> "$$tmp" 2>/dev/null || exit 1; \
	if [ ! -s "$$tmp" ]; then echo "fmt-c-check: no C/C++ files changed vs HEAD -- nothing to check"; exit 0; fi; \
	printf 'fmt-c-check:'; tr '\0' ' ' < "$$tmp" | sed 's/^/ /'; echo; \
	xargs -0 -r clang-format --style=file --dry-run --Werror < "$$tmp"

check: lint fmt-c-check test ## Local verification: make lint + fmt-c-check (changed C files, same clang-format as the commit hook) + make test (no native gate; scripts/gate.sh needs original/ + toolchain images). Staged-only hooks clang-tidy/no-library-code are NOT in make check (host clang-tidy cannot parse most MSVC-targeted TUs; no-library-code needs original/ + toolchain images) and rely on the commit hooks; clang-format moved here because fmt-c-check already scopes it to changed files

hooks: ## Install pre-commit + pre-push hooks
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: sudo apt-get install pre-commit clang clang-format clang-tidy shellcheck"; exit 1; }
	@for tool in git clang-format clang-tidy shellcheck; do command -v $$tool >/dev/null 2>&1 || { echo "$$tool not found: sudo apt-get install git clang clang-format clang-tidy shellcheck, then re-run 'make hooks'" >&2; exit 1; }; done
	pre-commit install
	install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)"
