ARCH=$(shell uname -m)

MOUNT_DIR=./src
BUILD_DIR=./build
OBJS_DIR=$(BUILD_DIR)/objs

CINCLUDES=$(shell pkg-config --cflags sdl3 sdl3-mixer lua)
DO_CC=$(CC) $(CFLAGS) $(CINCLUDES) -o $@ -c $<

LDFLAGS=-lm -framework OpenGL
LDLIBS=$(shell pkg-config --libs sdl3 sdl3-mixer lua)

#############################################################################
# SETUP AND BUILD
#############################################################################

.PHONY: targets prepare clean compdb prepare-tools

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

prepare-tools:
	mkdir -p $(BUILD_DIR)
	mkdir -p $(OBJS_DIR)
	mkdir -p $(OBJS_DIR)/common
	mkdir -p $(OBJS_DIR)/light
	mkdir -p $(OBJS_DIR)/qbsp
	mkdir -p $(OBJS_DIR)/qcc
	mkdir -p $(OBJS_DIR)/vis

TOOLS = \
	$(BUILD_DIR)/light \
	$(BUILD_DIR)/qbsp \
	$(BUILD_DIR)/qcc \
	$(BUILD_DIR)/vis

tools: $(TOOLS)

#############################################################################
# Quake
#############################################################################

OBJS = \
	$(OBJS_DIR)/cdaudio.o \
	$(OBJS_DIR)/chase.o \
	$(OBJS_DIR)/cl_demo.o \
	$(OBJS_DIR)/cl_input.o \
	$(OBJS_DIR)/cl_main.o \
	$(OBJS_DIR)/cl_parse.o \
	$(OBJS_DIR)/cl_tent.o \
	$(OBJS_DIR)/cmd.o \
	$(OBJS_DIR)/common.o \
	$(OBJS_DIR)/console.o \
	$(OBJS_DIR)/crc.o \
	$(OBJS_DIR)/cvar.o \
	$(OBJS_DIR)/gl_draw.o \
	$(OBJS_DIR)/gl_mesh.o \
	$(OBJS_DIR)/gl_model.o \
	$(OBJS_DIR)/gl_particles.o \
	$(OBJS_DIR)/gl_refrag.o \
	$(OBJS_DIR)/gl_rlight.o \
	$(OBJS_DIR)/gl_rmain.o \
	$(OBJS_DIR)/gl_rmisc.o \
	$(OBJS_DIR)/gl_rsurf.o \
	$(OBJS_DIR)/gl_screen.o \
	$(OBJS_DIR)/gl_test.o \
	$(OBJS_DIR)/gl_warp.o \
	$(OBJS_DIR)/host.o \
	$(OBJS_DIR)/host_cmd.o \
	$(OBJS_DIR)/input.o \
	$(OBJS_DIR)/keys.o \
	$(OBJS_DIR)/lua_const.o \
	$(OBJS_DIR)/lua_entity.o \
	$(OBJS_DIR)/lua_main.o \
	$(OBJS_DIR)/lua_server.o \
	$(OBJS_DIR)/lua_vector.o \
	$(OBJS_DIR)/mathlib.o \
	$(OBJS_DIR)/menu.o \
	$(OBJS_DIR)/net_bsd.o \
	$(OBJS_DIR)/net_dgrm.o \
	$(OBJS_DIR)/net_loop.o \
	$(OBJS_DIR)/net_main.o \
	$(OBJS_DIR)/net_udp.o \
	$(OBJS_DIR)/net_vcr.o \
	$(OBJS_DIR)/pr_cmds.o \
	$(OBJS_DIR)/pr_edict.o \
	$(OBJS_DIR)/pr_exec.o \
	$(OBJS_DIR)/progs.o \
	$(OBJS_DIR)/sbar.o \
	$(OBJS_DIR)/sound.o \
	$(OBJS_DIR)/sv_main.o \
	$(OBJS_DIR)/sv_move.o \
	$(OBJS_DIR)/sv_phys.o \
	$(OBJS_DIR)/sv_user.o \
	$(OBJS_DIR)/sys.o \
	$(OBJS_DIR)/vid.o \
	$(OBJS_DIR)/view.o	\
	$(OBJS_DIR)/wad.o \
	$(OBJS_DIR)/world.o \
	$(OBJS_DIR)/zone.o	\

