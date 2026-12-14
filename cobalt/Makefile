# FuelLog for Palm OS Cobalt 6.1, native ARM.
#
# Built with the Palm OS Developer Suite 1.2 tools (pacc, PalmRc, pslib,
# pelf2bin, PRCMerge), which are Windows programs, run under Wine (Homebrew's
# wine-stable) by ./pods, against the Palm OS Cobalt 6.1 SDK. Both live in the
# PalmTX-Cobalt project's reference folder (not in git); set COBALT_REF to use
# another copy. The steps are the SDK samples' makefile-engine.mk for a
# Release Device build, without Cygwin.
#
#   make            build/out/FuelLog.prc       the app
#   make core       build/out/FuelLogCore.prc   the core self-test (coretest/, spike SP10)
#   make icons      the launcher bitmaps from icons/FuelLog.svg (Mac: sips)
#   make clean

COBALT_REF ?= $(HOME)/Code/PalmTX-Cobalt/reference
SDK_SRC = $(COBALT_REF)/Generic PalmOS 6.1/Palm OS SDK Cobalt 6.1
TOOLS_SRC = $(COBALT_REF)/Palm OS Developer Suite/Palm OS Developer Suite_1.2.0_Unpacked/PalmOSTools

B = build
OUT = $(B)/out
OBJ = $(B)/obj
SDK = $(B)/sdk
PODS = ./pods

# The SDK samples' Release flags. __palmos__ stays undefined, so src/ptypes.h
# takes its types from <stdint.h>, as on the host.
CFLAGS = -nologo -O3 -D__PALMOS_KERNEL__=1 -D__PALMOS__=0x06000000 -DNDEBUG=1 \
	-DBUILD_TYPE=BUILD_TYPE_RELEASE -DTRACE_OUTPUT=TRACE_OUTPUT_OFF \
	-I$(SDK)/headers -I$(SDK)/headers/posix
LDFLAGS = -nologo -Wl,-nolocals -Wl,-libpath -Wl,$(SDK)/libraries/ARM_4T/Release/Default
LIBS = PalmOS.a SystemGlue.a FloatMgr.sa
PRCFLAGS = -dbFlagExtendedDB -dbFlagExecutable -dbVersion 1 -b

all: $(OUT)/FuelLog.prc

core: $(OUT)/FuelLogCore.prc

# Paths without spaces for the tools and the SDK.
$(B)/links:
	@mkdir -p $(B)
	@test -d "$(SDK_SRC)" || { echo "no Cobalt 6.1 SDK at $(SDK_SRC)" >&2; exit 1; }
	@test -f "$(TOOLS_SRC)/pacc.exe" || { echo "no PODS tools at $(TOOLS_SRC)" >&2; exit 1; }
	ln -sfn "$(SDK_SRC)" $(SDK)
	ln -sfn "$(TOOLS_SRC)" $(B)/tools
	@touch $@

# ---- the core self-test: the Palm build's host suites, as in ppc/coretest ----

SUITES = calc records units prefs text date stats service report points sync csv
CORE = calc records presets units currency prefs text datecalc stats service report points sync csv outstream
CT = $(OBJ)/coretest

# Each suite is compiled through a wrapper that renames main and collects printf.
$(B)/suites/suite_%.c: ../tests/test_%.c | $(B)/links
	@mkdir -p $(B)/suites
	printf '#include "ct.h"\n#define main suite_$*\n#define printf ct_printf\n#include "test_$*.c"\n' > $@

$(CT)/suite_%.o: $(B)/suites/suite_%.c coretest/ct.h
	@mkdir -p $(CT)
	$(PODS) pacc -c $< $(CFLAGS) -Icoretest -I../tests -o $@

$(CT)/%.o: ../src/%.c | $(B)/links
	@mkdir -p $(CT)
	$(PODS) pacc -c $< $(CFLAGS) -o $@

$(CT)/CoreTest.o: coretest/CoreTest.c coretest/ct.h coretest/CoreTestRsc.h | $(B)/links
	@mkdir -p $(CT)
	$(PODS) pacc -c $< $(CFLAGS) -Icoretest -o $@

$(CT)/CoreTest_Startup.o: coretest/CoreTest.sld Makefile | $(B)/links
	@mkdir -p $(CT)
	$(PODS) pslib -inDef $< -outObjStartup $@ -type appl -creator zfct -execName FuelLogCore

$(CT)/CoreTest.trc: coretest/CoreTest.xrd icons/icon-large-144.bmp | $(B)/links
	@mkdir -p $(CT)
	cd coretest && ../$(PODS) PalmRc -p PalmOS6 -target 4.0 -locale enUS -quiet CoreTest.xrd -o ../$@

CT_OBJS = $(CT)/CoreTest.o $(SUITES:%=$(CT)/suite_%.o) $(CORE:%=$(CT)/%.o)

