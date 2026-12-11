# Sound-tracing-for-TES4
I don't happen to know! In The Elder Scrolls, Oblivion, when creating a secondary hardware buffer, does the DirectSound engine query the IKsPropertySet interface and check for support? If so, is it possible to cast rays from the player's camera?
Although this doesn't work using the engine's standard tools or EAX presets, it's possible to implement dynamic audio occlusion through ray tracing from the camera to the sound source using script expanders.
In Oblivion, this could theoretically be written as a C++ plugin for OBSE (using Havok raycasting), but in conjunction with DSOAL / EAX, you would have to manually intercept sound buffers and change the EAX Occlusion parameters (DSPROPERTY_EAXBUFFER_OCCLUSION), since the game engine itself does not perform such calculations.
For adaptation for The Elder Scrolls IV: Oblivion (v1.2.0416) using xOBSE
(32-bit x86 architecture, MSVC), the xOBSE header files (PlayerCharacter, bhkWorld, OSound / BSWin32Audio classes) are used.
DirectSound 8 (dsound.h) and the IKsPropertySet COM interface are used to pass occlusion parameters in EAX (which on modern systems works via the DSOAL wrapper).
