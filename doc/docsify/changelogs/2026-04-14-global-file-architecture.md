# 2026-04-14 - Initial Docsify Changelog Pages

## Added

- Added the following file structure to the project (for now with empty files) :
```cartridge/
  include/
    core/
      app.h
      scene_manager.h
      input.h
      audio.h
      render.h
    scenes/
      scene.h
      main_menu_scene.h
    games/
      game.h
      snake_game.h
      pong_game.h
    utils/
      error.h
      log.h
      config.h

  src/
    main.c
    core/
      app.c
      scene_manager.c
      input.c
      audio.c
      render.c
    scenes/
      main_menu_scene.c
    games/
      snake/
        snake_game.c
        snake_logic.c
        snake_render.c
      pong/
        pong_game.c
        pong_logic.c
        pong_render.c
    utils/
      error.c
      log.c
      config.c

  assets/
    fonts/
    sprites/
    sounds/

  Makefile
```
