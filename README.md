# PsyWorld v0.1 - world rhythm machine (grafica Kykeon)

Effetto da mettere sul canale di un singolo suono di percussione.
Tu suoni un colpo ogni quarto col tuo pattern MIDI: PsyWorld cattura il suono e lo risuona
con ritmi da tutto il mondo, step sequencer di parametri, glitch e spazio.

## Pagine
- WORLD: clicca un pin sulla mappa (33 paesi, 80 ritmi), scegli il ritmo, regola Fit, Rotate,
  Density (meno = toglie i ghost, piu' = aggiunge fill), Accent, Feel (swing della cultura), Swing, Humanize.
  EUCLID: Add / Replace / Mask con un ritmo euclideo. SOUND: Tune, Decay, Choke.
- SEQ: 10 lane (Pitch, Velocity, Decay, Cutoff, Pan, Reverse, Ratchet, Slice Start, Glitch, Space).
  Ogni lane ha la sua lunghezza (1-16 step: lunghezze diverse = poliritmi), modo Off/Step/Random/Drunk e quantita' di random.
  Trascina sulle barre per disegnare, doppio click = valore di default.
  Random deterministico: Seed + Lock (ripete lo stesso "random" ogni 1/2/4/8 battute) + Evolve (ogni tanto cambia).
- FX: Capture (soglia, lunghezza, Hold, Follow Input, Monitor), Glitch (stutter, bitcrush, downsample),
  Cut & Loop (breakcore chop, Loop Hold), Reverb FDN, Delay ping-pong, Master (DJ filter, drive, limiter).

Follow Input: il plugin suona solo mentre arrivano colpi dal tuo pattern, cosi' l'arrangiamento lo decidi in Cubase.

## Build
Repository nuovo con questi file nella radice + `.github/workflows/PsyWorld_build-mac.yml` (macos-15, arm64).
Dopo il download: `sudo xattr -cr /Library/Audio/Plug-Ins/VST3/PsyWorld.vst3`
