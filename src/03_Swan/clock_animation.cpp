#include "game.h"
#include "game_audio.h"

void Game::updateClockFlip(float deltaTime) {
    bool symbols=horrorActive || clockFailureTime>=0;
    if(symbols!=clockShowingSymbols) {
        clockShowingSymbols=symbols;
        gameAudio->play(GameAudio::ClockFlip,.80f);
        return;
    }
    float direction=symbols?1.0f:-1.0f;
    clockFlipProgress=std::clamp(clockFlipProgress+direction*deltaTime,0.0f,1.45f);
}
