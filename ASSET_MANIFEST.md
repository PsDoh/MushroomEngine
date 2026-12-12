# Mushroom Engine Asset Manifest — V0.3

All files below were supplied by the project creator. Original files are preserved.

## Background
- `assets/backgrounds/bg_ground_Strip1.webp`
- Image size: 512 x 432 pixels
- Format: WebP, RGB
- Intended use: level background / distant scenery.
- Not sliced; treat as a single background image.

## Coins
Each coin sheet is 128 x 32 pixels, RGBA.
- `assets/items/coins/spr_coin_10_Strip4.png`
- `assets/items/coins/spr_coin_30_Strip4.png`
- `assets/items/coins/spr_coin_50_Strip4.png`
- Layout: 4 horizontal frames, each 32 x 32 pixels.
- Intended use: animated collectible coin variants / value display.

## Fire Flower
- `assets/items/powerups/spr_fireflower_Strip2.png`
- Image size: 32 x 16 pixels, RGBA.
- Layout: 2 horizontal frames, each 16 x 16 pixels.
- Intended use: animated power-up pickup.

## Decoration atlas
- `assets/environment/decoration/spr_decoracion_3_Strip13.png`
- Image size: 208 x 48 pixels, RGBA.
- Kept intact as an atlas. Individual frame/tile boundaries and semantic mapping need confirmation before slicing or placing.

## Pixel-art handling
Use nearest-neighbor texture scaling. Do not blur, smooth, recolor, or resize source assets. Source artwork is kept at native resolution; scale only at render time.

## Runtime integration in V0.4
- Background PNG is rendered as a horizontally repeating parallax layer.
- Coin sheets are animated and collectible; each coin contributes one to the coin count and its sheet value to score.
- Fire Flower is animated and collectible; pickup enables the fire-power HUD indicator.
