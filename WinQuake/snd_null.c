/*
Copyright (C) 1996-1997 Id Software, Inc.

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
// snd_null.c -- include this instead of all the other snd_* files to have
// no sound code whatsoever

#include <SDL3_mixer/SDL_mixer.h>
#include <iso646.h>
#include <string.h>

#include "quakedef.h"

cvar_t bgmvolume = {"bgmvolume", "1", true};
cvar_t volume = {"volume", "0.7", true};

typedef struct Audio {
  char name[256];
  MIX_Audio *sdl;
  sfx_t *sfx;
  struct Audio *next;
} Audio;

typedef struct Track {
  MIX_Track *sdl;
  bool looping;
  int entnum;
  int entchannel;
  vec3_t origin;
  float volume;
  struct Track *next;
} Track;

MIX_Mixer *snd_mixer;
Track *snd_tracks;
Audio *snd_audios;

vec3_t listener_origin;
vec3_t listener_forward;
vec3_t listener_right;
vec3_t listener_up;
// by convention 1 unit is an inch
vec_t units_in_meter = 64.0;
vec_t ref_distance = 1.0;

Track *GetFreeTrack() {
  Track *track = snd_tracks;
  while (track) {
    if (MIX_GetTrackRemaining(track->sdl) <= 0 && !track->looping) {
      return track;
    }
    track = track->next;
  }

  track = malloc(sizeof(Track));
  track->sdl = MIX_CreateTrack(snd_mixer);
  track->next = snd_tracks;
  snd_tracks = track;

  return track;
}

// Reworked SND_Spatialize(channel_t *ch) with hopes to replicate behaviour
// from snd_dma.c
void SpatializeTrack(Track *track) {
  MIX_StereoGains stereo;
  stereo.right = 0.0;
  stereo.left = 0.0;

  if (track->entnum == cl.viewentity) {
    vec_t equal_power = sqrt(1.0 / 2.0);
    stereo.left = track->volume * equal_power;
    stereo.right = track->volume * equal_power;
    MIX_SetTrackStereo(track->sdl, &stereo);
    return;
  }

  vec3_t source_vec;
  VectorSubtract(track->origin, listener_origin, source_vec);
  vec_t dist = VectorNormalize(source_vec) / units_in_meter;

  vec_t dot = DotProduct(listener_right, source_vec);
  vec_t atten = ref_distance / dist;
  if (atten > 1.0)
    atten = 1.0;

  vec_t lscale = sqrt((1.0 - dot) / 2.0);
  stereo.left = track->volume * atten * lscale;

  vec_t rscale = sqrt((1.0 + dot) / 2.0);
  stereo.right = track->volume * atten * rscale;

  MIX_SetTrackStereo(track->sdl, &stereo);
}

//-------------------------
// Interface Implementation
//-------------------------

void S_Init(void) {
  snd_mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
  if (!snd_mixer) {
    Sys_Error("SND: Failed to initialize mixer: %s", snd_mixer);
  }

  snd_audios = NULL;
  snd_tracks = NULL;
}

void S_AmbientOff(void) {}

void S_AmbientOn(void) {}

void S_Shutdown(void) {
  MIX_DestroyMixer(snd_mixer);

  Audio *audio = snd_audios;
  while (audio) {
    Audio *next = audio->next;
    free(audio);
    audio = next;
  }
  snd_audios = NULL;
}

void S_TouchSound(char *sample) {}

void S_ClearBuffer(void) {}

void S_StaticSound(sfx_t *sfx, vec3_t origin, float vol, float attenuation) {
  if (!sfx)
    return;

  Track *track = GetFreeTrack();
  Audio *audio = sfx->cache.data;
  track->entnum = -1;
  track->entchannel = -1;
  track->looping = true;
  VectorCopy(origin, track->origin);
  track->volume = vol / 255.0f;

  SpatializeTrack(track);
  MIX_SetTrackAudio(track->sdl, audio->sdl);
  MIX_PlayTrack(track->sdl, 0);
  MIX_SetTrackLoops(track->sdl, -1);
}

void S_StartSound(int entnum, int entchannel, sfx_t *sfx, vec3_t origin,
                  float vol, float attenuation) {
  if (!sfx)
    return;

  Track *track = GetFreeTrack();
  Audio *audio = sfx->cache.data;
  track->entnum = entnum;
  track->entchannel = entchannel;
  track->looping = false;
  VectorCopy(origin, track->origin);
  track->volume = vol;

  SpatializeTrack(track);
  MIX_SetTrackAudio(track->sdl, audio->sdl);
  MIX_PlayTrack(track->sdl, 0);
  MIX_SetTrackLoops(track->sdl, 0);
}

void S_StopSound(int entnum, int entchannel) {
  Track *track = snd_tracks;
  while (track) {
    if (track->entnum == entnum && track->entchannel == entchannel)
      MIX_StopTrack(track->sdl, 32);
    track = track->next;
  }
}

sfx_t *S_PrecacheSound(char *sample) {
  // Check if we have already loaded this audio
  Audio *old_audio = snd_audios;
  while (old_audio) {
    if (!strcmp(old_audio->name, sample)) {
      return old_audio->sfx;
    }
    old_audio = old_audio->next;
  }

  char filename[256] = "sound/";
  strcpy(filename + 6, sample);
  // Attempts to load it to stack, if that fails then hunk
  byte stackbuf[2 * 1024];
  byte *rawdata;
  rawdata = COM_LoadStackFile(filename, stackbuf, sizeof(stackbuf));
  SDL_IOStream *stream = SDL_IOFromMem(rawdata, com_filesize);

  Audio *new_audio = malloc(sizeof(Audio));
  new_audio->sdl = MIX_LoadAudio_IO(snd_mixer, stream, true, true);
  if (!new_audio->sdl) {
    Sys_Printf("SND: Failed to load audio file (%s): %s", sample,
               SDL_GetError());
    free(new_audio);
    return NULL;
  }
  strcpy(new_audio->name, sample);
  new_audio->next = snd_audios;
  snd_audios = new_audio;

  sfx_t *sfx = malloc(sizeof(sfx_t));
  strcpy(sfx->name, sample);
  sfx->cache.data = new_audio;
  new_audio->sfx = sfx;

  return sfx;
}

void S_ClearPrecache(void) { Sys_Printf("S_ClearPrecache"); }

void S_Update(vec3_t origin, vec3_t v_forward, vec3_t v_right, vec3_t v_up) {
  VectorCopy(origin, listener_origin);
  VectorCopy(v_forward, listener_forward);
  VectorCopy(v_right, listener_right);
  VectorCopy(v_up, listener_up);

  Track *track = snd_tracks;
  while (track) {
    if (MIX_GetTrackRemaining(track->sdl) || track->looping) {
      SpatializeTrack(track);
    }
    track = track->next;
  }
}

void S_StopAllSounds(qboolean clear) {
  Track *track = snd_tracks;
  while (track) {
    MIX_StopTrack(track->sdl, 32);
    track->looping = false;
    track = track->next;
  }
}

void S_BeginPrecaching(void) {}

void S_EndPrecaching(void) {}

void S_ExtraUpdate(void) {}

void S_LocalSound(char *s) {
  sfx_t *sound = S_PrecacheSound(s);
  Audio *audio = sound->cache.data;
  MIX_PlayAudio(snd_mixer, audio->sdl);
}

// SNDDMA

qboolean SNDDMA_Init(void) { return false; }

int SNDDMA_GetDMAPos(void) { return 0; }

void SNDDMA_Shutdown(void) {}

void SNDDMA_Submit(void) {}
