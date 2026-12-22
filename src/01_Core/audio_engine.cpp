#include <string>
#define MINIAUDIO_IMPLEMENTATION
#include "game_audio.h"

GameAudio::GameAudio() {
    if(ma_engine_init(nullptr,&engine)!=MA_SUCCESS) {
        std::cerr<<"AUDIO: engine unavailable\n";
        return;
    }

    ready=true;

    const char* paths[Count]={
        "Industrial ventilation.mp3",
        "Electrical hum.mp3",
        "Mechanical ambience.mp3",
        "Metal creaking.mp3",
        "Water dripping.mp3",
        "Computer beeps.mp3",
        "ocean.wav",
        "Tropical birds.mp3",
        "Jungle insects.mp3",
        "Leaves rustling.mp3",
        "Campfire.mp3",
        "desmond_music.wav",
        "french_distress.wav",
        "alarm.wav",
        "electricity.wav",
        "monster.wav",
        "radio_static.mp3",
        "rumble.wav",
        "thunder.wav",
        "whispers.wav",
        "wind.wav",
        "beer_open.wav",
        "bunker_movement.wav",
        "flare.wav",
        "vinyl.wav", "countdown_beep.wav", "confirmation_beep.wav",
        "clock_flip.wav", "orientation_film.mp3", "blast_door.wav",
        "bunker_wheel.wav", "bunker_impact.wav"
    };

    for(int i=0;i<Count;i++) {
        std::string path=
        std::string("assets/audio/")+paths[i];

        ma_result result=ma_sound_init_from_file(
            &engine,path.c_str(),
            MA_SOUND_FLAG_STREAM |
            MA_SOUND_FLAG_NO_SPATIALIZATION,
            nullptr,nullptr,&tracks[i].sound
        );

        tracks[i].ready=(result==MA_SUCCESS);
        if(!tracks[i].ready) std::cerr<<"Audio load failed: "<<paths[i]<<"\n";
    }

    ma_engine_set_volume(&engine,.85f);
}

GameAudio::~GameAudio() {
    if(!ready) return;

    for(auto& t:tracks)
        if(t.ready) ma_sound_uninit(&t.sound);

    ma_engine_uninit(&engine);
}

void GameAudio::stop(ID id) {
    Track& t=tracks[id];

    if(!t.ready) return;

    ma_sound_stop(&t.sound); ma_sound_set_pitch(&t.sound,1.0f);
    ma_sound_seek_to_pcm_frame(&t.sound,0);

    t.gain=0;
    t.looping=false;
}

void GameAudio::stopAll() {
    for(int i=0;i<Count;i++) stop(ID(i));
}

void GameAudio::play(ID id,float volume) {
    Track& t=tracks[id];

    if(!t.ready) return;

    ma_sound_stop(&t.sound); ma_sound_set_pitch(&t.sound,1.0f);
    ma_sound_seek_to_pcm_frame(&t.sound,0);
    ma_sound_set_looping(&t.sound,MA_FALSE);
    ma_sound_set_volume(&t.sound,volume);
    ma_sound_start(&t.sound);

    t.gain=volume;
    t.looping=false;
}

void GameAudio::loop(ID id,float volume,float deltaTime) {
    Track& t=tracks[id];

    if(!t.ready) return;

    volume=std::clamp(volume,0.0f,1.0f);

    if(volume>0 && !t.looping) {
        stop(id);
        ma_sound_set_looping(&t.sound,MA_TRUE);
        ma_sound_set_volume(&t.sound,0);
        ma_sound_start(&t.sound);
        t.looping=true;
    }

    if(!t.looping) return;

    t.gain+=(volume-t.gain)*
    std::min(1.0f,deltaTime*4.0f);

    ma_sound_set_volume(&t.sound,t.gain);

    if(volume<=0 && t.gain<.005f)
        stop(id);
}

void GameAudio::changeScene(int scene,double now) {
    if(currentScene==scene) return;

    stopAll();

    currentScene=scene;
    lastHorror=-1;
    lastWarning=-1;
    wasFailed=false;
    wasHorror=false;

    nextAmbient=now+5;

    previousInteraction=-1;
    previousInteractionTime=-1;
    previousDoorPhase=0;
    previousBlastProgress=-1;
    previousBlastDirection=0;
    wasAccepted=false;
}

bool GameAudio::crossed(
    double previous,double current,double event
) {
    return previous<event && current>=event;
}

float GameAudio::proximity(float distance,float radius) {
    return std::clamp(
        1.0f-distance/radius,0.0f,1.0f
    );
}

