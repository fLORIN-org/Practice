# Day 03 — Paper2D platformer (WIP)
- Unreal Engine 5.9.0; Visual Studio Community 2026 18.11.3; MSVC v14.50 x64/x86.
- Open PaperPractice.uproject, map /Game/L_Practice. The original Godot project is unchanged.
- Enhanced Input: A/D or Left/Right; Space to jump; gamepad left X (dead zone 0.20) and A (bottom face button). Runtime mappings are created using NewObject and retained by UPROPERTY; optional editor input assets can override them.
- Movement plane X–Z, OrthoWidth 2048 Unreal units, speed 600, jump 900, coyote time 0.12 s. Source frames are 32×32 px; PPU must be verified in the imported sprites. Character sprite component scale = 4.
- Flipbooks FB_Idle, FB_Run, FB_Jump; jump/fall use one temporary run pose. Enemy uses a tinted temporary run flipbook.
- GameMode uses SpawnActor to create three coins and one patrol enemy if not manually placed. No enemy damage yet (Day 3 homework). Coin sprite asset path: /Game/Sprites/SPR_Coin; mesh placeholder until that asset is imported.
- Level setup remaining: ground, two platforms, PlayerStart, coin sprite, editor and gameplay checks. No build/test claim for new C++ until compiled on Windows.
- If the local Zen DDC crash persists, launch the editor with -DDC-ForceMemoryCache as a temporary workaround.
