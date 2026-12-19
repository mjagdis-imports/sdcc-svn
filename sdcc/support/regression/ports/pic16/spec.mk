# Regression test specification for the pic16 target running with gpsim

# path to gpsim
ifdef GPSIM_PATH
  GPSIM = $(GPSIM_PATH)/gpsim$(EXEEXT)
else
  GPSIM = gpsim$(EXEEXT)
endif

EMU = ${WINE} $(GPSIM)
EMU_FLAGS = -i -s
EMU_INPUT = -c $(PORTS_DIR)/$(PORT_BASE)/gpsim.cmd

ifndef SDCC_BIN_PATH
  ifndef CROSSCOMPILING
    SDCCFLAGS += --nostdinc -I$(top_srcdir)/device/include/pic16 -I$(top_srcdir)/device/non-free/include/pic16 -I$(top_srcdir)
    LINKFLAGS += --nostdlib -L$(top_builddir)/device/lib/build/pic16 -L$(top_builddir)/device/non-free/lib/build/pic16
  else
    SDCCFLAGS += --use-non-free
  endif
else
  SDCCFLAGS += --use-non-free
endif

ifdef CROSSCOMPILING
  SDCCFLAGS += -I$(top_srcdir)
endif

SDCCFLAGS += -mpic16 -p18f4620 --less-pedantic
SDCCFLAGS += --no-peep
SDCCFLAGS += --no-warn-non-free
# -Wl-q
LINKFLAGS += libsdcc.lib libc.lib libm.lib

OBJEXT = .o
BINEXT = .cod

# otherwise `make` deletes testfwk.rel and `make -j` will fail
.PRECIOUS: $(PORT_CASES_DIR)/%$(OBJEXT)

# Required extras
EXTRAS = $(PORT_CASES_DIR)/testfwk$(OBJEXT) $(PORT_CASES_DIR)/support$(OBJEXT)
include $(srcdir)/fwk/lib/spec.mk

# Rule to link into .cod
%$(BINEXT): %$(OBJEXT) $(EXTRAS) $(FWKLIB)
	$(SDCC) $(SDCCFLAGS) $(LINKFLAGS) $(EXTRAS) $(FWKLIB) $< -o $@

%$(OBJEXT): %.c
	$(SDCC) $(SDCCFLAGS) -c $< -o $@

_clean:
