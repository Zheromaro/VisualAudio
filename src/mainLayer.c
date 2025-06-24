#include <math.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "fmod.h"
#include "fmod_common.h"
#include "healperFunc.h"
#include "constants.h"
#include "mainLayer.h"

float GetSpectrum(int i);

FMOD_SOUND *music = NULL;
FMOD_CHANNEL *channel = NULL;
FMOD_BOOL isPlaying = 1;
FMOD_BOOL state;
char soundFile[] = "assets/sound/yakuza-0-guitar.mp3";

FMOD_DSP *fftDSP = NULL;
FMOD_DSP_PARAMETER_FFT *fftData = NULL;

SDL_Texture* background = NULL;
SDL_Rect backgroundRect = {
    0,
    0,
    WINDOW_WIDTH,
    WINDOW_HEIGHT
};
SDL_Rect rect = {0, 0, 0, 0};
FMOD_RESULT result;

void setup(SDL_Renderer *renderer, TTF_Font *font, FMOD_SYSTEM *fmodSystem) {
    result = FMOD_System_CreateSound(fmodSystem, soundFile, FMOD_2D | FMOD_CREATESTREAM, NULL, &music);
    if(result != FMOD_OK)
        printf("FMOD_System_CreateSound failed\n");
    result = FMOD_System_PlaySound(fmodSystem, music, NULL, 0, &channel);
    
    result = FMOD_System_CreateDSPByType(fmodSystem, FMOD_DSP_TYPE_FFT, &fftDSP);
    result = FMOD_DSP_SetActive(fftDSP, 1);
    result = FMOD_Channel_AddDSP(channel, 0, fftDSP);
    // Now that the dsp is attached, we can access it 

    unsigned int length;
    result = FMOD_DSP_GetParameterData(fftDSP, FMOD_DSP_FFT_SPECTRUMDATA, (void **)&fftData, &length, NULL, 0);

    

    if(background == NULL) {
        background = LoadTexture(renderer,"./assets/img/Background.png");
    }
}
void process_input(SDL_Event event) {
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
}
void render(SDL_Renderer *renderer, TTF_Font *font, FMOD_SYSTEM *fmodSystem){
    if(isPlaying) { 
        FMOD_Channel_IsPlaying(channel , &isPlaying);
    } else {
        FMOD_Sound_Release(music);
    }
    FMOD_System_Update(fmodSystem);
    
    SDL_RenderCopy(renderer, background, NULL, &backgroundRect);
    for (int i = 0; i < 512; i++)
    {
        rect.x =  ((float)i/512) * WINDOW_WIDTH;
        rect.y = 0; 
        rect.w = 2; 
        if (fftData->length > 0) rect.h = -((GetSpectrum(i) * WINDOW_HEIGHT) - WINDOW_HEIGHT);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderFillRect(renderer, &rect);
    }
    
}

void setdown(SDL_Renderer *renderer, TTF_Font *font, FMOD_SYSTEM *fmodSystem){
    result = FMOD_Sound_Release(music);
}

float GetSpectrum(int i){
    float currentSpectrum = 0;
    float x = fftData->spectrum[0][i];

    if (x < 0.4) {
        currentSpectrum = sqrt(x);
    } else {
        currentSpectrum = 1 - (1/exp(6*pow(x,2)));
    }
    
    
    
    return sqrt(currentSpectrum);
    
}