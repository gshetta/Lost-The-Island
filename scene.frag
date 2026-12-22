#version 330 core
struct Material { sampler2D texture_diffuse1; };
uniform Material material;
uniform bool hasTexture;
uniform bool architecturalSurface;
uniform bool unlit;
uniform vec3 baseColor;
uniform vec3 viewPos;
in vec3 normal;
in vec3 worldPosition;
uniform float warningStrength;
uniform float roomIntensity;
uniform float swanPowerLoss;
uniform float swanMapGlow;
uniform float swanSurge;
uniform bool swanGhost;
uniform int swanParticleType;
uniform float swanParticleOpacity;
uniform vec3 flashlightPosition;
uniform vec3 flashlightDirection;
uniform float flashlightStrength;
uniform vec3 alarmPosition;
uniform vec3 deskLightPosition;
uniform vec3 deskLightDirection;
in vec2 uv;
out vec4 FragColor;
uniform bool clockDisplay;
uniform sampler2D clockDigits;
uniform sampler2D clockSymbols;
uniform float clockFailureTime;
uniform bool projectorBeam;
uniform float projectorBeamStrength;
in vec3 clockPosition;
in vec3 wallPosition;
uniform bool blastPanel;
uniform sampler2D blastMap;
uniform float mapReveal;
uniform bool beachGhost;
uniform float beachLightning;
uniform bool smokeEffect;
uniform float smokeTime;
uniform float smokeOpacity;
uniform bool radioBody;
uniform sampler2D radioDisplay;
uniform sampler2D radioLCDMask;
uniform vec4 radioLCDAtlas;
uniform bool flareEffect;
uniform bool beachAtmosphere;
uniform bool beachSky;
uniform vec3 beachCameraPosition;
uniform vec3 beachFogOrigin;
uniform float beachStormStrength;
uniform bool beachWater;
uniform float beachTime;
uniform vec3 campfirePosition;
uniform float campfireStrength;
uniform float beachSunStrength;
float islandHash(vec2 p) {
    return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);
}

float islandNoise(vec2 p) {
    vec2 i=floor(p);
    vec2 f=fract(p);
    vec2 u=f*f*(3.0-2.0*f);

    return mix(
        mix(islandHash(i),islandHash(i+vec2(1,0)),u.x),
        mix(islandHash(i+vec2(0,1)),islandHash(i+vec2(1,1)),u.x),
        u.y
    );
}

float islandFBM(vec2 p) {
    float value=0.0;
    float amplitude=0.5;

    for(int i=0;i<5;i++) {
        value+=amplitude*islandNoise(p);
        p=mat2(0.8,-0.6,0.6,0.8)*p*2.03;
        amplitude*=0.5;
    }

    return value;
}

uniform bool menuBackground;
uniform float menuTime;

vec3 cinematicMenu(vec2 p) {

    vec3 color=mix(
        vec3(.035,.065,.045),
        vec3(.25,.34,.27),
        smoothstep(0.0,.85,p.y)
    );

    float light=exp(
        -length(
        (p-vec2(.5,.66))*vec2(2.0,1.4)
    )*2.7
    );

    color+=vec3(.15,.20,.13)*light;

    for(int layer=0;layer<4;layer++) {

        float depth=float(layer);

        float frequency=14.0-depth*2.4;

        float horizontal=
        p.x*frequency+depth*17.3;

        float cell=floor(horizontal);
        float local=fract(horizontal);

        float seed=islandHash(
            vec2(cell,depth+2.0)
        );

        float trunkCenter=
        .25+seed*.50+
        sin(p.y*5.0+seed*6.0)*.04;

        float trunkWidth=
        .025+depth*.022+seed*.025;

        float trunk=1.0-smoothstep(
            trunkWidth,
            trunkWidth+.018,
            abs(local-trunkCenter)
        );

        float crownHeight=
        .60+seed*.37;

        float crown=1.0-smoothstep(
            .25,.55,
            length(vec2(
            local-trunkCenter,
            (p.y-crownHeight)*2.5
        ))
        );

        float branches=islandNoise(
            vec2(
            horizontal*2.5,
            p.y*13.0
        )
        );

        crown*=smoothstep(
            .25,.65,branches
        );

        float silhouette=max(
            trunk,
            crown
        );

        vec3 treeColor=mix(
            vec3(.14,.22,.15),
            vec3(.015,.037,.022),
            depth/3.0
        );

        color=mix(
            color,
            treeColor,
            silhouette*.87
        );
    }

    float mist=islandFBM(
        p*vec2(4.0,9.0)+
        vec2(menuTime*.025,0.0)
    );

    float fog=
    smoothstep(.32,.67,mist)*
    exp(-abs(p.y-.40)*4.5);

    color=mix(
        color,
        vec3(.42,.49,.41),
        fog*.23
    );

    float vignette=1.0-smoothstep(
        .18,.72,
        length((p-.5)*vec2(1.0,.85))
    );

    color*=.33+.67*vignette;

    return color;
}

