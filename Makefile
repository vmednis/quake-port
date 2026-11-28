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

#	$(BUILD_DIR)/math.o

$(BUILD_DIR)/bin/quake : $(OBJS) | prepare
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS) $(LDLIBS)

####

$(OBJS): | prepare

$(BUILD_DIR)/cl_demo.o :  $(MOUNT_DIR)/cl_demo.c
	$(DO_CC)

$(BUILD_DIR)/cl_input.o : $(MOUNT_DIR)/cl_input.c
	$(DO_CC)

$(BUILD_DIR)/cl_main.o :  $(MOUNT_DIR)/cl_main.c
	$(DO_CC)

$(BUILD_DIR)/cl_parse.o : $(MOUNT_DIR)/cl_parse.c
	$(DO_CC)

$(BUILD_DIR)/cl_tent.o :  $(MOUNT_DIR)/cl_tent.c
	$(DO_CC)

$(BUILD_DIR)/chase.o :    $(MOUNT_DIR)/chase.c
	$(DO_CC)

$(BUILD_DIR)/cmd.o :      $(MOUNT_DIR)/cmd.c
	$(DO_CC)

$(BUILD_DIR)/common.o :   $(MOUNT_DIR)/common.c
	$(DO_CC)

$(BUILD_DIR)/console.o :  $(MOUNT_DIR)/console.c
	$(DO_CC)

$(BUILD_DIR)/crc.o :      $(MOUNT_DIR)/crc.c
	$(DO_CC)

$(BUILD_DIR)/cvar.o :     $(MOUNT_DIR)/cvar.c
	$(DO_CC)

$(BUILD_DIR)/draw.o :     $(MOUNT_DIR)/draw.c
	$(DO_CC)

$(BUILD_DIR)/d_edge.o :   $(MOUNT_DIR)/d_edge.c
	$(DO_CC)

$(BUILD_DIR)/d_fill.o :   $(MOUNT_DIR)/d_fill.c
	$(DO_CC)

$(BUILD_DIR)/d_init.o :   $(MOUNT_DIR)/d_init.c
	$(DO_CC)

$(BUILD_DIR)/d_modech.o : $(MOUNT_DIR)/d_modech.c
	$(DO_CC)

$(BUILD_DIR)/d_part.o :   $(MOUNT_DIR)/d_part.c
	$(DO_CC)

$(BUILD_DIR)/d_polyse.o : $(MOUNT_DIR)/d_polyse.c
	$(DO_CC)

$(BUILD_DIR)/d_scan.o :   $(MOUNT_DIR)/d_scan.c
	$(DO_CC)

$(BUILD_DIR)/d_sky.o :    $(MOUNT_DIR)/d_sky.c
	$(DO_CC)

$(BUILD_DIR)/d_sprite.o : $(MOUNT_DIR)/d_sprite.c
	$(DO_CC)

$(BUILD_DIR)/d_surf.o :   $(MOUNT_DIR)/d_surf.c
	$(DO_CC)

$(BUILD_DIR)/d_vars.o :   $(MOUNT_DIR)/d_vars.c
	$(DO_CC)

$(BUILD_DIR)/d_zpoint.o : $(MOUNT_DIR)/d_zpoint.c
	$(DO_CC)

$(BUILD_DIR)/host.o :     $(MOUNT_DIR)/host.c
	$(DO_CC)

$(BUILD_DIR)/host_cmd.o : $(MOUNT_DIR)/host_cmd.c
	$(DO_CC)

$(BUILD_DIR)/keys.o :     $(MOUNT_DIR)/keys.c
	$(DO_CC)

$(BUILD_DIR)/menu.o :     $(MOUNT_DIR)/menu.c
	$(DO_CC)

$(BUILD_DIR)/mathlib.o :  $(MOUNT_DIR)/mathlib.c
	$(DO_CC)

$(BUILD_DIR)/model.o :    $(MOUNT_DIR)/model.c
	$(DO_CC)

$(BUILD_DIR)/net_dgrm.o : $(MOUNT_DIR)/net_dgrm.c
	$(DO_CC)

$(BUILD_DIR)/net_loop.o : $(MOUNT_DIR)/net_loop.c
	$(DO_CC)

$(BUILD_DIR)/net_main.o : $(MOUNT_DIR)/net_main.c
	$(DO_CC)

$(BUILD_DIR)/net_vcr.o :  $(MOUNT_DIR)/net_vcr.c
	$(DO_CC)

