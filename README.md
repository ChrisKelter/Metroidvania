# CPP metroidvania

## How to play

- `A` : Move left
- `D` : Move right
- `W` : Jump
- `Up Arrow` : Start attack
- `I` : Interaction (e.g. picking up items, opening doors, saving the game)
- `Esc` : Pause game
- `M` : Open world map

## Requirements on windows
- OpenAL32.dll
  - download installer from https://openal.org/downloads/


## Work distribution


Kristina:
  - map layout
  - menus
  - minimap 
  - assets
  - LDTKLoader integration 
  - tilemap parsing

Christopher:
  - camera
  - sprite management
  - animation
  - movement
  - advanced movement
  - physics
  - item interaction
  - level switching
  - tilemap parsing

Oskar:
  - cmake setup
  - entity component system
  - save / load
  - enemy "ai"
  - combat
  - sound / music
  - debug renderer