void drawBeachSky() {

    vec3 direction=normalize(
        worldPosition-beachCameraPosition
    );

    float storm=clamp(
        beachStormStrength,0.0,1.0
    );

    float elevation=max(direction.y,0.0);

    vec3 horizon=vec3(.72,.85,.91);
    vec3 zenith=vec3(.085,.32,.65);

    vec3 sky=mix(
        horizon,zenith,
        pow(elevation,.48)
    );

    vec3 sunDirection=normalize(
        vec3(-.55,.65,-.45)
    );

    float sunDot=max(
        dot(direction,sunDirection),0.0
    );

    sky+=vec3(1.0,.78,.42)*
    pow(sunDot,18.0)*.12;

    sky+=vec3(1.0,.84,.57)*
    pow(sunDot,75.0)*.22;

    sky+=vec3(1.0,.96,.79)*
    pow(sunDot,1400.0)*1.3;

    vec2 highUV=
    direction.xz/
    max(direction.y+.32,.24);

    highUV*=3.1;

    highUV+=vec2(
        beachTime*.003,
        -beachTime*.002
    );

    float highCloud=islandFBM(
        highUV*vec2(.8,1.7)
    );

    float highMask=smoothstep(
        .52,.72,highCloud
    );

    highMask*=smoothstep(
        .04,.25,elevation
    );

    sky=mix(
        sky,
        vec3(.91,.94,.96),
        highMask*.32*(1.0-storm)
    );

    vec2 cloudUV=direction.xz/
    max(direction.y+.18,.15);

    cloudUV*=2.15;

    cloudUV+=vec2(
        beachTime*.008,
        beachTime*.004
    )*(1.0+storm*3.0);

    float density=islandFBM(cloudUV);

    float detail=islandFBM(
        cloudUV*3.4+vec2(7.0)
    );

    float threshold=mix(
        .49,.31,storm
    );

    float cloud=smoothstep(
        threshold,
        threshold+.125,
        density+detail*.075
    );

    cloud*=smoothstep(
        .008,.13,elevation
    );

    float shadowSample=islandFBM(
        cloudUV+vec2(-.18,-.12)
    );

    float cloudLight=clamp(
        .60+(density-shadowSample)*2.6,
        0.0,1.0
    );

    vec3 cloudColor=mix(
        vec3(.55,.66,.75),
        vec3(1.0,.98,.94),
        cloudLight
    );

    cloudColor+=vec3(.12,.075,.025)*
    pow(sunDot,5.0);

    vec3 stormCloud=mix(
        vec3(.055,.075,.10),
        vec3(.22,.25,.29),
        cloudLight
    );

    cloudColor=mix(
        cloudColor,
        stormCloud,
        storm
    );

    sky=mix(
        sky,
        vec3(.07,.10,.15)+sky*.09,
        storm
    );

    sky=mix(
        sky,cloudColor,cloud*.96
    );

    sky+=vec3(.48,.57,.68)*
    beachLightning*
    (.75+cloud*.35);

    FragColor=vec4(sky,1.0);

}

