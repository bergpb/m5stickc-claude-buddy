# Wi-Fi by default. For USB: make deploy DEVICE=/dev/ttyUSB0
DEVICE ?= m5stick-claude.local
# Your options, if you have them (see local.yaml.example)
CONFIG ?= $(firstword $(wildcard local.yaml) m5stick.yaml)

.DEFAULT_GOAL := help
.PHONY: help check test build deploy logs script hooks broker-secret broker-diff broker-apply

help: ## Show this list
	@awk -F ':.*## ' '/^[a-z-]+:.*## / {printf "  %-13s %s\n", $$1, $$2}' Makefile

check: ## Validate the firmware config and the scripts
	@out=$$(esphome config $(CONFIG) 2>&1) || { echo "$$out"; exit 1; }; echo "$(CONFIG): ok"
	@bash -n claude-stick.sh && echo "claude-stick.sh: syntax ok"
	@bash -n broker-secret.sh && echo "broker-secret.sh: syntax ok"
	@if command -v shellcheck >/dev/null; then shellcheck -S warning claude-stick.sh broker-secret.sh && echo "shellcheck: ok"; \
	else echo "shellcheck: SKIPPED (not installed)"; fi

test: ## Run the tests (nothing is sent to the device or the broker)
	@bash tests/config_test.sh
	@bash tests/hooks_test.sh
	@command -v $(CXX) >/dev/null || { echo "buddy.h: NOT TESTED. Install the compiler: sudo dnf install gcc-c++ libasan libubsan, or sudo apt install g++"; exit 1; }
	@t=$$(mktemp) && $(CXX) -std=c++20 -O1 -Wall -Wno-format-truncation -fsanitize=address,undefined -fno-sanitize-recover -o $$t tests/buddy_test.cpp && $$t; r=$$?; rm -f $$t; exit $$r

build: check ## Compile the firmware without uploading
	esphome compile $(CONFIG)

deploy: check ## Compile, upload to DEVICE and show the logs
	esphome run $(CONFIG) --device $(DEVICE)

logs: ## Show the logs from DEVICE
	esphome logs $(CONFIG) --device $(DEVICE)

script: ## Update the installed copy of claude-stick.sh
	bash -n claude-stick.sh
	install -m 755 claude-stick.sh ~/.claude/

hooks: script ## First setup: also register the hooks (replaces your statusLine)
	~/.claude/claude-stick.sh install

broker-secret: ## Create random MQTT passwords (ROTATE=1 replaces them)
	bash broker-secret.sh $(if $(ROTATE),--rotate)

broker-diff: ## Show what broker-apply would change
	kubectl diff -k kubernetes || [ $$? -eq 1 ]

broker-apply: ## Apply the MQTT broker to the cluster
	kubectl apply -k kubernetes
