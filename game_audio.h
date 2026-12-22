#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "external/miniaudio/miniaudio.h"

#ifdef min
#undef min
#endif

#ifdef max
#undef max
#endif

#include <algorithm>
#include <cmath>
#include <iostream>

class GameAudio {
public:
    enum ID {
        Ventilation,
        ElectricalHum,
        Mechanical,
        MetalCreak,
        WaterDrip,
        ComputerBeep,
        Ocean,
        Birds,
        Insects,
        Leaves,
        Campfire,
        Desmond,
        Distress,
        Alarm,
        Electricity,
        Monster,
        Static,
        Rumble,
        Thunder,
        Whispers,
        Wind,
        Beer,
        Door,
        Flare,
        Vinyl,
        WarningBeep,
        ConfirmBeep,
        ClockFlip,
        OrientationFilm,
        HorrorDoor,
        BunkerWheel,
        BunkerImpact,
        Count
    };

private:

    struct Track {
        ma_sound sound{};
        bool ready=false;
        bool looping=false;
        float gain=0;
    };

    ma_engine engine{};
    Track tracks[Count];

    bool ready=false;
    int currentScene=-1;

    double lastHorror=-1;
    double nextAmbient=0;
    int lastWarning=-1;
    int ambientIndex=0;

    bool wasFailed=false;
    bool wasHorror=false;

    int previousInteraction=-1;
    double previousInteractionTime=-1;
    int previousDoorPhase=0;
    float previousBlastProgress=-1;
    int previousBlastDirection=0;
    bool wasAccepted=false;

public:

    GameAudio();

    ~GameAudio();

    GameAudio(const GameAudio&)=delete;
    GameAudio& operator=(const GameAudio&)=delete;

    bool startFilm(bool looping);
    void setFilmLoop(bool looping);
    float filmPosition();
    bool filmEnded();
    void stop(ID id);

    void stopAll();

    void play(ID id,float volume);

    void loop(ID id,float volume,float deltaTime);

    void changeScene(int scene,double now);

    bool crossed(
        double previous,double current,double event
    );

    float proximity(float distance,float radius);

    void swan(
        double now,float deltaTime,
        double timeLeft,
        double failureTime,
        bool horror,double horrorTime,
        bool recordPlaying,
        float recordDistance,
        bool bunkerActive,double bunkerTime,
        float blastProgress,bool accepted
    );

    void beach(
        double now,float deltaTime,float playerZ,
        float campfireDistance,
        bool horror,double horrorTime,
        int interaction,double interactionTime
    );
};