void drawBeachWater() {

    vec2 p=worldPosition.xz;

    float storm=clamp(
        beachStormStrength,0.0,1.0
    );

    float t=beachTime*
    (1.0+storm*.85);

    float distanceToCamera=length(
        p-beachCameraPosition.xz
    );

    float waveA=sin(
        dot(p,vec2(.65,1.35))+t*1.5
    );

    float waveB=sin(
        dot(p,vec2(-1.2,.78))-t*1.1
    );

    float waveC=sin(
        dot(p,vec2(2.1,2.6))+t*2.0
    );

    float waves=
    waveA*.48+
    waveB*.32+
    waveC*.20;

    float noise=islandFBM(
        p*.45+vec2(t*.07,-t*.05)
    );

    float shoreDistance=max(
        0.0,-18.0-worldPosition.z
    );

    float shallow=exp(
        -shoreDistance*.09
    );

    vec3 deepWater=vec3(
        .018,.17,.32
    );

    vec3 shallowWater=vec3(
        .075,.68,.61
    );

    vec3 water=mix(
        deepWater,
        shallowWater,
        shallow
    );

    float seabed=islandNoise(
        p*.55
    );

    water+=vec3(.09,.13,.075)*
    seabed*shallow*.48;

    water+=vec3(.035,.085,.10)*
    (waves*.5+noise);

    float ripple=sin(
        p.x*3.1+p.y*4.3+
        t*2.2+noise*5.0
    );

    float sparkle=pow(
        max(ripple,0.0),22.0
    );

    sparkle*=smoothstep(
        .42,.72,noise
    );

    sparkle*=1.0-smoothstep(
        15.0,85.0,distanceToCamera
    );

    water+=vec3(.65,.85,.90)*
    sparkle*.32*(1.0-storm*.8);

    float irregularShore=
    islandNoise(vec2(p.x*.12,t*.08));

    float surfPhase=
    shoreDistance*1.35+
    t*1.4+
    irregularShore*2.4;

    float surf=sin(surfPhase);

    float foam=smoothstep(
        .56,.94,surf
    );

    foam*=exp(
        -shoreDistance*.19
    );

    float foamBreakup=islandNoise(
        p*2.4+vec2(0,t*.25)
    );

    foam*=.28+.72*smoothstep(
        .27,.68,foamBreakup
    );

    float edgeFoam=exp(
        -shoreDistance*2.6
    );

    edgeFoam*=smoothstep(
        .27,.70,noise
    );

    foam=max(foam,edgeFoam*.72);

    float whitecaps=smoothstep(
        .72,.96,waves
    );

    whitecaps*=smoothstep(
        .42,.70,noise
    );

    foam=max(
        foam,
        whitecaps*storm*.58
    );

    water=mix(
        water,
        vec3(.89,.96,.94),
        clamp(foam*.88,0.0,1.0)
    );

    vec3 viewDirection=normalize(
        beachCameraPosition-worldPosition
    );

    float fresnel=pow(
        1.0-clamp(
        abs(viewDirection.y),0.0,1.0
    ),
        4.0
    );

    water=mix(
        water,
        vec3(.43,.65,.75),
        fresnel*.32
    );

    vec3 waveNormal=normalize(
        vec3(
        waveA*.065,
        1.0,
        waveB*.075
    )
    );

    vec3 sunDirection=normalize(
        vec3(-.55,.65,-.45)
    );

    vec3 reflectedSun=reflect(
        -sunDirection,waveNormal
    );

    float sunGlint=pow(
        max(dot(viewDirection,reflectedSun),0.0),
        75.0
    );

    water+=vec3(1.0,.85,.58)*
    sunGlint*.36*(1.0-storm);

    water=mix(
        water,
        vec3(.72,.85,.91),
        smoothstep(
        65.0,190.0,distanceToCamera
    )
    );

    water=mix(
        water,
        water*vec3(.16,.23,.29),
        storm
    );

    water+=vec3(.16,.20,.26)*
    beachLightning;

    FragColor=vec4(water,1.0);

}

void drawSwanParticle() {

    vec2 p=uv*2.0-1.0;
    float radius=length(p);

    float alpha=
    1.0-smoothstep(.10,1.0,radius);

    vec3 particleColor=vec3(1.0);

    if(swanParticleType==1) {

        alpha=exp(-radius*radius*5.0)*
        (1.0-smoothstep(.8,1.0,radius));

        particleColor=vec3(1.1,1.6,2.2);

    } else if(swanParticleType==2) {

        float turbulence=islandFBM(
            p*3.5+vec2(smokeTime*.20)
        );

        alpha*=.35+.65*turbulence;

        particleColor=vec3(.65,.70,.68);

    } else if(swanParticleType==3) {

        particleColor=vec3(.85,.79,.61);

    } else {

        alpha*=.85;
        particleColor=vec3(.55,.75,.85);
    }

    FragColor=vec4(
        particleColor,
        alpha*swanParticleOpacity
    );

}

void drawBeachGhost() {

    float rim=pow(
        1.0-abs(dot(
        normalize(normal),
        normalize(
        beachCameraPosition-worldPosition
    )
    )),
        3.0
    );

    vec3 shadow=vec3(.008,.012,.011);

    shadow+=rim*vec3(.018,.023,.020);

    shadow+=beachLightning*
    vec3(.025,.035,.030);

    FragColor=vec4(shadow,1.0);

}

