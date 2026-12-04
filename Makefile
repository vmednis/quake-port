ARCH=$(shell uname -m)

MOUNT_DIR=./src
BUILD_DIR=./build
OBJS_DIR=$(BUILD_DIR)/objs

CINCLUDES=$(shell pkg-config --cflags sdl3 sdl3-mixer)
DO_CC=$(CC) $(CFLAGS) $(CINCLUDES) -o $@ -c $<

LDFLAGS=-lm
LDLIBS=$(shell pkg-config --libs sdl3 sdl3-mixer)

#############################################################################
# SETUP AND BUILD
#############################################################################

.PHONY: targets prepare clean compdb

TARGETS = $(BUILD_DIR)/quake
targets: $(TARGETS)

prepare:
	mkdir -p $(BUILD_DIR)
	mkdir -p $(OBJS_DIR)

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
	$(OBJS_DIR)/cl_demo.o \
	$(OBJS_DIR)/cl_input.o \
	$(OBJS_DIR)/cl_main.o \
	$(OBJS_DIR)/cl_parse.o \
	$(OBJS_DIR)/cl_tent.o \
	$(OBJS_DIR)/chase.o \
	$(OBJS_DIR)/cmd.o \
	$(OBJS_DIR)/common.o \
	$(OBJS_DIR)/console.o \
	$(OBJS_DIR)/crc.o \
	$(OBJS_DIR)/cvar.o \
	$(OBJS_DIR)/draw.o \
	$(OBJS_DIR)/d_edge.o \
	$(OBJS_DIR)/d_fill.o \
	$(OBJS_DIR)/d_init.o \
	$(OBJS_DIR)/d_modech.o \
	$(OBJS_DIR)/d_part.o \
	$(OBJS_DIR)/d_polyse.o \
	$(OBJS_DIR)/d_scan.o \
	$(OBJS_DIR)/d_sky.o \
	$(OBJS_DIR)/d_sprite.o \
	$(OBJS_DIR)/d_surf.o \
	$(OBJS_DIR)/d_vars.o \
	$(OBJS_DIR)/d_zpoint.o \
	$(OBJS_DIR)/host.o \
	$(OBJS_DIR)/host_cmd.o \
	$(OBJS_DIR)/keys.o \
	$(OBJS_DIR)/menu.o \
	$(OBJS_DIR)/mathlib.o \
	$(OBJS_DIR)/model.o \
	$(OBJS_DIR)/net_dgrm.o \
	$(OBJS_DIR)/net_loop.o \
	$(OBJS_DIR)/net_main.o \
	$(OBJS_DIR)/net_vcr.o \
	$(OBJS_DIR)/net_udp.o \
	$(OBJS_DIR)/net_bsd.o \
	$(OBJS_DIR)/nonintel.o \
	$(OBJS_DIR)/pr_cmds.o \
	$(OBJS_DIR)/pr_edict.o \
	$(OBJS_DIR)/pr_exec.o \
	$(OBJS_DIR)/r_aclip.o \
	$(OBJS_DIR)/r_alias.o \
	$(OBJS_DIR)/r_bsp.o \
	$(OBJS_DIR)/r_light.o \
	$(OBJS_DIR)/r_draw.o \
	$(OBJS_DIR)/r_efrag.o \
	$(OBJS_DIR)/r_edge.o \
	$(OBJS_DIR)/r_misc.o \
	$(OBJS_DIR)/r_main.o \
	$(OBJS_DIR)/r_sky.o \
	$(OBJS_DIR)/r_sprite.o \
	$(OBJS_DIR)/r_surf.o \
	$(OBJS_DIR)/r_part.o \
	$(OBJS_DIR)/r_vars.o \
	$(OBJS_DIR)/screen.o \
	$(OBJS_DIR)/sbar.o \
	$(OBJS_DIR)/sv_main.o \
	$(OBJS_DIR)/sv_phys.o \
	$(OBJS_DIR)/sv_move.o \
	$(OBJS_DIR)/sv_user.o \
	$(OBJS_DIR)/zone.o	\
	$(OBJS_DIR)/view.o	\
	$(OBJS_DIR)/wad.o \
	$(OBJS_DIR)/world.o \
	$(OBJS_DIR)/cd_null.o \
	$(OBJS_DIR)/sys_null.o \
	$(OBJS_DIR)/vid_null.o \
	$(OBJS_DIR)/in_null.o \
	$(OBJS_DIR)/snd_null.o \

$(BUILD_DIR)/quake : $(OBJS) | prepare
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS) $(LDLIBS)

$(OBJS): $(OBJS_DIR)/%.o :  $(MOUNT_DIR)/%.c | prepare
	$(DO_CC)
