idf_component_register(
    SRCS "main.cpp"
          "game/game.cpp"
          "game/world.cpp"
          "game/player.cpp"
          "game/input.cpp"
          "game/digits.cpp"
          "game/particles.cpp"
          "game/projectile.cpp"
          "game/enemy.cpp"
    INCLUDE_DIRS "."
    REQUIRES driver esp_lcd esp_timer
)