$(OUT)/FuelLogCore.prc: $(CT_OBJS) $(CT)/CoreTest_Startup.o $(CT)/CoreTest.trc
	@mkdir -p $(OUT)
	$(PODS) pacc -o $(CT)/FuelLogCore.axf $(CT_OBJS) $(CT)/CoreTest_Startup.o $(LIBS) $(LDFLAGS)
	$(PODS) pelf2bin -format 6 -directory $(CT) -code acod -data adat -rsrc 0x0000 $(CT)/FuelLogCore.axf
	$(PODS) PRCMerge -dbType appl -dbCreator zfct -dbName FuelLogCore $(PRCFLAGS) -quiet \
		-o $@ $(CT)/CoreTest.trc $(CT)/adat0000.bin $(CT)/acod0000.bin

# ---- the app ----
#
# The Palm build's sources (SRCS in ../Makefile) with the shim in shim/ ahead of
# the SDK headers, and its resources: PilRC's output from ../rsc/fuellog.rcp
# (`make docker` at the top makes it), packed by tools/binprc.py, decompiled by
# GenerateXRD and compiled for Cobalt by PalmRc, plus app/FuelLog.xrd with the
# Cobalt icon and the stack size.

# The Cobalt store wants a lower-case creator, and the program's database name
# must not be the 68K app's ("FuelLog"), which HotSync may put beside it. The
# launcher shows "FuelLog" (tAIN); the data keeps the 68K app's 'ZFlg'.
# CREATOR is also FuelLogProgramCreator in shim/PalmOS.h.
CREATOR = zflg
DBNAME = FuelLogCobalt

PALM_SRCS := $(filter src/%.c,$(shell sed -n '/^SRCS :=/,/[^\\]$$/p' ../Makefile))
STAMP := $(shell date +%m%d-%H%M)
YEAR := $(shell date +%Y)
APP_CFLAGS = -Ishim $(CFLAGS) -I../rsc -I../src -DFUELLOG_COBALT=1 \
	-DFUELLOG_BUILD='"$(STAMP)"' -DFUELLOG_BUILD_YEAR=$(YEAR)
A = $(OBJ)/app
APP_OBJS = $(PALM_SRCS:src/%.c=$(A)/%.o) $(A)/cobalt.o
PILRC_BINS = $(wildcard ../build/*.bin)

$(A)/%.o: ../src/%.c shim/PalmOS.h | $(B)/links
	@mkdir -p $(A)
	$(PODS) pacc -c $< $(APP_CFLAGS) -o $@

$(A)/cobalt.o: app/cobalt.c shim/PalmOS.h ../src/prefs.h | $(B)/links
	@mkdir -p $(A)
	$(PODS) pacc -c $< $(APP_CFLAGS) -o $@

$(A)/FuelLog_Startup.o: app/FuelLog.sld Makefile | $(B)/links
	@mkdir -p $(A)
	$(PODS) pslib -inDef $< -outObjStartup $@ -type appl -creator $(CREATOR) -execName $(DBNAME)

# The screens, with a frmb for each form and the About text for Cobalt.
$(A)/FuelLogUI.xrd: ../build/rcp.stamp tools/binprc.py tools/cobaltui.py | $(B)/links
	@mkdir -p $(A)
	@test -n "$(PILRC_BINS)" || { echo "no PilRC output in ../build: run make docker at the top" >&2; exit 1; }
	python3 -I tools/binprc.py $(A)/FuelLogRsc.prc FuelLogRsc rsrc ZFlg $(PILRC_BINS)
	$(PODS) GenerateXRD $(A)/FuelLogRsc.prc -o $(A)/FuelLogUI.raw.xrd -q -omit tAIB -target 4.0 -locale enUS
	python3 -I tools/cobaltui.py $(A)/FuelLogUI.raw.xrd $@

$(A)/FuelLogUI.trc: $(A)/FuelLogUI.xrd
	$(PODS) PalmRc -p PalmOS6 -target 4.0 -locale enUS -quiet $< -o $@

$(A)/FuelLog.trc: app/FuelLog.xrd icons/icon-large-144.bmp | $(B)/links
	@mkdir -p $(A)
	cd app && ../$(PODS) PalmRc -p PalmOS6 -target 4.0 -locale enUS -quiet FuelLog.xrd -o ../$@

$(OUT)/FuelLog.prc: $(APP_OBJS) $(A)/FuelLog_Startup.o $(A)/FuelLog.trc $(A)/FuelLogUI.trc
	@mkdir -p $(OUT)
	$(PODS) pacc -o $(A)/FuelLog.axf $(APP_OBJS) $(A)/FuelLog_Startup.o $(LIBS) $(LDFLAGS)
	$(PODS) pelf2bin -format 6 -directory $(A) -code acod -data adat -rsrc 0x0000 $(A)/FuelLog.axf
	$(PODS) PRCMerge -dbType appl -dbCreator $(CREATOR) -dbName $(DBNAME) $(PRCFLAGS) -quiet \
		-o $@ $(A)/FuelLog.trc $(A)/FuelLogUI.trc $(A)/adat0000.bin $(A)/acod0000.bin

# ---- icons ----

icons:
	sips -s format png icons/FuelLog.svg --out icons/FuelLog.png >/dev/null
	python3 -I tools/mkicon.py icons

clean:
	rm -rf $(B)

.PHONY: all core icons clean
.SECONDARY:
