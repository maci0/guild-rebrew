# Contributor entry points. Everything wraps the documented `uv run --frozen`
# commands in docs/build.md; there is no second behavior here.
UV ?= uv
FILE ?= tests

.PHONY: help setup test test-one lint fmt-check hooks
help: ## List targets
	@grep -E '^[a-zA-Z0-9_.-]+:.*## ' $(MAKEFILE_LIST) | sed 's/:.*## / -- /'

setup: ## Create the pinned dev environment and install git hooks
	$(UV) sync --frozen --extra dev
	$(UV) run --frozen rebrew --version
	@command -v pre-commit >/dev/null 2>&1 && pre-commit install || echo "pre-commit not found: apt-get install pre-commit clang clang-format clang-tidy"
	@install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)" 2>/dev/null || true

test: ## Run the script tests (whole suite, or FILE=tests/test_gate.py for one file)
	$(UV) run --frozen --extra dev pytest -q $(FILE)

lint: ## Run the local checks CI-style: ruff, black --check, mypy, cmake-lint
	$(UV) run --frozen --extra dev ruff check scripts tests
	$(UV) run --frozen --extra dev black --check scripts tests
	$(UV) run --frozen --extra dev mypy scripts tests
	@command -v pre-commit >/dev/null 2>&1 && pre-commit run cmake-lint --all-files || echo "pre-commit not found, skipping cmake-lint (see docs/build.md)"

fmt-check: ## Check Python formatting (black)
	$(UV) run --frozen --extra dev black --check scripts tests

hooks: ## Install pre-commit + pre-push hooks
	@command -v pre-commit >/dev/null 2>&1 || { echo "pre-commit not found: apt-get install pre-commit clang clang-format clang-tidy"; exit 1; }
	pre-commit install
	install -m 755 .githooks/pre-push "$$(git rev-parse --git-path hooks/pre-push)"
