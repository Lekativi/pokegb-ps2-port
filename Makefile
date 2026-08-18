#-------------------------------------------------------------------------
# Makefile - motor genérico estilo "GB RPG" para PS2
# Requiere PS2SDK (variable de entorno PS2SDK apuntando al SDK)
#-------------------------------------------------------------------------

EE_BIN = pokegb.elf
EE_OBJS = src/main.o src/tilemap.o src/battle.o src/input.o

EE_LIBS = -lpad -lgskit -ldmakit -lmf -lc

EE_INCS = -I$(PS2SDK)/ee/include -I$(PS2SDK)/common/include \
          -I$(PS2SDK)/ports/include

EE_CFLAGS = -O2 -G0 -Wall

all: $(EE_BIN)

clean:
	rm -f $(EE_OBJS) $(EE_BIN)

run: $(EE_BIN)
	@echo "Cargar $(EE_BIN) en PCSX2 o via PS2Link"

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
