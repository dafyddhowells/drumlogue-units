SAMPLE FLIP — drumlogue stored-sample master effect (experimental)

Build with GitHub Actions and Korg's logue SDK, not in this browser.
Upload effects/sample_flip/ and .github/workflows/build-sample-flip.yml.
If Windows hides .github, create that workflow through GitHub and paste
PASTE-INTO-build-sample-flip.yml.txt. Leave build.yml and build-nts1.yml alone.
Download sample-flip-effect from the successful Actions run.

Back up your kits and user units. Start with the volume low.
Hold RECORD while powering on with USB connected. Copy sample_flip.drmlgunit to
Units/MasterFXs/, eject the drive, press YES. Select SAMPLE FLIP as the master effect.
It uses the master effect slot, NOT the synth slot: MS-20 or Monologue can still play.

Page 1: BANK, SAMPLE, REVERSE, STRETCH. Page 2: TEXTURE, PLAY, LOOP, LEVEL.
Page 3: FILTER, CUTOFF, RESON, SWEEP. Page 4: RATE, RING MIX, RING FREQ, CHORUS.
Page 5: DEPTH. RATE is cycles per second (0.05–5 Hz); it moves the filter and chorus.
FILTER: OFF, LOW PASS (softens brightness), HIGH PASS (removes bass), BAND PASS (narrow tone).
RESON emphasizes the cutoff. SWEEP moves cutoff up/down by up to three octaves.
RING MIX adds metallic tones; RING FREQ sets their spacing. CHORUS adds moving stereo width;
DEPTH sets the pitch wobble. These are original effects inspired by MPC-style tools, not Akai emulations.
They affect only the selected sample, not the incoming main mix. All are off initially unless set on export.
BANK and SAMPLE show one-based positions and the device's stored sample names.
The SDK effect interface has no synth note/gate triggers. Turn PLAY on to start;
turn it off to stop. To retrigger, turn it off and on. LOOP repeats until stopped.
One-shot playback returns PLAY to off when it finishes.
The transformed sample is added over the incoming stereo main mix.
LEVEL controls only that added sound. The incoming mix remains audible when stopped,
when LEVEL is zero, or when the selected sample is unavailable (EMPTY).
This does not capture incoming audio or replace a sample part's internal playback.
REVERSE plays backwards. STRETCH 200% doubles length without lowering pitch.
TEXTURE is grain size in milliseconds; stretching is textured, not MPC-quality.
Changing BANK/SAMPLE/REVERSE/STRETCH/TEXTURE stops playback; turn PLAY on again.
Changing filter or modulation controls also stops playback; turn PLAY on again.
Only the first 8 seconds are used (up to 32 seconds at 400%).
Samples are read-only: no stored audio is erased or rewritten.

Browser audition isolates the transformed sample, without the live drumlogue mix.
Opening a file here does NOT embed it in the unit or upload it to the drumlogue.
SDK compilation, effect-slot sample access and on-device CPU performance still need testing.
