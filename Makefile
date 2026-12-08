# Contributor entry points. Everything wraps the documented `uv run --frozen`
# commands in docs/build.md; there is no second behavior here.
UV ?= uv
FILE ?= tests
export LC_ALL := C
export TZ := UTC
export PYTHONHASHSEED := 0

.PHONY: help setup test test-file lint fmt-check hooks
help: ## List targets
	@grep -E '^[a-zA-Z0-9_.-]+:.*## ' $(MAKEFILE_LIST) | sed 's/:.*## / -- /'

setup: ## Create the pinned dev environment and install git hooks
	$(UV) sync --frozen --extra dev
	$(UV) run --frozen rebrew --version
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: apt-get install pre-commit clang clang-format clang-tidy" >&2; exit 1; }
	pre-commit install
	@install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)" || { echo "pre-push hook install failed" >&2; exit 1; }

test: ## Run the script tests (whole suite, or FILE=tests/test_gate.py for one file)
	$(UV) run --no-sync --frozen --extra dev pytest -q $(FILE)

test-file: test ## Alias for `make test FILE=...` (see docs/build.md)

lint: ## Run the whole-tree checks: ruff, black --check, ty, cmake-lint, c89 hygiene (clang-format/clang-tidy/no-library-code stay staged-only hooks)
	$(UV) run --no-sync --frozen --extra dev ruff check scripts tests
	$(UV) run --no-sync --frozen --extra dev black --check scripts tests
	$(UV) run --no-sync --frozen --extra dev ty check scripts tests
	$(UV) run --no-sync --frozen python scripts/check_c89_hygiene.py --check
	@if command -v shellcheck >/dev/null 2>&1; then shellcheck scripts/gate.sh .githooks/pre-push; fi
	@if command -v pre-commit >/dev/null 2>&1; then pre-commit run cmake-lint --all-files; else echo "pre-commit not found: apt-get install pre-commit clang clang-format clang-tidy"; exit 1; fi

fmt-check: ## Check Python formatting (black)
	$(UV) run --no-sync --frozen --extra dev black --check scripts tests

hooks: ## Install pre-commit + pre-push hooks
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: apt-get install pre-commit clang clang-format clang-tidy"; exit 1; }
	pre-commit install
	install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)"
