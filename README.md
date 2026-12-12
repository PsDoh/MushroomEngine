# Mushroom Engine v0.2

Custom C++17 2D platformer prototype using SDL2 and SDL2_image.

## Mario sprite integration
The supplied Mario PNG sprite sheets are stored in `assets/player/`.
- Native frame size: 16x32 pixels
- Idle: 2 frames
- Walk: 2 frames
- Run: 2 frames
- Jump: 1 frame
- Duck: 1 frame
- Rendering uses nearest-neighbor scaling at 2x (32x64 on screen), preserving crisp pixel art.

## Controls
- A / Left: move left
- D / Right: move right
- Shift: run
- Space / W / Up: jump
- S / Down: duck
- Esc: quit

## Current features
- Fixed-timestep game loop
- Player acceleration, friction, gravity and jump
- Axis-separated tile collision
- Camera follow
- Mario idle/walk/run/jump/duck animation states
- Horizontal sprite flip when facing left
- GitHub Actions Windows x64 build

The current level geometry is a test map. Enemy AI, tilemap authoring/loading, power-ups, blocks, menus, sound and save data are future milestones.

## Cloud build
Push to GitHub, open Actions, wait for a successful run, and download the `MushroomEngine-Windows-x64` artifact.

## Licensing
Only distribute artwork and audio you own or have permission to redistribute. Nintendo characters and related artwork remain the property of their respective rights holders.


## V0.3 asset library
New supplied background, coin sheets (10/30/50), decoration atlas, and fire-flower sheet are stored under `assets/`. See `ASSET_MANIFEST.md` for exact dimensions and frame layouts. The decoration atlas is intentionally preserved intact until its cell layout is confirmed.


## V0.4 gameplay systems
- Scrolling background renderer using the supplied scenery (losslessly converted to PNG for SDL_image compatibility).
- Parallax background movement.
- Animated collectible coin sheets: 10, 30 and 50 point variants.
- Coin pickup collision, coin counter and score counter.
- Animated Fire Flower pickup.
- Fire Flower collection unlocks the fire-power HUD state and awards bonus score.
- HUD drawn with native SDL primitives (no font dependency).

Note: Fire Flower collection state is implemented; projectile shooting and enemy interactions are the next gameplay milestone. All supplied sprite sheets remain at native resolution and are drawn with nearest-neighbor scaling.