void drawSmoke() {
    vec2 p=uv*2.0-1.0;
    float swirl=sin(p.x*10.0+smokeTime*1.7)*sin(p.y*9.0-smokeTime);
    float edge=1.0-smoothstep(.15,1.0,length(p)+swirl*.12);
    if(beachAtmosphere) {

        float noiseA=islandFBM(
            p*3.5+
            vec2(smokeTime*.19,-smokeTime*.14)
        );

        float noiseB=islandFBM(
            p*7.0+
            vec2(-smokeTime*.12,smokeTime*.24)
        );

        float turbulentRadius=
        length(p)+
        (noiseA-.5)*.42+
        (noiseB-.5)*.12;

        float organicEdge=
        1.0-smoothstep(
            .28,1.0,turbulentRadius
        );

        float alpha=
        organicEdge*
        (.45+.55*noiseA)*
        smokeOpacity;

        vec3 smokeColor=mix(
            vec3(.008,.011,.010),
            vec3(.058,.066,.061),
            noiseB*.65
        );

        smokeColor+=
        vec3(.07,.08,.075)*
        beachLightning;

        FragColor=vec4(smokeColor,alpha);

    } else {

        FragColor=vec4(
            vec3(.025,.028,.026),
            edge*smokeOpacity
        );
    }

}

// Phong reflection: a small highlight keeps the original scene palette.
float phongSpecular(vec3 N, vec3 L, vec3 V) {
    if (dot(N,L)<=0.0) return 0.0;
    vec3 R = reflect(-L,N);
    return pow(max(dot(V,R),0.0),32.0);
}

// L points from the surface towards the light, as in Lab 5.
vec3 CalcDirLight(vec3 N, vec3 V, vec3 direction, vec3 ambient, vec3 diffuse, float specular) {
    vec3 L = normalize(direction);
    return ambient + diffuse*max(dot(N,L),0.0) + vec3(specular*phongSpecular(N,L,V));
}

// Point lights attenuate all reflection terms with distance.
vec3 CalcPointLight(vec3 N, vec3 V, vec3 position, vec3 lightColor,
    float ambient, float diffuse, float specular, float linear, float quadratic) {
    vec3 offset = position-worldPosition;
    float d = max(length(offset),.001);
    vec3 L = offset/d;
    float attenuation = 1.0/(1.0+linear*d+quadratic*d*d);
    return lightColor*attenuation*(ambient+diffuse*max(dot(N,L),0.0)+specular*phongSpecular(N,L,V));
}

// The cone controls both diffuse and specular contributions.
vec3 CalcSpotLight(vec3 N, vec3 V, vec3 position, vec3 direction, vec3 lightColor,
    float strength, float outerCutoff, float innerCutoff,
    float linear, float quadratic, bool softCone) {
    vec3 offset = position-worldPosition;
    float d = max(length(offset),.001);
    vec3 L = offset/d;
    float theta = dot(-L,normalize(direction));
    float cone = softCone ? smoothstep(outerCutoff,innerCutoff,theta)
    : clamp((theta-outerCutoff)/(innerCutoff-outerCutoff),0.0,1.0);
    float attenuation = 1.0/(1.0+linear*d+quadratic*d*d);
    return lightColor*strength*cone*attenuation*(max(dot(N,L),0.0)+.025*phongSpecular(N,L,V));
}

