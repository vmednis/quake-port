ARCH=$(shell uname -m)

MOUNT_DIR=./WinQuake
BUILD_DIR=./build

CINCLUDES=$(shell pkg-config --cflags sdl3 sdl3-mixer)
DO_CC=$(CC) $(CFLAGS) $(CINCLUDES) -o $@ -c $<

LDFLAGS=-lm
LDLIBS=$(shell pkg-config --libs sdl3 sdl3-mixer)

#############################################################################
# SETUP AND BUILD
#############################################################################

.PHONY: targets prepare clean compdb

TARGETS = $(BUILD_DIR)/bin/quake
targets: $(TARGETS)

prepare:
	mkdir -p $(BUILD_DIR)/bin

clean:
	rm -f compile_commands.json
	rm -rf $(BUILD_DIR)

compdb:
	bear -- make clean
	bear -- make

#############################################################################
# Quake
#############################################################################

OBJS = \
	$(BUILD_DIR)/cl_demo.o \
	$(BUILD_DIR)/cl_input.o \
	$(BUILD_DIR)/cl_main.o \
	$(BUILD_DIR)/cl_parse.o \
	$(BUILD_DIR)/cl_tent.o \
	$(BUILD_DIR)/chase.o \
	$(BUILD_DIR)/cmd.o \
	$(BUILD_DIR)/common.o \
	$(BUILD_DIR)/console.o \
	$(BUILD_DIR)/crc.o \
	$(BUILD_DIR)/cvar.o \
	$(BUILD_DIR)/draw.o \
	$(BUILD_DIR)/d_edge.o \
	$(BUILD_DIR)/d_fill.o \
	$(BUILD_DIR)/d_init.o \
	$(BUILD_DIR)/d_modech.o \
	$(BUILD_DIR)/d_part.o \
	$(BUILD_DIR)/d_polyse.o \
	$(BUILD_DIR)/d_scan.o \
	$(BUILD_DIR)/d_sky.o \
	$(BUILD_DIR)/d_sprite.o \
	$(BUILD_DIR)/d_surf.o \
	$(BUILD_DIR)/d_vars.o \
	$(BUILD_DIR)/d_zpoint.o \
	$(BUILD_DIR)/host.o \
	$(BUILD_DIR)/host_cmd.o \
	$(BUILD_DIR)/keys.o \
	$(BUILD_DIR)/menu.o \
	$(BUILD_DIR)/mathlib.o \
	$(BUILD_DIR)/model.o \
	$(BUILD_DIR)/net_dgrm.o \
	$(BUILD_DIR)/net_loop.o \
	$(BUILD_DIR)/net_main.o \
	$(BUILD_DIR)/net_vcr.o \
	$(BUILD_DIR)/net_udp.o \
	$(BUILD_DIR)/net_bsd.o \
	$(BUILD_DIR)/nonintel.o \
	$(BUILD_DIR)/pr_cmds.o \
	$(BUILD_DIR)/pr_edict.o \
	$(BUILD_DIR)/pr_exec.o \
	$(BUILD_DIR)/r_aclip.o \
	$(BUILD_DIR)/r_alias.o \
	$(BUILD_DIR)/r_bsp.o \
	$(BUILD_DIR)/r_light.o \
	$(BUILD_DIR)/r_draw.o \
	$(BUILD_DIR)/r_efrag.o \
	$(BUILD_DIR)/r_edge.o \
	$(BUILD_DIR)/r_misc.o \
	$(BUILD_DIR)/r_main.o \
	$(BUILD_DIR)/r_sky.o \
	$(BUILD_DIR)/r_sprite.o \
	$(BUILD_DIR)/r_surf.o \
	$(BUILD_DIR)/r_part.o \
	$(BUILD_DIR)/r_vars.o \
	$(BUILD_DIR)/screen.o \
	$(BUILD_DIR)/sbar.o \
	$(BUILD_DIR)/sv_main.o \
	$(BUILD_DIR)/sv_phys.o \
	$(BUILD_DIR)/sv_move.o \
	$(BUILD_DIR)/sv_user.o \
	$(BUILD_DIR)/zone.o	\
	$(BUILD_DIR)/view.o	\
	$(BUILD_DIR)/wad.o \
	$(BUILD_DIR)/world.o \
	$(BUILD_DIR)/cd_null.o \
	$(BUILD_DIR)/sys_null.o \
	$(BUILD_DIR)/vid_null.o \
	$(BUILD_DIR)/in_null.o \
	$(BUILD_DIR)/snd_null.o \

$(BUILD_DIR)/bin/quake : $(OBJS) | prepare
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS) $(LDLIBS)

$(OBJS): $(BUILD_DIR)/%.o :  $(MOUNT_DIR)/%.c | prepare
	$(DO_CC)
