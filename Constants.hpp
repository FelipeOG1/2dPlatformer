#pragma once
namespace GameConfig {
  constexpr int TILE_SIZE = 64;

  constexpr int MAP_WIDTH = 20;
  constexpr int MAP_HEIGHT = 20;

  constexpr int WORLD_WIDTH = MAP_WIDTH * TILE_SIZE;   
  constexpr int WORLD_HEIGHT = MAP_HEIGHT * TILE_SIZE; 

  constexpr int MAX_NUM_ENTITIES = 300;
  constexpr int MAX_NUM_BULLETS  = 300;
  constexpr int MAX_ENEMIES = 200;
  constexpr float RENDER_SCALE = 1.0f;
}


namespace PlayerConfig {
	constexpr int w = 32;
	constexpr int h = 60;

	
}
	

