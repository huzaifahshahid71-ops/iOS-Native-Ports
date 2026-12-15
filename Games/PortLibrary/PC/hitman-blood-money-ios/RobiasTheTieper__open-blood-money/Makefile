PYTHON ?= python3
CLANG_FORMAT ?= tools/third_party/venv/bin/clang-format
FORMATTED = git ls-files -z '*.c' '*.cpp' '*.h' '*.hpp' '*.inl'

.PHONY: help setup helpers extract docs docs-serve scaffold reference progress match match-fresh match-scripts iso verify-iso digests check-digests test format format-check drafts port-setup port port-test check-shaders port-windows-setup port-windows port-status
help:
	@echo 'make setup      Download the pinned compiler and build its Docker runtime'
	@echo 'make helpers    Install the pinned uv, Python 3.12 venv (rabbitizer) and m2c used by the diff tools'
	@echo 'make extract    Copy both executables out of the ISO and write the asm/ fallbacks INCLUDE_ASM assembles'
	@echo 'make docs       Build the documentation site into build/site (strict: a broken link fails)'
	@echo 'make docs-serve Serve the documentation site at http://127.0.0.1:8000 while you edit docs/'
	@echo 'make scaffold   Generate missing source/header scaffolds; preserve edits'
	@echo 'make reference  Verify the original ELF and extract ten function references'
	@echo 'make progress   Show verified game/IOI engine recovery; SDK and libraries excluded'
	@echo 'make match      Build every source unit and compare C/C++ and assembly bytes'
	@echo 'make match-fresh Recompile every unit, bypassing the verified object cache'
	@echo 'make match-scripts Build src/scripts/ and verify all 14 byte-identical .PS2 modules'
	@echo 'make iso        Compile C++, assemble original code, rebuild and compare the entire ISO'
	@echo 'make verify-iso Compare build/openbloodmoney.iso against the original without rebuilding'
	@echo 'make digests   Verify the build and 14 script modules against the disc, record tools/config/compiled-digests.json'
	@echo 'make check-digests Compile every unit and script without the disc and compare with the recorded digests'
	@echo 'make test       Test comparison failures, ELF parsing, and class behavior'
	@echo 'make format     Format every C/C++ file with the pinned clang-format (make helpers installs it)'
	@echo 'make format-check Fail when a C/C++ file is not formatted'
	@echo 'make drafts     Compile and score every NON_MATCHING draft'
	@echo 'make port-setup Install cmake, ninja and the pinned SDL3 for the native port under tools/third_party/port/'
	@echo 'make port       Configure and build the native port'
	@echo 'make port-test  Build the native port test targets and run ctest'
	@echo 'make check-shaders Regenerate the port shaders into a temp file and fail if the committed blob differs'
	@echo 'make port-status Compile every port game unit with the host clang and report failures'
	@echo 'make port-windows-setup Install zig and static SDL3, zlib and FFmpeg to cross-compile the port for Windows'
	@echo 'make port-windows Cross-compile build/port/windows/openbloodmoney.exe'

setup:
	$(PYTHON) tools/setup_toolchain.py

helpers:
	$(PYTHON) tools/setup_helpers.py

extract:
	$(PYTHON) tools/extract.py

docs:
	tools/third_party/venv/bin/mkdocs build --strict

docs-serve:
	tools/third_party/venv/bin/mkdocs serve

scaffold:
	$(PYTHON) tools/generate_sources.py

reference:
	$(PYTHON) tools/match.py reference

progress:
	$(PYTHON) tools/progress.py

match:
	$(PYTHON) tools/build_sources.py

match-fresh:
	$(PYTHON) tools/build_sources.py --fresh

match-scripts:
	$(PYTHON) tools/port/match_scripts.py match all --data --image

iso:
	$(PYTHON) tools/rebuild_iso.py

verify-iso:
	$(PYTHON) tools/rebuild_iso.py --verify-only

digests:
	$(PYTHON) tools/compiled_digests.py record

check-digests:
	$(PYTHON) tools/compiled_digests.py check

test:
	PYTHONPATH=tools $(PYTHON) -m unittest discover -s tools/tests -v

format:
	$(FORMATTED) | xargs -0 $(CLANG_FORMAT) -i

format-check:
	$(FORMATTED) | xargs -0 $(CLANG_FORMAT) --dry-run -Werror

drafts:
	$(PYTHON) tools/drafts.py --score

port-setup:
	$(PYTHON) tools/port/setup_port.py

port:
	$(PYTHON) tools/port/build_port.py $(if $(VERSION),--version "$(VERSION)")

port-test:
	$(PYTHON) tools/port/build_port.py --tests

check-shaders:
	$(PYTHON) tools/port/build_shaders.py --check

port-windows-setup:
	$(PYTHON) tools/port/setup_port.py --target windows

port-windows:
	$(PYTHON) tools/port/build_port.py --target windows $(if $(VERSION),--version "$(VERSION)")

port-status:
	$(PYTHON) tools/port/port_status.py

.PHONY: test-static-buffer
test-static-buffer:
	$(PYTHON) tools/tests/run_static_buffer_builder.py
