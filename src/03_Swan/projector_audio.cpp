#include "game_audio.h"

bool GameAudio::startFilm(bool looping) {
    Track& track=tracks[OrientationFilm];
    if(!track.ready) return false;
    stop(OrientationFilm);
    ma_sound_set_looping(&track.sound,looping?MA_TRUE:MA_FALSE);
    ma_sound_set_volume(&track.sound,.72f);
    track.gain=.72f;
    return ma_sound_start(&track.sound)==MA_SUCCESS;
}

void GameAudio::setFilmLoop(bool looping) {
    if(tracks[OrientationFilm].ready)
        ma_sound_set_looping(&tracks[OrientationFilm].sound,looping?MA_TRUE:MA_FALSE);
}

float GameAudio::filmPosition() {
    if(!tracks[OrientationFilm].ready) return -1;
    float seconds=0;
    if(ma_sound_get_cursor_in_seconds(&tracks[OrientationFilm].sound,&seconds)!=MA_SUCCESS)
        return -1;
    return seconds;
}

bool GameAudio::filmEnded() {
    return tracks[OrientationFilm].ready && ma_sound_at_end(&tracks[OrientationFilm].sound);
}
