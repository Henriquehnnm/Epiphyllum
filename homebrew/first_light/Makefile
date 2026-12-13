FIRST_LIGHT_PREVIEW := build-host/host-preview
FIRST_LIGHT_SMOKE := build-host/smoke-test

HOST_CC ?= cc
HOST_CFLAGS ?= -O2 -g
HOST_WARNFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Werror -Wshadow
BUILD_HOST := build-host

HOST_LIB_SRCS := $(filter-out src/platform_3ds.c, $(wildcard src/*.c))
HOST_PREVIEW_SRCS := $(HOST_LIB_SRCS) tools/host_preview.c
HOST_SMOKE_SRCS := $(HOST_LIB_SRCS) tests/smoke_test.c

HOST_PREVIEW_OBJS := $(HOST_PREVIEW_SRCS:%.c=$(BUILD_HOST)/%.o)
HOST_SMOKE_OBJS := $(HOST_SMOKE_SRCS:%.c=$(BUILD_HOST)/%.o)

.PHONY: all host-preview smoke-test run-preview photo-preview sanitize check clean 3dsx

all: host-preview smoke-test

sanitize:
	$(MAKE) clean
	$(MAKE) HOST_CFLAGS='-O1 -g -fsanitize=address,undefined' all

host-preview: $(FIRST_LIGHT_PREVIEW)

smoke-test: $(FIRST_LIGHT_SMOKE)
	$(FIRST_LIGHT_SMOKE)

run-preview: $(FIRST_LIGHT_PREVIEW)
	./$(FIRST_LIGHT_PREVIEW) build-host/frames

photo-preview: $(FIRST_LIGHT_PREVIEW)
	./$(FIRST_LIGHT_PREVIEW) photo build-host/photos

check: all smoke-test

$(FIRST_LIGHT_PREVIEW): $(HOST_PREVIEW_OBJS)
	$(HOST_CC) $(HOST_CFLAGS) $^ -o $@

$(FIRST_LIGHT_SMOKE): $(HOST_SMOKE_OBJS)
	$(HOST_CC) $(HOST_CFLAGS) $^ -o $@

$(BUILD_HOST)/%.o: %.c | $(BUILD_HOST)
	$(HOST_CC) $(HOST_CFLAGS) $(HOST_WARNFLAGS) -Isrc -c $< -o $@

$(BUILD_HOST):
	mkdir -p $(BUILD_HOST)/src $(BUILD_HOST)/tools $(BUILD_HOST)/tests

3dsx:
	tools/build_3dsx.sh

clean:
	rm -rf $(BUILD_HOST) build-3ds