void main() {
    if(projectorBeam) {
        float alpha=projectorBeamStrength*(.35+.65*uv.y);
        FragColor=vec4(.83,.85,.70,alpha);
        return;
    }

    if(menuBackground) {

        vec2 p=worldPosition.xy/
        vec2(1280.0,800.0);

        FragColor=vec4(
            cinematicMenu(p),1.0
        );

        return;
    }
    if(flareEffect) {
        float radius=length(uv*2-1);float alpha=exp(-radius*radius*5)*(1-smoothstep(.6,1.0,radius));
        FragColor=vec4(1,.13,.01,alpha*.8);return;
    }

    if(beachSky) { drawBeachSky(); return; }

    if(beachWater) { drawBeachWater(); return; }

    if(swanGhost && !beachAtmosphere) {

        FragColor=vec4(.009,.011,.010,1.0);
        return;
    }

    if(swanParticleType>0 && !beachAtmosphere) { drawSwanParticle(); return; }

    if(beachGhost) { drawBeachGhost(); return; }

    if(smokeEffect) { drawSmoke(); return; }
    vec3 color = baseColor;
    if (hasTexture) {
        vec2 surfaceUV=uv;
        if(architecturalSurface) {
            vec3 direction=abs(normalize(normal));
            if(direction.y>.5) surfaceUV=worldPosition.xz*.30;
            else if(direction.x>.5) surfaceUV=worldPosition.zy*.30;
            else surfaceUV=worldPosition.xy*.30;
        }
        color=texture(material.texture_diffuse1,surfaceUV).rgb*baseColor;
    }

    if(clockDisplay && clockPosition.z > .35 && clockPosition.z < .49 &&
        clockPosition.y > -.30 && clockPosition.y < .444 && normal.z > .8) {
        float starts[5] = float[5](-1.494,-.906,-.331,.447,1.015);
        float ends[5] = float[5](-.962,-.374,.200,.978,1.546);
        for(int digit=0; digit<5; digit++) {
            if(clockPosition.x >= starts[digit] && clockPosition.x <= ends[digit]) {
                float u=(clockPosition.x-starts[digit])/(ends[digit]-starts[digit]);
                float v=(clockPosition.y+.30)/.744;

                vec2 panelUV=vec2((float(digit)+u)/5.0,v);
                color=texture(clockDigits,panelUV).rgb;
                if(clockFailureTime>=0.0) {
                    float delay=float(digit/2)*.40;
                    float progress=clamp((clockFailureTime-delay)/.65,0.0,1.0);
                    vec3 symbol=texture(clockSymbols,panelUV).rgb;
                    if(progress>=1.0) color=symbol;
                    else if(progress>0.0) {

                        if(v>=.5) color=symbol;
                        float fold=cos(progress*3.14159265);
                        float height=max(abs(fold),.001);
                        float flapV=.5+(v-.5)/height;
                        bool flap=false;
                        if(fold>=0.0 && v>=.5 && v<=.5+.5*height) {
                            color=texture(clockDigits,vec2(panelUV.x,flapV)).rgb;
                            flap=true;
                        } else if(fold<0.0 && v<=.5 && v>=.5-.5*height) {
                            color=texture(clockSymbols,vec2(panelUV.x,flapV)).rgb;
                            flap=true;
                        }
                        if(flap) color*=.55+.45*height;
                    }
                    if(abs(v-.5)<.006) color*=.45;
                }
            }
        }
    }
    if(beachAtmosphere && worldPosition.y<.025) {
        float z=worldPosition.z;
        float x=worldPosition.x;

        if(hasTexture && worldPosition.y<-.005 &&
            normal.y>.90) {

            float wetBoundary=-14.8+
            islandNoise(vec2(x*.15,3.0))*.65;

            float wetness=1.0-smoothstep(
                -17.8,wetBoundary,z
            );

            float dampVariation=islandNoise(
                worldPosition.xz*.8
            );

            wetness*=.80+.20*dampVariation;

            color=mix(
                color,
                color*vec3(.64,.58,.47),
                wetness*.82
            );
        }

        float forest=smoothstep(17.0,25.0,z);

        float trailCenter=sin((z-20.0)*.13)*1.1;
        float trailDistance=abs(x-trailCenter);

        float variation=islandFBM(worldPosition.xz*.65);

        float trail=1.0-smoothstep(
            1.4,2.5,
            trailDistance+variation*.65
        );

        vec3 forestFloor=color*vec3(.32,.43,.23);
        vec3 dirtTrail=color*vec3(.76,.62,.43);

        forestFloor*=.7+variation*.6;

        vec3 jungleGround=mix(
            forestFloor,
            dirtTrail,
            trail
        );

        color=mix(color,jungleGround,forest);
    }
    // Lab 5: add the contributions from directional, point and spot lights.
    float lighting = 1.0;
    vec3 finalColor = color;
    if (!unlit) {
        vec3 N = normalize(normal);
        vec3 V = viewPos - worldPosition;
        V /= max(length(V), .001);
        vec3 roomLight = CalcDirLight(N, V, vec3(1,2,3),
            vec3(.12 + roomIntensity*.22), vec3(roomIntensity*.58), .025*roomIntensity);
        if (!beachAtmosphere) roomLight *= 1.0-.94*swanPowerLoss;
        lighting = roomLight.r;
        finalColor = color*roomLight;
        if (beachAtmosphere) {
            vec3 sunDir = vec3(-.55,.85,-.45);
            vec3 daylight = CalcDirLight(N,V,sunDir,vec3(.49,.56,.65),vec3(.77,.66,.48),.025);
            vec3 stormLight = CalcDirLight(N,V,sunDir,vec3(.12,.18,.22),vec3(.18,.21,.24),.008);
            finalColor = color*mix(daylight*beachSunStrength,stormLight,beachStormStrength);
        }
        // The alarm deliberately replaces the ordinary room lighting.
        if (warningStrength>0) {
            vec3 redLight = CalcPointLight(N,V,alarmPosition,vec3(2.5,.025,.008),.30,.70,.012,.06,.025);
            finalColor = color*(lighting*.35+redLight*warningStrength);
        }
        float deskStrength = warningStrength>0 ? .10 : 1.0;
        if (!beachAtmosphere) deskStrength *= 1.0-.98*swanPowerLoss;
        finalColor += color*deskStrength*CalcSpotLight(N,V,deskLightPosition,deskLightDirection,
            vec3(1.0,.68,.32),3.0,.8660,.9511,.25,.12,false);
        if (flashlightStrength>0) {
            finalColor += color*flashlightStrength*CalcSpotLight(N,V,flashlightPosition,flashlightDirection,
                vec3(1.0,.95,.81),3.2,.88,.97,.10,.045,true);
        }
        if (beachAtmosphere) {
            float flicker = .88+.08*sin(beachTime*12.0)+.04*sin(beachTime*23.0);
            vec3 fireColor = mix(vec3(1.0,.47,.12),vec3(1.0,.08,.025),beachStormStrength);
            finalColor += color*campfireStrength*flicker*CalcPointLight(N,V,campfirePosition,
                fireColor,.25,.75,.018,.16,.09);
        }
    }

    if(blastPanel && mapReveal>0) {
        vec2 mapUV=vec2((wallPosition.x+1.75)/3.5,(wallPosition.z+1.75)/3.5);
        mapUV=mapUV*.994+.003;
        vec3 mapColor=texture(blastMap,mapUV).rgb;
        float ribShade=.85+.15*abs(normalize(normal).x);
        vec3 mapAppearance=mapColor*1.35*ribShade;

        if(!beachAtmosphere) {

            float ink=max(
                mapColor.r,
                max(mapColor.g,mapColor.b)
            );

            vec3 ultraviolet=
            mapColor*.15+
            vec3(.55,.29,1.0)*ink*1.9;

            mapAppearance=mix(
                mapAppearance,
                ultraviolet,
                swanMapGlow
            );
        }

        finalColor=mix(
            finalColor,mapAppearance,mapReveal
        );
    }
    if(radioBody) {
        vec2 mask=texture(radioLCDMask,uv).rg;
        vec2 atlas=(uv-radioLCDAtlas.xy)/radioLCDAtlas.zw;
        vec3 lcd=texture(radioDisplay,vec2(atlas.y,atlas.x)).rgb;
        finalColor=mix(finalColor,lcd*clamp(mask.g/.62,.75,1.12),mask.r);
    }
    if(beachAtmosphere && !unlit) {
        vec3 mist=mix(vec3(.31,.40,.35),vec3(.055,.085,.08),beachStormStrength);
        float distanceToPlayer=length(
            worldPosition-beachFogOrigin
        );

        float deepForest=clamp(
            (beachFogOrigin.z-17.0)/59.0,
            0.0,1.0
        );

        float density=mix(
            .002,.145,
            pow(deepForest,1.15)
        );

        density+=beachStormStrength*.035;

        float groundMist=exp(
            -max(worldPosition.y,0.0)*.09
        );

        float variation=islandFBM(
            worldPosition.xz*.035+
            vec2(beachTime*.018,0.0)
        );

        density*=.80+variation*.40;

        float localFog=1.0-exp(
            -distanceToPlayer*density*
            (.65+groundMist*.35)
        );

        float fog=max(
            smoothstep(48.0,170.0,distanceToPlayer),
            localFog
        );

        mist=mix(
            mist,
            vec3(.57,.64,.60),
            deepForest*(1.0-beachStormStrength)
        );
        finalColor*=1.0-smoothstep(15.0,24.0,worldPosition.z)*.30;
        finalColor=mix(finalColor,mist,fog*.98);
    }
    if(beachAtmosphere && !unlit) {

        finalColor+=color*
        vec3(.55,.65,.80)*
        beachLightning;
    }

    FragColor = vec4(finalColor, 1);
}
