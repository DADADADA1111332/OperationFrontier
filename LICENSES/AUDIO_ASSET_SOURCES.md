# Audio asset sourcing and license notes

## Candidate soundtrack source

Kaino Free Asset Library — https://kaino.dev/library/music

The library page states that its listed tracks are dedicated to CC0 1.0 Universal and may be used commercially without attribution. The page also says files are provided as-is and cannot guarantee that no file resembles an existing work. Re-check the exact track page and retain a copy of its license text and source URL before shipping.

Candidate roles for OPERATION: FRONTIER:
- "Atomic Atlas" (Action score, Urgent, 146 BPM): candidate combat / deployment music.
- "Phantom River" (Action score, Tense, 138 BPM): candidate stealth / high-tension music.
- "Quiet Canvas" (Action score, Tense, 138 BPM): candidate low-intensity raid ambience.

These are candidates only. The audio binaries have not yet been downloaded or integrated into the Unreal project.

## Integration checklist
- Download the chosen original audio file from its source page.
- Keep the source URL, track title, author if provided, and exact license copy beside the asset.
- Import into Unreal as SoundWave assets and create SoundCue / MetaSound routing.
- Use separate music and SFX buses with user volume controls.
- Verify the shipped package contains the audio and that no source page restrictions changed.
