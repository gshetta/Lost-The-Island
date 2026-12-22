#include "game_audio.h"

void GameAudio::swan(
    double now,float deltaTime,
    double timeLeft,
    double failureTime,
    bool horror,double horrorTime,
    bool recordPlaying,
    float recordDistance,
    bool bunkerActive,double bunkerTime,
    float blastProgress,bool accepted
) {
    if(!ready) return;

    changeScene(0,now);

    bool failed=timeLeft<=0;


    float quiet=horror?.30f:1.0f;

    loop(Ventilation,.23f*quiet,deltaTime);
    float electricalBuzz=.13f;

    if(horror) {
        float instability=
        std::sin(float(horrorTime)*2.7f)*.50f+
        std::sin(float(horrorTime)*4.1f)*.30f+
        std::sin(float(horrorTime)*1.3f)*.20f;

        electricalBuzz=
        instability>.22f?.30f:.16f;
    }

    loop(ElectricalHum,electricalBuzz,deltaTime);
    loop(Mechanical,.09f*quiet,deltaTime);

    if(now>=nextAmbient && !horror) {
        if(ambientIndex%2==0)
            play(WaterDrip,.10f);
        else
            play(MetalCreak,.14f);

        ambientIndex++;
        nextAmbient=now+12+(ambientIndex%5)*3;
    }


    stop(ComputerBeep);


    if(timeLeft>0 && timeLeft<=5) {
        int second=int(std::ceil(timeLeft));

        if(second!=lastWarning) {
            play(WarningBeep,.85f);
            lastWarning=second;
        }
    } else {
        lastWarning=-1;
    }

    if(failed && !wasFailed)
        {stop(ComputerBeep);stop(WarningBeep);}


    loop(
        Alarm,
        failed?.62f:
        (horror && horrorTime>=1.5?.40f:0),
        deltaTime
    );


    if(wasFailed && !failed) stop(Alarm);
    if(accepted && !wasAccepted) play(ConfirmBeep,.65f);
    wasAccepted=accepted;

    wasFailed=failed;


    double swanPhase=std::fmod(horrorTime,40.0);
    double cycleBase=
    std::floor(horrorTime/40.0)*40.0;

    bool surge=horror && (
        (swanPhase>=5 && swanPhase<15) ||
        (swanPhase>=27 && swanPhase<37)
    );

    if(wasHorror && !horror) {
        stop(Electricity);
        stop(Whispers);
        stop(MetalCreak);
    }

    if(horror) {
        if(crossed(lastHorror,horrorTime,.3))
            play(Electricity,.28f);

        if(crossed(lastHorror,horrorTime,cycleBase+5))
            play(Electricity,.50f);

        if(crossed(lastHorror,horrorTime,cycleBase+10))
            play(MetalCreak,.35f);

        if(crossed(lastHorror,horrorTime,cycleBase+20))
            play(Whispers,.35f);

        if(crossed(lastHorror,horrorTime,cycleBase+27))
            play(Electricity,.65f);

        if(crossed(lastHorror,horrorTime,cycleBase+32))
            play(MetalCreak,.48f);
    }

    loop(
        Rumble,
        surge?(swanPhase>=27?.38f:.25f):
        (horror?.24f:0.0f),
        deltaTime
    );


    float recordGain=recordPlaying?
    .18f+.45f*proximity(recordDistance,12):
    0.0f;

    if(recordPlaying) {
        loop(Desmond,recordGain,deltaTime);
        loop(Vinyl,.06f,deltaTime);
    } else {
        if(tracks[Desmond].looping) stop(Desmond);
        if(tracks[Vinyl].looping) stop(Vinyl);
    }


    int doorPhase=0;
    if(bunkerActive) {
        if(bunkerTime>=.6 && bunkerTime<2.0) doorPhase=1;
        else if(bunkerTime>=2.4 && bunkerTime<3.6) doorPhase=2;
        else if(bunkerTime>5.3 && bunkerTime<6.5) doorPhase=3;
        else if(bunkerTime>=6.5 && bunkerTime<7.2) doorPhase=4;
        else if(bunkerTime>=7.2 && bunkerTime<8.4) doorPhase=5;
    }
    if(doorPhase!=previousDoorPhase) {
        if(previousDoorPhase==1 || previousDoorPhase==5) stop(BunkerWheel);
        if(previousDoorPhase==2 || previousDoorPhase==3) stop(Door);
        if(previousDoorPhase==4) stop(BunkerImpact);
        if(doorPhase==1 || doorPhase==5) {
            play(BunkerWheel,.75f);
            if(doorPhase==5 && tracks[BunkerWheel].ready)
                ma_sound_set_pitch(&tracks[BunkerWheel].sound,1.4f/1.2f);
        }
        if(doorPhase==2 || doorPhase==3) play(Door,.65f);
        if(doorPhase==4) play(BunkerImpact,.75f);
        previousDoorPhase=doorPhase;
    }

    int blastDirection=0;
    if(previousBlastProgress>=0 && blastProgress>0 && blastProgress<1) {
        if(blastProgress>previousBlastProgress) blastDirection=1;
        if(blastProgress<previousBlastProgress) blastDirection=-1;
        if(blastProgress==previousBlastProgress) blastDirection=previousBlastDirection;
    }
    if(blastDirection!=previousBlastDirection) {
        if(previousBlastDirection!=0) stop(HorrorDoor);
        if(blastDirection!=0) play(HorrorDoor,.55f);
        previousBlastDirection=blastDirection;
    }
    previousBlastProgress=blastProgress;

    lastHorror=horror?horrorTime:-1;
    wasHorror=horror;
}

