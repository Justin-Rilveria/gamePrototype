# gamePrototype
Practice for coding in C++. This game takes inspiration from Vampire Survivors

## Features
- base entity class from which entities like enemies, players and bosses inherit from
  - additional subclasses can inherit from enemies/bosses for more unique behaviors between enemy types
- base weapon class from which weapons like swords or bows inherit from
- hashmaps of entities and weapons for constructing their stats and textures
- texture manager for loading all assets and preventing reconstruction of textures
