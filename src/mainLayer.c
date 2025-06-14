#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "fmod.h"
#include "fmod_common.h"
#include "healperFunc.h"
#include "constants.h"
#include "mainLayer.h"
#include "game.h"

FMOD_SOUND *music = NULL;
FMOD_CHANNEL *channel = NULL;
FMOD_BOOL isPlaying = 1;
FMOD_BOOL state;
char soundFile[] = "/home/zhero/projects/PingPong/assets/sound/music.mp3";

void setup(SDL_Renderer *renderer, TTF_Font *font, FMOD_SYSTEM *fmodSystem) {
    game_setup();

    FMOD_System_CreateSound(fmodSystem, soundFile, FMOD_2D | FMOD_CREATESTREAM, NULL, &music);
    FMOD_System_PlaySound(fmodSystem, music, NULL, 0, &channel);
}
void process_input(SDL_Event event) {
    game_input(event);
    switch (event.type)
    {
    case SDL_KEYDOWN:
        switch (event.key.keysym.sym)
        {
        case SDLK_SPACE:
            
            FMOD_Channel_GetPaused(channel, &state);
            if (state == 1) // if the music is paused
            FMOD_Channel_SetPaused(channel, 0); // We play it
            else // Else, the music is being played
            FMOD_Channel_SetPaused(channel, 1); // We pause i
            break;
        
        default:
            break;
        }
        break;
    }
}
void update(float delta_time) {
    game_update(delta_time);
}
void render(SDL_Renderer *renderer, TTF_Font *font, FMOD_SYSTEM *fmodSystem){
    game_render(renderer);

    if(isPlaying) { 
        FMOD_Channel_IsPlaying(channel , &isPlaying);
    } else {
        FMOD_Sound_Release(music);
    }

    FMOD_System_Update(fmodSystem);
}