$(BUILD_DIR)/net_udp.o :  $(MOUNT_DIR)/net_udp.c
	$(DO_CC)

$(BUILD_DIR)/net_bsd.o :  $(MOUNT_DIR)/net_bsd.c
	$(DO_CC)

$(BUILD_DIR)/nonintel.o : $(MOUNT_DIR)/nonintel.c
	$(DO_CC)

$(BUILD_DIR)/pr_cmds.o :  $(MOUNT_DIR)/pr_cmds.c
	$(DO_CC)

$(BUILD_DIR)/pr_edict.o : $(MOUNT_DIR)/pr_edict.c
	$(DO_CC)

$(BUILD_DIR)/pr_exec.o :  $(MOUNT_DIR)/pr_exec.c
	$(DO_CC)

$(BUILD_DIR)/r_aclip.o :  $(MOUNT_DIR)/r_aclip.c
	$(DO_CC)

$(BUILD_DIR)/r_alias.o :  $(MOUNT_DIR)/r_alias.c
	$(DO_CC)

$(BUILD_DIR)/r_bsp.o :    $(MOUNT_DIR)/r_bsp.c
	$(DO_CC)

$(BUILD_DIR)/r_light.o :  $(MOUNT_DIR)/r_light.c
	$(DO_CC)

$(BUILD_DIR)/r_draw.o :   $(MOUNT_DIR)/r_draw.c
	$(DO_CC)

$(BUILD_DIR)/r_efrag.o :  $(MOUNT_DIR)/r_efrag.c
	$(DO_CC)

$(BUILD_DIR)/r_edge.o :   $(MOUNT_DIR)/r_edge.c
	$(DO_CC)

$(BUILD_DIR)/r_misc.o :   $(MOUNT_DIR)/r_misc.c
	$(DO_CC)

$(BUILD_DIR)/r_main.o :   $(MOUNT_DIR)/r_main.c
	$(DO_CC)

$(BUILD_DIR)/r_sky.o :    $(MOUNT_DIR)/r_sky.c
	$(DO_CC)

$(BUILD_DIR)/r_sprite.o : $(MOUNT_DIR)/r_sprite.c
	$(DO_CC)

$(BUILD_DIR)/r_surf.o :   $(MOUNT_DIR)/r_surf.c
	$(DO_CC)

$(BUILD_DIR)/r_part.o :   $(MOUNT_DIR)/r_part.c
	$(DO_CC)

$(BUILD_DIR)/r_vars.o :   $(MOUNT_DIR)/r_vars.c
	$(DO_CC)

$(BUILD_DIR)/screen.o :   $(MOUNT_DIR)/screen.c
	$(DO_CC)

$(BUILD_DIR)/sbar.o :     $(MOUNT_DIR)/sbar.c
	$(DO_CC)

$(BUILD_DIR)/sv_main.o :  $(MOUNT_DIR)/sv_main.c
	$(DO_CC)

$(BUILD_DIR)/sv_phys.o :  $(MOUNT_DIR)/sv_phys.c
	$(DO_CC)

$(BUILD_DIR)/sv_move.o :  $(MOUNT_DIR)/sv_move.c
	$(DO_CC)

$(BUILD_DIR)/sv_user.o :  $(MOUNT_DIR)/sv_user.c
	$(DO_CC)

$(BUILD_DIR)/zone.o	:   $(MOUNT_DIR)/zone.c
	$(DO_CC)

$(BUILD_DIR)/view.o	:   $(MOUNT_DIR)/view.c
	$(DO_CC)

$(BUILD_DIR)/wad.o :      $(MOUNT_DIR)/wad.c
	$(DO_CC)

$(BUILD_DIR)/world.o :    $(MOUNT_DIR)/world.c
	$(DO_CC)

$(BUILD_DIR)/cd_null.o : $(MOUNT_DIR)/cd_null.c
	$(DO_CC)

$(BUILD_DIR)/sys_null.o :$(MOUNT_DIR)/sys_null.c
	$(DO_CC)

$(BUILD_DIR)/vid_null.o: $(MOUNT_DIR)/vid_null.c
	$(DO_CC)

$(BUILD_DIR)/in_null.o: $(MOUNT_DIR)/in_null.c
	$(DO_CC)

$(BUILD_DIR)/snd_null.o :$(MOUNT_DIR)/snd_null.c
	$(DO_CC)
