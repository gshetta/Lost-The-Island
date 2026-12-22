#include "game_audio.h"

void GameAudio::beach(
    double now,float deltaTime,float playerZ,
    float campfireDistance,
    bool horror,double horrorTime,
    int interaction,double interactionTime
) {
    if(!ready) return;

    changeScene(1,now);

    float jungle=std::clamp(
        (playerZ-8.0f)/42.0f,0.0f,1.0f
    );

    float sea=1.0f-jungle;


    loop(
        Ocean,
        (.07f+.27f*sea)*(horror?.65f:1),
        deltaTime
    );

    loop(
        Birds,
        horror?0:.10f+.10f*jungle,
        deltaTime
    );

    loop(
        Insects,
        horror?0:.03f+.15f*jungle,
        deltaTime
    );

    loop(
        Leaves,
        horror?.15f:.06f+.10f*jungle,
        deltaTime
    );

    loop(
        Campfire,
        .27f*proximity(campfireDistance,12),
        deltaTime
    );

    loop(Wind,horror?.35f:.055f,deltaTime);

    if(wasHorror && !horror) {
        stop(Whispers);
        stop(Monster);
        stop(Thunder);
    }


    double phase=std::fmod(horrorTime,40.0);

    if(horror) {
        double base=std::floor(
            horrorTime/40.0
        )*40.0;

        if(crossed(lastHorror,horrorTime,base+1))
            play(Thunder,.55f);

        if(crossed(lastHorror,horrorTime,base+5))
            play(Whispers,.48f);

        if(crossed(lastHorror,horrorTime,base+12))
            play(Monster,.65f);

        if(crossed(lastHorror,horrorTime,base+17))
            play(Monster,.45f);

        if(crossed(lastHorror,horrorTime,base+23))
            play(Whispers,.48f);

        if(crossed(lastHorror,horrorTime,base+27))
            play(Thunder,.48f);

        if(crossed(lastHorror,horrorTime,base+30))
            play(Monster,.65f);

        if(crossed(lastHorror,horrorTime,base+35))
            play(Monster,.45f);
    }

    bool monsterPresent=
    (phase>=11 && phase<22) ||
    phase>=29;

    loop(
        Rumble,
        horror && monsterPresent?.24f:0,
        deltaTime
    );

    if(interaction!=previousInteraction) {
        previousInteractionTime=-1;
    }


    if(interaction==0 &&
        crossed(
        previousInteractionTime,
        interactionTime,4.15f
    ))
    play(Beer,.65f);


    bool radioPowered=interaction==1 && interactionTime>=1.2f && interactionTime<6.8f;
    bool radioReceiving=radioPowered && interactionTime>=3.6f;

    bool horrorReceiving=
    horror && horrorTime>=5.0;

    bool receiving=
    radioReceiving || horrorReceiving;


    if(receiving) loop(Distress,radioReceiving?.80f:.65f,deltaTime);
    else if(tracks[Distress].looping) stop(Distress);


    if(radioPowered || horrorReceiving) loop(Static,receiving?.045f:.18f,deltaTime);
    else if(tracks[Static].looping) stop(Static);


    if(interaction==3 &&
        crossed(
        previousInteractionTime,
        interactionTime,.95f
    ))
    play(Flare,.65f);


    if(previousInteraction==3 && interaction!=3) stop(Flare);
    if(previousInteraction==0 && interaction!=0) stop(Beer);

    previousInteraction=interaction;

    previousInteractionTime=
    interaction>=0?interactionTime:-1;

    lastHorror=horror?horrorTime:-1;
    wasHorror=horror;
}