$(BUILD_DIR)/quake : $(OBJS) | prepare
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS) $(LDLIBS)

$(OBJS): $(OBJS_DIR)/%.o :  $(MOUNT_DIR)/%.c | prepare
	$(DO_CC)

#############################################################################
# Tools
#############################################################################

TOOLS_INCLUDE=-I ./qutils/common
TOOLS_DIR=./qutils

# common

COMMON_OBJS = \
	$(OBJS_DIR)/common/cmdlib.o \
	$(OBJS_DIR)/common/bspfile.o \
	$(OBJS_DIR)/common/mathlib.o

$(COMMON_OBJS): $(OBJS_DIR)/%.o :  $(TOOLS_DIR)/%.c | prepare-tools
	$(CC) $(TOOLS_INCLUDE) -o $@ -c $<

# light

LIGHT_OBJS = \
	$(OBJS_DIR)/light/entities.o \
	$(OBJS_DIR)/light/light.o \
	$(OBJS_DIR)/light/ltface.o \
	$(OBJS_DIR)/light/threads.o \
	$(OBJS_DIR)/light/trace.o

$(BUILD_DIR)/light : $(LIGHT_OBJS) $(COMMON_OBJS) | prepare-tools
	$(CC) $(CFLAGS) -o $@ $(LIGHT_OBJS) $(COMMON_OBJS)

$(LIGHT_OBJS): $(OBJS_DIR)/%.o :  $(TOOLS_DIR)/%.c | prepare-tools
	$(CC) $(TOOLS_INCLUDE) -o $@ -c $<

# qbsp

QBSP_OBJS = \
	$(OBJS_DIR)/qbsp/brush.o \
	$(OBJS_DIR)/qbsp/csg4.o \
	$(OBJS_DIR)/qbsp/map.o \
	$(OBJS_DIR)/qbsp/merge.o \
	$(OBJS_DIR)/qbsp/nodraw.o \
	$(OBJS_DIR)/qbsp/outside.o \
	$(OBJS_DIR)/qbsp/portals.o \
	$(OBJS_DIR)/qbsp/qbsp.o \
	$(OBJS_DIR)/qbsp/region.o \
	$(OBJS_DIR)/qbsp/solidbsp.o \
	$(OBJS_DIR)/qbsp/surfaces.o \
	$(OBJS_DIR)/qbsp/tjunc.o \
	$(OBJS_DIR)/qbsp/writebsp.o

$(BUILD_DIR)/qbsp : $(QBSP_OBJS) $(COMMON_OBJS) | prepare-tools
	$(CC) $(CFLAGS) -o $@ $(QBSP_OBJS) $(COMMON_OBJS)

$(QBSP_OBJS): $(OBJS_DIR)/%.o :  $(TOOLS_DIR)/%.c | prepare-tools
	$(CC) $(TOOLS_INCLUDE) -o $@ -c $<

# qcc

QCC_OBJS = \
	$(OBJS_DIR)/qcc/pr_comp.o \
	$(OBJS_DIR)/qcc/pr_lex.o \
	$(OBJS_DIR)/qcc/qcc.o \

$(BUILD_DIR)/qcc : $(QCC_OBJS) $(COMMON_OBJS) | prepare-tools
	$(CC) $(CFLAGS) -o $@ $(QCC_OBJS) $(COMMON_OBJS)

$(QCC_OBJS): $(OBJS_DIR)/%.o :  $(TOOLS_DIR)/%.c | prepare-tools
	$(CC) $(TOOLS_INCLUDE) -o $@ -c $<

# vis

VIS_OBJS = \
	$(OBJS_DIR)/vis/flow.o \
	$(OBJS_DIR)/vis/soundpvs.o \
	$(OBJS_DIR)/vis/vis.o

$(BUILD_DIR)/vis : $(VIS_OBJS) $(COMMON_OBJS) | prepare-tools
	$(CC) $(CFLAGS) -o $@ $(VIS_OBJS) $(COMMON_OBJS)

$(VIS_OBJS): $(OBJS_DIR)/%.o :  $(TOOLS_DIR)/%.c | prepare-tools
	$(CC) $(TOOLS_INCLUDE) -o $@ -c $<
