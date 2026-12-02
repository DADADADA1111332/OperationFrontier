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


## Chinese-language vocal playlist candidates (research: 2026-12-03)

User preference: broad-appeal Mandarin/Chinese pop across mainstream pop, energetic pop-rock/beat-driven, and emotional ballad styles; include both female and male voices.

These are shortlist candidates, not yet approved or imported. The pages label them free under the Pixabay Content License. The full license summary permits free use, modification and adaptation, but prohibits distributing the audio on a standalone basis and warns that some assets may carry third-party rights. Confirm the full license and rights for the exact file before shipping it inside a game build.

### Female vocal candidates
- "出去走走吧 (Go to Travel)" — upbeat Chinese pop, female vocals, 3:11. Suggested lobby / light playlist. https://pixabay.com/music/pop-%E5%87%BA%E5%8E%BB%E8%B5%B0%E8%B5%B0%E5%90%A7-go-to-travel-294635/
- "呓语 (Whisper)" — dreamy pop, female vocals, 3:31. Suggested calm lobby / late-night playlist. https://pixabay.com/music/pop-%E5%91%93%E8%AF%AD-whisper-283040/
- "大海的鱼儿" — Mandarin female vocal ballad, 1:19. Suggested emotional interlude / extraction result. https://pixabay.com/music/pop-%E5%A4%A7%E6%B5%B7%E7%9A%84%E9%B1%BC%E5%84%BF-211572/
- "旗袍美人风姿绝" — elegant female vocal Chinese pop, 2:00. Lower priority: more traditional/romantic than mainstream pop. https://pixabay.com/music/pop-%E6%97%97%E8%A2%8D%E7%BE%8E%E4%BA%BA%E9%A3%8E%E5%A7%BF%E7%BB%9D-204337/

### Male vocal candidates
- "后来 (Since Then)" — emotional Chinese pop ballad, male vocals, 3:19. Suggested emotional results / quiet lobby. https://pixabay.com/music/pop-%E5%90%8E%E6%9D%A5since-then-324592/
- "晨曦中的公鸡 (Rooster in the Morning Dawn)" — uplifting Chinese pop, male vocals, 1:22. Suggested upbeat playlist, pending listen-through. https://pixabay.com/music/pop-%E6%99%A8%E6%9B%A6%E4%B8%AD%E7%9A%84%E5%85%AC%E9%B8%A1-252329/

### Instrumental / vocal-light supporting tracks
- "Chinese Chillstep" — electronic C-pop instrumental direction, 1:58. https://pixabay.com/music/upbeat-chinese-chillstep-royalty-free-chinese-style-c-pop-311047/
- "Chinese Blooming Garden" — pop/electronic C-pop, 3:05. https://pixabay.com/music/pop-chinese-blooming-garden-royalty-free-chinese-style-c-pop-311048/
- "Snapshots of China" — upbeat C-pop, 2:32. https://pixabay.com/music/upbeat-snapshots-of-china-royalty-free-chinese-style-pop-311058/

### Mandatory pre-integration checks
1. Listen to the complete file; metadata alone does not establish musical quality, lyrics, language accuracy, or suitability.
2. Verify exact license terms for embedding in a downloadable commercial game, including redistribution inside packaged game assets.
3. Preserve a dated copy/screenshot/PDF of the asset page, creator, license, download date, and original file hash.
4. Review AI-generated tracks for lyric quality, pronunciation, unintended resemblance, and rights/voice concerns.
5. Avoid tracks marked Content ID Registered until the creator confirms in writing that game distribution is permitted and provides a claim-release path.
6. Obtain both male and female vocal tracks for each major style where possible; do not force a candidate into a category based only on title/tags.
7. No tracks have been downloaded, imported, or played in Unreal yet.
